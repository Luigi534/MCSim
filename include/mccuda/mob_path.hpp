#pragma once
// How a walking mob finds its way: WalkNodeEvaluator and PathFinder of 26.4.1, node for node. Processor side only for now.
// What a block state is to a mob (path type, collision boxes) comes from the game itself (verify/Paths.java): nothing of it is kept here.
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <unordered_map>
#include <vector>

namespace mccuda::path {

enum Type : int {
    BLOCKED, OPEN, WALKABLE, WALKABLE_DOOR, DROP_DOWN, POWDER_SNOW, ON_TOP_OF_POWDER_SNOW, FENCE, LAVA, WATER, WATER_BORDER, RAIL, UNPASSABLE_RAIL,
    FIRE_IN_NEIGHBOR, FIRE, DAMAGING_IN_NEIGHBOR, DAMAGING, DOOR_OPEN, DOOR_WOOD_CLOSED, DOOR_IRON_CLOSED, BREACH, LEAVES, STICKY, AVOID_IN_AIR,
    DAMAGE_CAUTIOUS, ON_TOP_OF_DROP_DOWN, BIG_MOBS_CLOSE_TO_DANGER, TYPES
};
enum StateBit : uint8_t { BIT_AIR = 1, BIT_SOLID = 2, BIT_FLOATABLE = 4 };
struct Cuboid { double x0, y0, z0, x1, y1, z1; };
struct StateInfo { uint8_t type, bits, boxes; int first; };

struct World {          // a box of blocks, air all around
    const StateInfo* states;
    const Cuboid* boxes;
    const uint16_t* blocks;         // [y][z][x]
    int x0, y0, z0, sx, sy, sz, min_y;
    const StateInfo& at(int x, int y, int z) const {
        static const StateInfo air{OPEN, BIT_AIR, 0, 0};
        int a = x - x0, b = y - y0, c = z - z0;
        if (a < 0 || b < 0 || c < 0 || a >= sx || b >= sy || c >= sz) return air;
        return states[blocks[(b * sz + c) * sx + a]];
    }
    bool collides(const Cuboid& q) const {
        for (int y = static_cast<int>(std::floor(q.y0)) - 1; y <= static_cast<int>(std::floor(q.y1)); y++)
            for (int z = static_cast<int>(std::floor(q.z0)); z <= static_cast<int>(std::floor(q.z1)); z++)
                for (int x = static_cast<int>(std::floor(q.x0)); x <= static_cast<int>(std::floor(q.x1)); x++) {
                    const StateInfo& s = at(x, y, z);
                    for (int i = 0; i < s.boxes; i++) {
                        const Cuboid& b = boxes[s.first + i];
                        if (q.x1 - 1e-7 > x + b.x0 && q.x0 + 1e-7 < x + b.x1 && q.y1 - 1e-7 > y + b.y0 && q.y0 + 1e-7 < y + b.y1 && q.z1 - 1e-7 > z + b.z0 && q.z0 + 1e-7 < z + b.z1) return true;
                    }
                }
        return false;
    }
    double floor_level(int x, int y, int z) const {     // the top of what is under (x, y, z)
        const StateInfo& s = at(x, y - 1, z);
        double top = 0.0;
        for (int i = 0; i < s.boxes; i++) top = std::max(top, boxes[s.first + i].y1);
        return y - 1 + top;
    }
};

struct Mob {
    double x, y, z;
    float width, height, step;
    int fall, max_visited;
    float max_length;
    bool on_ground, can_float, pass_doors, open_doors, over_fences;
    float malus[TYPES];
};

struct Node {
    int x, y, z, heap = -1, from = -1;
    float g = 0, h = 0, f = 0, walked = 0, malus = 0;
    bool closed = false;
    int type = BLOCKED;
};

class Finder {
public:
    Finder(const World& w, const Mob& m) : w_(w), m_(m), ew_(static_cast<int>(std::floor(m.width + 1.0f))), eh_(static_cast<int>(std::floor(m.height + 1.0f))) {}

    // GroundPathNavigation.createPath then PathFinder.findPath, for one target. out: x, y, z of each node. Gives whether it gets there
    bool find(int tx, int ty, int tz, int reach, std::vector<int>& out) {
        surface_position(tx, ty, tz);
        int from = start();
        nodes_[from].g = 0.0f;
        float best_h = 3.4028235e38f;
        int best = from;
        auto estimate = [&](int i) {
            float h = distance(nodes_[i].x - tx, nodes_[i].y - ty, nodes_[i].z - tz);
            if (h < best_h) { best_h = h; best = i; }
            return h;
        };
        nodes_[from].h = estimate(from);
        nodes_[from].f = nodes_[from].h;
        insert(from);
        int count = 0;
        bool reached = false;
        while (!heap_.empty()) {
            if (++count >= m_.max_visited) break;
            int c = pop();
            nodes_[c].closed = true;
            if (static_cast<float>(std::abs(tx - nodes_[c].x) + std::abs(ty - nodes_[c].y) + std::abs(tz - nodes_[c].z)) <= reach) { reached = true; break; }
            if (distance(nodes_[c].x - nodes_[from].x, nodes_[c].y - nodes_[from].y, nodes_[c].z - nodes_[from].z) >= m_.max_length) continue;
            int next[32], n = neighbours(next, c);
            for (int i = 0; i < n; i++) {
                int k = next[i];
                float d = distance(nodes_[k].x - nodes_[c].x, nodes_[k].y - nodes_[c].y, nodes_[k].z - nodes_[c].z);
                nodes_[k].walked = nodes_[c].walked + d;
                float g = nodes_[c].g + d + nodes_[k].malus;
                if (nodes_[k].walked < m_.max_length && (nodes_[k].heap < 0 || g < nodes_[k].g)) {
                    nodes_[k].from = c;
                    nodes_[k].g = g;
                    nodes_[k].h = estimate(k) * 1.5f;
                    if (nodes_[k].heap >= 0) change(k, nodes_[k].g + nodes_[k].h);
                    else { nodes_[k].f = nodes_[k].g + nodes_[k].h; insert(k); }
                }
            }
        }
        // the target keeps the node that came closest, the one it was reached from included
        std::vector<int> way;
        for (int i = best; i >= 0 && way.size() < nodes_.size(); i = nodes_[i].from) way.push_back(i);
        out.clear();
        for (size_t i = way.size(); i-- > 0;) { out.push_back(nodes_[way[i]].x); out.push_back(nodes_[way[i]].y); out.push_back(nodes_[way[i]].z); }
        return reached;
    }

private:
    static float distance(int a, int b, int c) { return static_cast<float>(std::sqrt(static_cast<double>(static_cast<float>(a * a + b * b + c * c)))); }
    static int floor_i(double v) { return static_cast<int>(std::floor(v)); }

    void surface_position(int& x, int& y, int& z) const {
        if (w_.at(x, y, z).bits & BIT_AIR) {
            int c = y - 1;
            while (c >= w_.min_y && (w_.at(x, c, z).bits & BIT_AIR)) c--;
            if (c >= w_.min_y) { y = c + 1; return; }
            c = y + 1;
            while (c <= w_.y0 + w_.sy && (w_.at(x, c, z).bits & BIT_AIR)) c++;
            y = c;
        }
        if (!(w_.at(x, y, z).bits & BIT_SOLID)) return;
        int c = y + 1;
        while (c <= w_.y0 + w_.sy && (w_.at(x, c, z).bits & BIT_SOLID)) c++;
        y = c;
    }

    // ---------------------------------------------------------------------------------------------- what stands where
    int type_of_block(int x, int y, int z) const { return w_.at(x, y, z).type; }
    int type_static(int x, int y, int z) const {
        int t = type_of_block(x, y, z);
        if (t != OPEN || y < w_.min_y + 1) return t;
        switch (type_of_block(x, y - 1, z)) {
        case OPEN: case WATER: case LAVA: case WALKABLE: return OPEN;
        case FIRE: return FIRE;
        case DAMAGING: return DAMAGING;
        case STICKY: return STICKY;
        case POWDER_SNOW: return ON_TOP_OF_POWDER_SNOW;
        case DAMAGE_CAUTIOUS: return DAMAGE_CAUTIOUS;
        case DROP_DOWN: return ON_TOP_OF_DROP_DOWN;
        default: break;
        }
        for (int dx = -1; dx <= 1; dx++)
            for (int dy = -1; dy <= 1; dy++)
                for (int dz = -1; dz <= 1; dz++) {
                    if (!dx && !dz) continue;
                    int n = type_of_block(x + dx, y + dy, z + dz);
                    if (n == DAMAGING) return DAMAGING_IN_NEIGHBOR;
                    if (n == FIRE || n == LAVA) return FIRE_IN_NEIGHBOR;
                    if (n == WATER) return WATER_BORDER;
                    if (n == DAMAGE_CAUTIOUS) return DAMAGE_CAUTIOUS;
                }
        return WALKABLE;
    }
    int type_of_mob(int x, int y, int z) const {
        uint32_t seen = 0;
        int px = floor_i(m_.x), py = floor_i(m_.y), pz = floor_i(m_.z);
        for (int dx = 0; dx < ew_; dx++)
            for (int dy = 0; dy < eh_; dy++)
                for (int dz = 0; dz < ew_; dz++) {
                    int t = type_static(x + dx, y + dy, z + dz);
                    if (t == DOOR_WOOD_CLOSED && m_.open_doors && m_.pass_doors) t = WALKABLE_DOOR;
                    if (t == DOOR_OPEN && !m_.pass_doors) t = BLOCKED;
                    if (t == RAIL && type_static(px, py, pz) != RAIL && type_static(px, py - 1, pz) != RAIL) t = UNPASSABLE_RAIL;
                    seen |= 1u << t;
                }
        if (!(seen & (seen - 1))) for (int t = 0; t < TYPES; t++) if (seen >> t & 1) return t;
        if (seen >> FENCE & 1) return FENCE;
        if (seen >> UNPASSABLE_RAIL & 1) return UNPASSABLE_RAIL;
        int worst = BLOCKED;
        float most = m_.malus[BLOCKED];
        for (int t = 0; t < TYPES; t++) {
            if (!(seen >> t & 1)) continue;
            float v = m_.malus[t];
            if (v < 0.0f) return t;
            if (v >= most) { most = v; worst = t; }
        }
        int here = type_static(x, y, z);
        if (ew_ > 1) return m_.malus[here] < most && m_.malus[BIG_MOBS_CLOSE_TO_DANGER] < most ? BIG_MOBS_CLOSE_TO_DANGER : worst;
        return here == OPEN && worst != OPEN && most == 0.0f ? OPEN : worst;
    }
    static uint64_t key(int x, int y, int z) { return (static_cast<uint64_t>(x & 0x3FFFFF) << 42) | (static_cast<uint64_t>(z & 0x3FFFFF) << 20) | static_cast<uint64_t>(y & 0xFFFFF); }
    int cached(int x, int y, int z) {
        auto [it, fresh] = types_.try_emplace(key(x, y, z), 0);
        if (fresh) it->second = type_of_mob(x, y, z);
        return it->second;
    }
    int node(int x, int y, int z) {
        auto [it, fresh] = index_.try_emplace(key(x, y, z), static_cast<int>(nodes_.size()));
        if (fresh) nodes_.push_back({x, y, z});
        return it->second;
    }

    // ---------------------------------------------------------------------------------------------- where it starts and goes
    Cuboid body() const { double h = m_.width / 2.0f; return {m_.x - h, m_.y, m_.z - h, m_.x + h, m_.y + m_.height, m_.z + h}; }
    bool may_start(int x, int y, int z) { int t = cached(x, y, z); return t != OPEN && m_.malus[t] >= 0.0f; }
    int start_node(int x, int y, int z) {
        int i = node(x, y, z), t = cached(x, y, z);
        nodes_[i].type = t; nodes_[i].malus = m_.malus[t];
        return i;
    }
    int start() {
        int px = floor_i(m_.x), py = floor_i(m_.y), pz = floor_i(m_.z), y = py;
        if (m_.can_float && (w_.at(px, y, pz).bits & BIT_FLOATABLE)) {
            while (w_.at(px, y, pz).bits & BIT_FLOATABLE) y++;
            y--;
        } else if (m_.on_ground) y = floor_i(m_.y + 0.5);
        if (!may_start(px, y, pz)) {
            Cuboid b = body();
            for (double x : {b.x0, b.x1}) for (double z : {b.z0, b.z1})
                if (may_start(floor_i(x), y, floor_i(z))) return start_node(floor_i(x), y, floor_i(z));
        }
        return start_node(px, y, pz);
    }

    static bool partial(int t) { return t == FENCE || t == DOOR_WOOD_CLOSED || t == DOOR_IRON_CLOSED; }
    bool reach_without_collision(int i) const {
        Cuboid b = body();
        double dx = nodes_[i].x - m_.x + (b.x1 - b.x0) / 2.0, dy = nodes_[i].y - m_.y + (b.y1 - b.y0) / 2.0, dz = nodes_[i].z - m_.z + (b.z1 - b.z0) / 2.0;
        double size = ((b.x1 - b.x0) + (b.y1 - b.y0) + (b.z1 - b.z0)) / 3.0;
        int steps = static_cast<int>(std::ceil(std::sqrt(dx * dx + dy * dy + dz * dz) / size));
        double k = 1.0f / steps;
        dx *= k; dy *= k; dz *= k;
        for (int s = 1; s <= steps; s++) {
            b = {b.x0 + dx, b.y0 + dy, b.z0 + dz, b.x1 + dx, b.y1 + dy, b.z1 + dz};
            if (w_.collides(b)) return false;
        }
        return true;
    }
    double floor_of(int x, int y, int z) const { return m_.can_float && (w_.at(x, y, z).bits & BIT_FLOATABLE) ? y + 0.5 : w_.floor_level(x, y, z); }

    int raised(int x, int y, int z, int t, float cost) {
        int i = node(x, y, z);
        nodes_[i].type = t; nodes_[i].malus = std::max(nodes_[i].malus, cost);
        return i;
    }
    int blocked(int x, int y, int z) { int i = node(x, y, z); nodes_[i].type = BLOCKED; nodes_[i].malus = -1.0f; return i; }

    int accepted(int x, int y, int z, int jumps, double height, int dx, int dz, int current) {
        if (floor_of(x, y, z) - height > std::max(1.125, static_cast<double>(m_.step))) return -1;
        int t = cached(x, y, z), best = -1;
        float cost = m_.malus[t];
        if (cost >= 0.0f) best = raised(x, y, z, t, cost);
        if (partial(current) && best >= 0 && nodes_[best].malus >= 0.0f && !reach_without_collision(best)) best = -1;
        if (t == WALKABLE) return best;
        if ((best < 0 || nodes_[best].malus < 0.0f) && jumps > 0 && (t != FENCE || m_.over_fences) && t != UNPASSABLE_RAIL && t != DROP_DOWN && t != POWDER_SNOW)
            return jump_on(x, y, z, jumps, height, dx, dz, current);
        if (t == WATER && !m_.can_float) {
            for (int c = y - 1; c > w_.min_y; c--) {
                int u = cached(x, c, z);
                if (u != WATER) return best;
                best = raised(x, c, z, u, m_.malus[u]);
            }
        } else if (t == OPEN) {
            for (int c = y - 1; c >= w_.min_y; c--) {
                if (y - c > m_.fall) return blocked(x, c, z);
                int u = cached(x, c, z);
                if (u != OPEN) return m_.malus[u] >= 0.0f ? raised(x, c, z, u, m_.malus[u]) : blocked(x, c, z);
            }
            return blocked(x, y, z);
        } else if (partial(t) && best < 0) {
            best = node(x, y, z);
            nodes_[best].closed = true; nodes_[best].type = t; nodes_[best].malus = default_malus(t);
        }
        return best;
    }
    static float default_malus(int t) { return t == FENCE || t == DOOR_WOOD_CLOSED || t == DOOR_IRON_CLOSED ? -1.0f : 0.0f; }

    int jump_on(int x, int y, int z, int jumps, double height, int dx, int dz, int current) {
        int above = accepted(x, y + 1, z, jumps - 1, height, dx, dz, current);
        if (above < 0 || m_.width >= 1.0f || (nodes_[above].type != OPEN && nodes_[above].type != WALKABLE)) return above;
        double cx = x - dx + 0.5, cz = z - dz + 0.5, half = m_.width / 2.0;
        Cuboid grow{cx - half, floor_of(floor_i(cx), y + 1, floor_i(cz)) + 0.001, cz - half,
                    cx + half, m_.height + floor_of(nodes_[above].x, nodes_[above].y, nodes_[above].z) - 0.002, cz + half};
        return w_.collides(grow) ? -1 : above;
    }

    int neighbours(int* out, int c) {
        const Node at = nodes_[c];
        int n = 0, jumps = 0;
        int over = cached(at.x, at.y + 1, at.z), current = cached(at.x, at.y, at.z);
        if (m_.malus[over] >= 0.0f && current != STICKY) jumps = static_cast<int>(std::floor(std::max(1.0f, m_.step)));
        double height = floor_of(at.x, at.y, at.z);
        constexpr int sx[4] = {0, 1, 0, -1}, sz[4] = {-1, 0, 1, 0};    // north, east, south, west
        int side[4];
        for (int d = 0; d < 4; d++) {
            int k = side[d] = accepted(at.x + sx[d], at.y, at.z + sz[d], jumps, height, sx[d], sz[d], current);
            if (k >= 0 && !nodes_[k].closed && (nodes_[k].malus >= 0.0f || nodes_[c].malus < 0.0f)) out[n++] = k;
        }
        for (int d = 0; d < 4; d++) {
            int e = (d + 1) % 4;
            if (!diagonal_open(c, side[d], side[e])) continue;
            int k = accepted(at.x + sx[d] + sx[e], at.y, at.z + sz[d] + sz[e], jumps, height, sx[d], sz[d], current);
            if (k >= 0 && !nodes_[k].closed && nodes_[k].type != WALKABLE_DOOR && nodes_[k].malus >= 0.0f) out[n++] = k;
        }
        return n;
    }
    bool diagonal_open(int c, int a, int b) const {
        if (a < 0 || b < 0) return false;
        const Node &p = nodes_[c], &ew = nodes_[a], &ns = nodes_[b];
        if (ns.y > p.y || ew.y > p.y || ew.type == WALKABLE_DOOR || ns.type == WALKABLE_DOOR) return false;
        if (m_.width > 1.0f && (ew.malus > 0.0f || ns.malus > 0.0f)) return false;
        bool posts = ns.type == FENCE && ew.type == FENCE && m_.width < 0.5;
        return (ns.y < p.y || ns.malus >= 0.0f || posts) && (ew.y < p.y || ew.malus >= 0.0f || posts);
    }

    // ---------------------------------------------------------------------------------------------- the game's binary heap
    void insert(int i) { nodes_[i].heap = static_cast<int>(heap_.size()); heap_.push_back(i); up(nodes_[i].heap); }
    int pop() {
        int top = heap_[0];
        heap_[0] = heap_.back();
        heap_.pop_back();
        if (!heap_.empty()) down(0);
        nodes_[top].heap = -1;
        return top;
    }
    void change(int i, float f) {
        float was = nodes_[i].f;
        nodes_[i].f = f;
        if (f < was) up(nodes_[i].heap); else down(nodes_[i].heap);
    }
    void up(int at) {
        int i = heap_[at];
        float f = nodes_[i].f;
        while (at > 0) {
            int p = (at - 1) >> 1;
            if (!(f < nodes_[heap_[p]].f)) break;
            heap_[at] = heap_[p]; nodes_[heap_[at]].heap = at; at = p;
        }
        heap_[at] = i; nodes_[i].heap = at;
    }
    void down(int at) {
        int i = heap_[at], size = static_cast<int>(heap_.size());
        float f = nodes_[i].f;
        while (true) {
            int l = 1 + (at << 1), r = l + 1;
            if (l >= size) break;
            float lf = nodes_[heap_[l]].f, rf = r < size ? nodes_[heap_[r]].f : INFINITY;
            int pick = lf < rf ? l : r;
            if (!((lf < rf ? lf : rf) < f)) break;
            heap_[at] = heap_[pick]; nodes_[heap_[at]].heap = at; at = pick;
        }
        heap_[at] = i; nodes_[i].heap = at;
    }

    const World& w_;
    const Mob& m_;
    int ew_, eh_;
    std::vector<Node> nodes_;
    std::vector<int> heap_;
    std::unordered_map<uint64_t, int> index_, types_;
};

} // namespace mccuda::path
