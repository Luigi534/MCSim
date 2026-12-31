#pragma once
// Where the buildings of Minecraft 26.4.1 start, what pieces each is made of, and what each piece puts in a chunk. The game first decides all of a
// building, from the seed and the ground as it will be; then every chunk it touches gets its part of it, among the decorations.
#include "mccuda/generated/structure_rules.hpp"

namespace mccuda {

enum PieceKind : uint8_t {
    PIECE_POOL, PIECE_IGLOO, PIECE_SHIPWRECK, PIECE_OCEAN_RUIN, PIECE_NETHER_FOSSIL, PIECE_RUINED_PORTAL, PIECE_BURIED_TREASURE, PIECE_SWAMP_HUT, PIECE_JUNGLE_TEMPLE, PIECE_DESERT_PYRAMID,
    MINE_ROOM, MINE_CORRIDOR, MINE_CROSSING, MINE_STAIRS,
    HOLD_STRAIGHT, HOLD_PRISON, HOLD_LEFT, HOLD_RIGHT, HOLD_ROOM, HOLD_STRAIGHT_STAIRS, HOLD_STAIRS, HOLD_FIVE, HOLD_CHEST, HOLD_LIBRARY, HOLD_PORTAL, HOLD_FILLER,
    FORT_BRIDGE, FORT_CROSSING, FORT_ROOM, FORT_STAIRS, FORT_THRONE, FORT_ENTRANCE, FORT_CORRIDOR, FORT_CORRIDOR_CROSSING, FORT_RIGHT, FORT_LEFT, FORT_CORRIDOR_STAIRS,
    FORT_BALCONY, FORT_STALKS, FORT_END
};
// A kind of room of a stronghold or a fortress: where its corner goes from the door before it, its size, how likely and how many
struct RoomRule { PieceKind kind; int8_t x, y; uint8_t width, height, length, weight, most; bool again; uint8_t deeper; };
MCCUDA_HD RoomRule room_rule(int i) {
    static constexpr RoomRule s[] = {
        {HOLD_STRAIGHT, -1, -1, 5, 5, 7, 40, 0}, {HOLD_PRISON, -1, -1, 9, 5, 11, 5, 5}, {HOLD_LEFT, -1, -1, 5, 5, 5, 20, 0}, {HOLD_RIGHT, -1, -1, 5, 5, 5, 20, 0},
        {HOLD_ROOM, -4, -1, 11, 7, 11, 10, 6}, {HOLD_STRAIGHT_STAIRS, -1, -7, 5, 11, 8, 5, 5}, {HOLD_STAIRS, -1, -7, 5, 11, 5, 5, 5}, {HOLD_FIVE, -4, -3, 10, 9, 11, 5, 4},
        {HOLD_CHEST, -1, -1, 5, 5, 7, 5, 4}, {HOLD_LIBRARY, -4, -1, 14, 11, 15, 10, 2, false, 4}, {HOLD_PORTAL, -4, -1, 11, 8, 16, 20, 1, false, 5},
        {FORT_BRIDGE, -1, -3, 5, 10, 19, 30, 0, true}, {FORT_CROSSING, -8, -3, 19, 10, 19, 10, 4}, {FORT_ROOM, -2, 0, 7, 9, 7, 10, 4}, {FORT_STAIRS, -2, 0, 7, 11, 7, 10, 3},
        {FORT_THRONE, -2, 0, 7, 8, 9, 5, 2}, {FORT_ENTRANCE, -5, -3, 13, 14, 13, 5, 1},
        {FORT_CORRIDOR, -1, 0, 5, 7, 5, 25, 0, true}, {FORT_CORRIDOR_CROSSING, -1, 0, 5, 7, 5, 15, 5}, {FORT_RIGHT, -1, 0, 5, 7, 5, 5, 10}, {FORT_LEFT, -1, 0, 5, 7, 5, 5, 10},
        {FORT_CORRIDOR_STAIRS, -1, -7, 5, 14, 10, 10, 3, true}, {FORT_BALCONY, -3, 0, 9, 7, 9, 7, 2}, {FORT_STALKS, -5, -3, 13, 14, 13, 5, 2}};
    return s[i];
}
struct BuiltPiece {
    Box box;
    Pos at;                         // of its template
    int32_t what;                   // the element of a pool, or the template
    PieceKind kind;
    uint8_t turn, mirror;
    int8_t facing;                  // -1: none
    int16_t depth, ground;          // steps from the start; where the ground comes to, from its bottom
    int32_t a, b;                   // its own
    float f;
    bool settled, rigid;            // it found its height; the ground comes to it, not it to the ground
    int32_t first_junction, last_junction, next;
    MCCUDA_HD bool templated() const { return kind >= PIECE_IGLOO && kind <= PIECE_RUINED_PORTAL; }
};
struct BuiltJunction { Pos p; int32_t next; };
struct BuiltStart { int32_t structure, cx, cz, first, count; Box box; };

// What a seed says once and for all
struct WorldPlan {
    int32_t rings[128][2];          // the chunks of the strongholds
    float kernel[24 * 24 * 24];
};

struct Buildings {
    static constexpr int STARTS = 4096, PIECES = 65536, JUNCTIONS = 131072;
    int starts, pieces, junctions, overflows;
    BuiltStart start[STARTS];
    BuiltPiece piece[PIECES];
    BuiltJunction junction[JUNCTIONS];
};

struct Joint { Pos p; int32_t name, target, pool; int16_t front, top, placement, selection; bool rollable; };
struct BuilderWork {
    static constexpr int JOINTS = 64, CHOICES = 1536, WAITING = 4096;
    TerrainWork column;
    uint8_t ground[4][384];
    Joint from[JOINTS], to[JOINTS];
    uint16_t choices[CHOICES];
    struct Next { int32_t piece, space, depth, priority; } waiting[WAITING];
    int32_t taken[WAITING];         // the pieces that took some of each space, the last one first
};

MCCUDA_HD LegacyRandomSource large_feature_random(int64_t seed, int cx, int cz) {
    LegacyRandomSource r = LegacyRandomSource::from_seed(seed);
    uint64_t a = static_cast<uint64_t>(r.next_long()), b = static_cast<uint64_t>(r.next_long());
    return LegacyRandomSource::from_seed(static_cast<int64_t>((static_cast<uint64_t>(static_cast<int64_t>(cx)) * a) ^ (static_cast<uint64_t>(static_cast<int64_t>(cz)) * b) ^ static_cast<uint64_t>(seed)));
}
MCCUDA_HD LegacyRandomSource salted_random(int64_t seed, int x, int z, int salt) {
    return LegacyRandomSource::from_seed(static_cast<int64_t>(static_cast<uint64_t>(static_cast<int64_t>(x)) * 341873128712ull + static_cast<uint64_t>(static_cast<int64_t>(z)) * 132897987541ull
                                                              + static_cast<uint64_t>(seed) + static_cast<uint64_t>(static_cast<int64_t>(salt))));
}

MCCUDA_HD bool spread_here(const SetRule& s, int64_t seed, int cx, int cz) {
    int gx = floor_div(cx, s.spacing), gz = floor_div(cz, s.spacing), limit = s.spacing - s.separation;
    LegacyRandomSource r = salted_random(seed, gx, gz, s.salt);
    int at[2];
    for (int i = 0; i < 2; i++) { at[i] = r.next_int(limit); if (s.triangular) at[i] = (at[i] + r.next_int(limit)) / 2; }
    return gx * s.spacing + at[0] == cx && gz * s.spacing + at[1] == cz;
}
MCCUDA_HD bool thinned_out(const SetRule& s, int64_t seed, int cx, int cz) {
    if (!(s.frequency < 1.0f)) return false;
    if (s.thinned == 0) { LegacyRandomSource r = salted_random(seed, s.salt, cx, cz); return !(next_float(r) < s.frequency); }
    if (s.thinned == 1) {
        LegacyRandomSource r = LegacyRandomSource::from_seed(static_cast<int64_t>((cx >> 4) ^ static_cast<int32_t>(static_cast<uint32_t>(cz >> 4) << 4)) ^ seed);
        r.next_int();
        return r.next_int(static_cast<int>(1.0f / s.frequency)) != 0;
    }
    if (s.thinned == 2) { LegacyRandomSource r = salted_random(seed, cx, cz, 10387320); return !(next_float(r) < s.frequency); }
    LegacyRandomSource r = large_feature_random(seed, cx, cz);
    return !(r.next_double() < static_cast<double>(s.frequency));
}
MCCUDA_HD_FN bool set_starts_here(int set, int64_t seed, const WorldPlan& plan, int cx, int cz) {
    SetRule s = set_rule(set);
    if (s.ring) {
        for (int i = 0; i < 128; i++) if (plan.rings[i][0] == cx && plan.rings[i][1] == cz) return true;
        return false;
    }
    if (!spread_here(s, seed, cx, cz) || thinned_out(s, seed, cx, cz)) return false;
    if (s.avoids >= 0) {
        SetRule o = set_rule(s.avoids);
        for (int x = cx - s.avoided; x <= cx + s.avoided; x++) for (int z = cz - s.avoided; z <= cz + s.avoided; z++)
            if (spread_here(o, seed, x, z) && !thinned_out(o, seed, x, z)) return false;
    }
    return true;
}

MCCUDA_HD int noise_biome(const TerrainState& t, int dim, int x, int y, int z) {
    int16_t b;
    biome_column(t, dim, x & ~3, z & ~3, y & ~3, 1, &b);
    return b;
}
MCCUDA_HD bool has_biome(const uint64_t set[2], int b) { return set[b >> 6] >> (b & 63) & 1; }

inline void plan_world(const TerrainState& t, WorldPlan& plan) {
    beard_kernel(plan.kernel);
    LegacyRandomSource r = LegacyRandomSource::from_seed(t.seed);
    constexpr double PI = 3.141592653589793;
    double angle = r.next_double() * PI * 2.0;
    int in_circle = 0, circle = 0, spread = 3;
    for (int i = 0; i < 128; i++) {
        double far = 4 * 32 + 32 * circle * 6 + (r.next_double() - 0.5) * (32 * 2.5);
        int cx = static_cast<int>(floor(cos(angle) * far + 0.5)), cz = static_cast<int>(floor(sin(angle) * far + 0.5));
        LegacyRandomSource own = LegacyRandomSource::from_seed(r.next_long());
        int found = 0, qx = (cx * 16 + 8) >> 2, qz = (cz * 16 + 8) >> 2, x0 = cx, z0 = cz;
        for (int z = -28; z <= 28; z++) for (int x = -28; x <= 28; x++) {
            if (!has_biome(STRONGHOLD_BIOMES, noise_biome(t, 0, (qx + x) * 4, 0, (qz + z) * 4))) continue;
            if (found == 0 || own.next_int(found + 1) == 0) { x0 = (qx + x) * 4 >> 4; z0 = (qz + z) * 4 >> 4; }
            found++;
        }
        plan.rings[i][0] = x0; plan.rings[i][1] = z0;
        angle += PI * 2 / spread;
        if (++in_circle == spread) {
            circle++;
            in_circle = 0;
            spread += 2 * spread / (circle + 1);
            spread = spread < 128 - i ? spread : 128 - i;
            angle += r.next_double() * PI * 2.0;
        }
    }
}

// Decides the buildings that start in a chunk
struct Builder {
    const TerrainState& t;
    const StructureData& made;
    const WorldPlan& plan;
    BuilderWork& w;
    Buildings& b;
    int dim, cx, cz;
    LegacyRandomSource r;
    StructureRule rule;
    int first = 0;                              // its first piece

    using R = LegacyRandomSource;
    MCCUDA_HD static float f(R& r) { return next_float(r); }
    MCCUDA_HD static int between(R& r, int low, int high) { return r.next_int(high - low + 1) + low; }
    MCCUDA_HD int low() const { return dimension(dim).low; }
    MCCUDA_HD int top() const { return dim == 0 ? 319 : 255; }
    template <typename T> MCCUDA_HD void shuffle(T* list, int n) { for (int i = n; i > 1; i--) { int k = r.next_int(i); T v = list[i - 1]; list[i - 1] = list[k]; list[k] = v; } }

    // The first free block over the ground, or over what is solid of it
    MCCUDA_HD int free_height(int x, int z, bool solid = false) { return low() + lone_column(t, w.column, dim, x, z, solid, nullptr) + 1; }
    MCCUDA_HD bool may_stand(int x, int y, int z) const { return has_biome(rule.biomes, noise_biome(t, dim, x, y, z)); }
    MCCUDA_HD_FN bool may_stand_in_column(int x, int z, int from) const {
        int16_t v[98];
        int start = from >> 2, count = ((dim == 0 ? 319 : 127) >> 2) - start + 1;
        biome_column(t, dim, x & ~3, z & ~3, start * 4, count, v);
        for (int i = 0; i < count; i++) if (has_biome(rule.biomes, v[i])) return true;
        return false;
    }
    MCCUDA_HD bool on_chunk_center(bool solid, Pos& p) {
        int x = cx * 16 + 8, z = cz * 16 + 8;
        if (!may_stand_in_column(x, z, low() - 1)) return false;
        p = {x, free_height(x, z, solid) - 1, z};
        return true;
    }
    MCCUDA_HD void corners(int x, int dx, int z, int dz, int out[4]) { for (int i = 0; i < 4; i++) out[i] = free_height(x + (i & 2 ? dx : 0), z + (i & 1 ? dz : 0)) - 1; }
    MCCUDA_HD int lowest(int x, int dx, int z, int dz) { int h[4]; corners(x, dx, z, dz, h); return imin(imin(h[0], h[1]), imin(h[2], h[3])); }

    MCCUDA_HD BuiltPiece& add(PieceKind kind, Box box) {
        if (b.pieces == Buildings::PIECES) { b.overflows++; b.pieces--; }
        BuiltPiece& p = b.piece[b.pieces++];
        p = BuiltPiece{};
        p.kind = kind; p.box = box; p.facing = -1; p.rigid = true; p.first_junction = p.last_junction = p.next = -1;
        return p;
    }
    MCCUDA_HD BuiltPiece& add_template(PieceKind kind, int piece, Pos at, int turn, int mirror, Pos pivot) {
        BuiltPiece& p = add(kind, piece_box(made.pieces[piece], at, mirror, turn, pivot));
        p.what = piece; p.at = at; p.turn = static_cast<uint8_t>(turn); p.mirror = static_cast<uint8_t>(mirror); p.facing = NORTH;
        return p;
    }

    // ------------------------------------------------------------------------------------------------ those made of jigsaws

    MCCUDA_HD Box element_box(const PoolElement& e, Pos at, int turn) const {
        if (e.kind == ELEMENT_FEATURE) return {at, at};
        Box box = piece_box(made.pieces[made.parts[e.first].piece], at, MIRROR_NONE, turn, {0, 0, 0});
        for (int i = 1; i < e.parts; i++) box.add(piece_box(made.pieces[made.parts[e.first + i].piece], at, MIRROR_NONE, turn, {0, 0, 0}));
        return box;
    }
    MCCUDA_HD_FN int joints(const PoolElement& e, Pos at, int turn, Joint* out) {
        if (e.kind == ELEMENT_FEATURE) { out[0] = {at, -1, 0, POOL_EMPTY, DOWN, SOUTH, 0, 0, true}; return 1; }
        const PieceInfo& t = made.pieces[made.parts[e.first].piece];
        int n = t.joints;
        if (n > BuilderWork::JOINTS) { b.overflows++; n = BuilderWork::JOINTS; }
        for (int i = 0; i < n; i++) {
            const PieceJoint& j = made.joints[t.first_joint + i];
            Pos q = piece_place({j.x, j.y, j.z}, MIRROR_NONE, turn, {0, 0, 0});
            out[i] = {off(at, q.x, q.y, q.z), j.name, j.target, j.pool, static_cast<int16_t>(turned(j.front, turn)), static_cast<int16_t>(turned(j.top, turn)), j.placement_priority, j.selection_priority, j.rollable != 0};
        }
        shuffle(out, n);
        for (int i = 1; i < n; i++) {                   // the first to be chosen first, the others as they came
            Joint v = out[i];
            int k = i;
            for (; k > 0 && out[k - 1].selection < v.selection; k--) out[k] = out[k - 1];
            out[k] = v;
        }
        return n;
    }
    MCCUDA_HD void junction(int piece, Pos p) {
        if (b.junctions == Buildings::JUNCTIONS) { b.overflows++; return; }
        BuiltPiece& q = b.piece[piece];
        b.junction[b.junctions] = {p, -1};
        if (q.last_junction >= 0) b.junction[q.last_junction].next = b.junctions; else q.first_junction = b.junctions;
        q.last_junction = b.junctions++;
    }

    // Spaces: 0 is all that is in reach, k + 1 the inside of the k-th piece; a piece takes its box from the space it was put in
    Box reach;
    MCCUDA_HD_FN bool fits(int space, const Box& box) const {
        const Box& in = space ? b.piece[first + space - 1].box : reach;
        if (!in.holds(box.low) || !in.holds(box.high)) return false;
        for (int i = w.taken[space]; i >= 0; i = b.piece[i].next) if (b.piece[i].box.meets(box)) return false;
        return true;
    }

    MCCUDA_HD_FN bool jigsaw(int structure) {
        int start_y = rule.low == rule.high ? rule.low : between(r, rule.low, rule.high), pick[8] = {};
        Pos start{cx * 16, start_y, cz * 16};
        if (rule.aliases) {
            R q = R::from_seed(t.seed), own = random_at(LegacyPositional::fork(q), start.x, start.y, start.z);
            for (size_t i = 0; i < sizeof(POOL_ALIASES) / sizeof(int); i++) pick[i] = own.next_int(POOL_ALIASES[i]);
        }
        auto real = [&](int pool) -> int { return rule.aliases ? pool_alias(pool, pick) : pool; };
        int turn = r.next_int(4);
        PoolInfo pool = made.pools[real(rule.pool)];
        if (pool.count <= 0) return false;
        int what = made.weighted[pool.first + r.next_int(pool.count)];
        const PoolElement& e = made.elements[what];
        if (e.kind == ELEMENT_EMPTY) return false;
        Pos at = start;
        if (rule.anchor >= 0) {
            int n = joints(e, start, turn, w.from), k = 0;
            while (k < n && w.from[k].name != rule.anchor) k++;
            if (k == n) return false;
            at = {2 * start.x - w.from[k].p.x, 2 * start.y - w.from[k].p.y, 2 * start.z - w.from[k].p.z};
        }
        Box box = element_box(e, at, turn);
        int x = (box.high.x + box.low.x) / 2, z = (box.high.z + box.low.z) / 2, y = at.y;
        if (rule.on_surface) {
            if (!may_stand_in_column(x, z, low())) return false;
            y = start.y + free_height(x, z);
        }
        int up = y - (box.low.y + 1);
        box = box.moved(0, up, 0);
        if (rule.padding && (box.low.y < low() + rule.padding || box.high.y > top() - rule.padding)) return false;
        y += start.y - at.y;
        if (!may_stand(x, y, z)) return false;

        BuiltPiece& c = add(PIECE_POOL, box);
        c.at = off(at, 0, up, 0); c.what = what; c.turn = static_cast<uint8_t>(turn); c.ground = 1; c.a = structure; c.rigid = e.rigid;
        if (rule.depth <= 0) return true;
        reach = {{x - rule.reach, imax(y - rule.reach, low() + rule.padding), z - rule.reach}, {x + rule.reach, imin(y + rule.reach, top() - rule.padding), z + rule.reach}};
        for (int i = 0; i < BuilderWork::WAITING; i++) w.taken[i] = -1;
        w.taken[0] = first;
        int waiting = 0;
        grow(first, 0, 0, waiting, real);
        while (waiting) {                               // the most urgent first, then the first to come
            int k = 0;
            for (int i = 1; i < waiting; i++) if (w.waiting[i].priority > w.waiting[k].priority) k = i;
            BuilderWork::Next n = w.waiting[k];
            for (int i = k + 1; i < waiting; i++) w.waiting[i - 1] = w.waiting[i];
            waiting--;
            grow(n.piece, n.space, n.depth, waiting, real);
        }
        return true;
    }

    template <typename Real>
    MCCUDA_HD_FN void grow(int source, int space, int depth, int& waiting, Real&& real) {
        const BuiltPiece s = b.piece[source];
        const PoolElement& from = made.elements[s.what];
        int own = source - first + 1, joints_from = joints(from, s.at, s.turn, w.from);
        for (int j = 0; j < joints_from; j++) {
            const Joint a = w.from[j];
            Pos next = go(a.p, a.front);
            int local_y = a.p.y - s.box.low.y, base = INT_MIN;
            const PoolInfo& pool = made.pools[real(a.pool)];
            if (pool.count < 0 || (pool.count == 0 && real(a.pool) != POOL_EMPTY)) continue;
            const PoolInfo& other = made.pools[pool.fallback];
            if (other.count <= 0 && pool.fallback != POOL_EMPTY) continue;
            int in = s.box.holds(next) ? own : space, n = 0;
            if (own >= BuilderWork::WAITING || pool.count + other.count > BuilderWork::CHOICES) { b.overflows++; return; }
            if (depth != rule.depth) {
                for (int i = 0; i < pool.count; i++) w.choices[n++] = made.weighted[pool.first + i];
                shuffle(w.choices, n);
            }
            for (int i = 0; i < other.count; i++) w.choices[n + i] = made.weighted[other.first + i];
            if (other.count > 0) { shuffle(w.choices + n, other.count); n += other.count; }
            for (int i = 0; i < n; i++) {
                if (made.elements[w.choices[i]].kind == ELEMENT_EMPTY) break;
                if (attach(source, s, from, a, next, local_y, base, in, w.choices[i], depth, waiting, real)) break;
            }
        }
    }

    template <typename Real>
    MCCUDA_HD_FN bool attach(int source, const BuiltPiece& s, const PoolElement& from, const Joint& a, Pos next, int local_y, int& base, int in, int what, int depth, int& waiting, Real&& real) {
        const PoolElement& e = made.elements[what];
        int turns[4] = {0, 1, 2, 3};
        shuffle(turns, 4);
        for (int k = 0; k < 4; k++) {
            int turn = turns[k], n = joints(e, {0, 0, 0}, turn, w.to), grown = 0;
            Box at_zero = element_box(e, {0, 0, 0}, turn);
            if (rule.grows && at_zero.high.y - at_zero.low.y + 1 <= 16)
                for (int i = 0; i < n; i++) {
                    if (!at_zero.holds(go(w.to[i].p, w.to[i].front))) continue;
                    const PoolInfo& child = made.pools[real(w.to[i].pool)];
                    if (child.count >= 0) grown = imax(grown, imax(child.tallest, made.pools[child.fallback].tallest));
                }
            for (int i = 0; i < n; i++) {
                const Joint& c = w.to[i];
                if (a.front != opposite(c.front) || !(a.rollable || a.top == c.top) || (c.name >= 0 && c.name != a.target)) continue;
                Pos at{next.x - c.p.x, next.y - c.p.y, next.z - c.p.z};
                Box box = at_zero.moved(at.x, at.y, at.z);
                int delta = local_y - c.p.y + step_y(a.front), y;
                auto ground = [&]() -> int { if (base == INT_MIN) base = free_height(a.p.x, a.p.z); return base; };
                if (from.rigid && e.rigid) y = s.box.low.y + delta;
                else y = ground() - c.p.y;
                int up = y - box.low.y;
                box = box.moved(0, up, 0);
                if (grown > 0) box.high.y = imax(box.high.y, box.low.y + imax(grown + 1, box.high.y - box.low.y));
                if (!fits(in, box)) continue;
                int own_ground = e.rigid ? s.ground - delta : 1, piece = b.pieces;
                BuiltPiece& p = add(PIECE_POOL, box);
                p.at = off(at, 0, up, 0); p.what = what; p.turn = static_cast<uint8_t>(turn); p.ground = static_cast<int16_t>(own_ground); p.a = s.a; p.rigid = e.rigid;
                p.next = w.taken[in];
                w.taken[in] = piece;
                int meet = from.rigid ? s.box.low.y + local_y : e.rigid ? y + c.p.y : ground() + delta / 2;
                junction(source, {next.x, meet - local_y + s.ground, next.z});
                junction(piece, {a.p.x, meet - c.p.y + own_ground, a.p.z});
                if (depth + 1 <= rule.depth) {
                    if (waiting == BuilderWork::WAITING) b.overflows++;
                    else w.waiting[waiting++] = {piece, in, depth + 1, a.placement};
                }
                return true;
            }
        }
        return false;
    }

    // ------------------------------------------------------------------------------------------------ those of a few templates

    MCCUDA_HD_FN bool igloo() {
        Pos p;
        if (!on_chunk_center(false, p) || !may_stand(p.x, p.y, p.z)) return false;
        int turn = r.next_int(4);
        Pos at{cx * 16, 90, cz * 16};
        if (r.next_double() < 0.5) {
            int deep = r.next_int(8) + 4;
            add_template(PIECE_IGLOO, Piece::IGLOO_BOTTOM, off(at, 0, -3 - deep * 3, -2), turn, MIRROR_NONE, {3, 6, 7});
            for (int i = 0; i < deep - 1; i++) add_template(PIECE_IGLOO, Piece::IGLOO_MIDDLE, off(at, 2, -3 - i * 3, 4), turn, MIRROR_NONE, {1, 3, 1});
        }
        add_template(PIECE_IGLOO, Piece::IGLOO_TOP, at, turn, MIRROR_NONE, {3, 5, 5});
        return true;
    }

    MCCUDA_HD_FN bool shipwreck() {
        constexpr uint16_t beached[] = {Piece::SHIPWRECK_WITH_MAST, Piece::SHIPWRECK_SIDEWAYS_FULL, Piece::SHIPWRECK_SIDEWAYS_FRONTHALF, Piece::SHIPWRECK_SIDEWAYS_BACKHALF, Piece::SHIPWRECK_RIGHTSIDEUP_FULL,
            Piece::SHIPWRECK_RIGHTSIDEUP_FRONTHALF, Piece::SHIPWRECK_RIGHTSIDEUP_BACKHALF, Piece::SHIPWRECK_WITH_MAST_DEGRADED, Piece::SHIPWRECK_RIGHTSIDEUP_FULL_DEGRADED,
            Piece::SHIPWRECK_RIGHTSIDEUP_FRONTHALF_DEGRADED, Piece::SHIPWRECK_RIGHTSIDEUP_BACKHALF_DEGRADED};
        constexpr uint16_t sunk[] = {Piece::SHIPWRECK_WITH_MAST, Piece::SHIPWRECK_UPSIDEDOWN_FULL, Piece::SHIPWRECK_UPSIDEDOWN_FRONTHALF, Piece::SHIPWRECK_UPSIDEDOWN_BACKHALF, Piece::SHIPWRECK_SIDEWAYS_FULL,
            Piece::SHIPWRECK_SIDEWAYS_FRONTHALF, Piece::SHIPWRECK_SIDEWAYS_BACKHALF, Piece::SHIPWRECK_RIGHTSIDEUP_FULL, Piece::SHIPWRECK_RIGHTSIDEUP_FRONTHALF, Piece::SHIPWRECK_RIGHTSIDEUP_BACKHALF,
            Piece::SHIPWRECK_WITH_MAST_DEGRADED, Piece::SHIPWRECK_UPSIDEDOWN_FULL_DEGRADED, Piece::SHIPWRECK_UPSIDEDOWN_FRONTHALF_DEGRADED, Piece::SHIPWRECK_UPSIDEDOWN_BACKHALF_DEGRADED,
            Piece::SHIPWRECK_SIDEWAYS_FULL_DEGRADED, Piece::SHIPWRECK_SIDEWAYS_FRONTHALF_DEGRADED, Piece::SHIPWRECK_SIDEWAYS_BACKHALF_DEGRADED, Piece::SHIPWRECK_RIGHTSIDEUP_FULL_DEGRADED,
            Piece::SHIPWRECK_RIGHTSIDEUP_FRONTHALF_DEGRADED, Piece::SHIPWRECK_RIGHTSIDEUP_BACKHALF_DEGRADED};
        Pos p;
        if (!on_chunk_center(!rule.variant, p) || !may_stand(p.x, p.y, p.z)) return false;
        int turn = r.next_int(4), piece = rule.variant ? beached[r.next_int(11)] : sunk[r.next_int(20)];
        BuiltPiece& q = add_template(PIECE_SHIPWRECK, piece, {cx * 16, 90, cz * 16}, turn, MIRROR_NONE, {4, 0, 15});
        q.a = rule.variant;
        const int32_t* size = made.pieces[piece].size;
        if (size[0] > 32 || size[1] > 32) {
            int dx = q.box.high.x - q.box.low.x + 1, dz = q.box.high.z - q.box.low.z + 1, h[4];
            if (rule.variant) q.at.y = lowest(q.box.low.x, q.box.low.z, dx, dz) - size[1] / 2 - r.next_int(3);
            else { corners(q.box.low.x, dx, q.box.low.z, dz, h); q.at.y = (h[0] + h[1] + h[2] + h[3]) / 4; }
            q.settled = true;
        }
        return true;
    }

    MCCUDA_HD void ruin(Pos at, int turn, bool large, float whole) {
        constexpr uint16_t warm[] = {Piece::UNDERWATER_RUIN_WARM_1, Piece::UNDERWATER_RUIN_WARM_2, Piece::UNDERWATER_RUIN_WARM_3, Piece::UNDERWATER_RUIN_WARM_4, Piece::UNDERWATER_RUIN_WARM_5,
            Piece::UNDERWATER_RUIN_WARM_6, Piece::UNDERWATER_RUIN_WARM_7, Piece::UNDERWATER_RUIN_WARM_8};
        constexpr uint16_t big_warm[] = {Piece::UNDERWATER_RUIN_BIG_WARM_4, Piece::UNDERWATER_RUIN_BIG_WARM_5, Piece::UNDERWATER_RUIN_BIG_WARM_6, Piece::UNDERWATER_RUIN_BIG_WARM_7};
        constexpr uint16_t cold[3][8] = {
            {Piece::UNDERWATER_RUIN_BRICK_1, Piece::UNDERWATER_RUIN_BRICK_2, Piece::UNDERWATER_RUIN_BRICK_3, Piece::UNDERWATER_RUIN_BRICK_4, Piece::UNDERWATER_RUIN_BRICK_5, Piece::UNDERWATER_RUIN_BRICK_6,
             Piece::UNDERWATER_RUIN_BRICK_7, Piece::UNDERWATER_RUIN_BRICK_8},
            {Piece::UNDERWATER_RUIN_CRACKED_1, Piece::UNDERWATER_RUIN_CRACKED_2, Piece::UNDERWATER_RUIN_CRACKED_3, Piece::UNDERWATER_RUIN_CRACKED_4, Piece::UNDERWATER_RUIN_CRACKED_5,
             Piece::UNDERWATER_RUIN_CRACKED_6, Piece::UNDERWATER_RUIN_CRACKED_7, Piece::UNDERWATER_RUIN_CRACKED_8},
            {Piece::UNDERWATER_RUIN_MOSSY_1, Piece::UNDERWATER_RUIN_MOSSY_2, Piece::UNDERWATER_RUIN_MOSSY_3, Piece::UNDERWATER_RUIN_MOSSY_4, Piece::UNDERWATER_RUIN_MOSSY_5, Piece::UNDERWATER_RUIN_MOSSY_6,
             Piece::UNDERWATER_RUIN_MOSSY_7, Piece::UNDERWATER_RUIN_MOSSY_8}};
        constexpr uint16_t big_cold[3][4] = {
            {Piece::UNDERWATER_RUIN_BIG_BRICK_1, Piece::UNDERWATER_RUIN_BIG_BRICK_2, Piece::UNDERWATER_RUIN_BIG_BRICK_3, Piece::UNDERWATER_RUIN_BIG_BRICK_8},
            {Piece::UNDERWATER_RUIN_BIG_CRACKED_1, Piece::UNDERWATER_RUIN_BIG_CRACKED_2, Piece::UNDERWATER_RUIN_BIG_CRACKED_3, Piece::UNDERWATER_RUIN_BIG_CRACKED_8},
            {Piece::UNDERWATER_RUIN_BIG_MOSSY_1, Piece::UNDERWATER_RUIN_BIG_MOSSY_2, Piece::UNDERWATER_RUIN_BIG_MOSSY_3, Piece::UNDERWATER_RUIN_BIG_MOSSY_8}};
        auto put = [&](int piece, float left) {
            BuiltPiece& p = add_template(PIECE_OCEAN_RUIN, piece, at, turn, MIRROR_NONE, {0, 0, 0});
            p.f = left; p.a = rule.variant; p.b = large;
        };
        if (rule.variant) { put(large ? big_warm[r.next_int(4)] : warm[r.next_int(8)], whole); return; }
        int k = r.next_int(large ? 4 : 8);
        for (int i = 0; i < 3; i++) put(large ? big_cold[i][k] : cold[i][k], i == 0 ? whole : i == 1 ? 0.7f : 0.5f);
    }
    MCCUDA_HD_FN bool ocean_ruin() {
        Pos p, at{cx * 16, 90, cz * 16};
        if (!on_chunk_center(true, p) || !may_stand(p.x, p.y, p.z)) return false;
        int turn = r.next_int(4);
        bool large = f(r) <= rule.large;
        ruin(at, turn, large, large ? 0.9f : 0.8f);
        if (!large || f(r) > rule.cluster) return true;
        auto far = [&](int x, int z, int turn) -> Pos { Pos q = piece_place({x, 0, z}, MIRROR_NONE, turn, {0, 0, 0}); return q; };
        Pos c = far(15, 15, turn);
        Box parent = Box::of(at, off(at, c.x, 0, c.z)), next;
        constexpr int8_t around[8][6] = {{-16, 1, 8, 16, 1, 7}, {-16, 1, 8, 0, 1, 7}, {-16, 1, 8, -16, 4, 8}, {0, 1, 7, 16, 1, 7}, {0, 1, 7, -16, 4, 6}, {16, 1, 7, 16, 3, 8}, {16, 1, 7, 0, 1, 7}, {16, 1, 7, -16, 4, 8}};
        Pos places[8];
        for (int i = 0; i < 8; i++) {
            int x = around[i][0] + between(r, around[i][1], around[i][2]), z = around[i][3] + between(r, around[i][4], around[i][5]);
            places[i] = off(parent.low, x, 0, z);
        }
        int left = 8;
        for (int i = between(r, 4, 8); i > 0; i--) {
            int k = r.next_int(left);
            Pos q = places[k];
            left--;
            for (int j = k; j < left; j++) places[j] = places[j + 1];
            int own = r.next_int(4);
            c = far(5, 6, own);
            next = Box::of(q, off(q, c.x, 0, c.z));
            if (!next.meets(parent)) ruin(q, own, false, 0.8f);
        }
        return true;
    }

    MCCUDA_HD_FN bool nether_fossil() {
        constexpr uint16_t fossils[] = {Piece::NETHER_FOSSILS_FOSSIL_1, Piece::NETHER_FOSSILS_FOSSIL_2, Piece::NETHER_FOSSILS_FOSSIL_3, Piece::NETHER_FOSSILS_FOSSIL_4, Piece::NETHER_FOSSILS_FOSSIL_5,
            Piece::NETHER_FOSSILS_FOSSIL_6, Piece::NETHER_FOSSILS_FOSSIL_7, Piece::NETHER_FOSSILS_FOSSIL_8, Piece::NETHER_FOSSILS_FOSSIL_9, Piece::NETHER_FOSSILS_FOSSIL_10, Piece::NETHER_FOSSILS_FOSSIL_11,
            Piece::NETHER_FOSSILS_FOSSIL_12, Piece::NETHER_FOSSILS_FOSSIL_13, Piece::NETHER_FOSSILS_FOSSIL_14};
        int x = cx * 16 + r.next_int(16), z = cz * 16 + r.next_int(16), y = between(r, rule.low, rule.high), sea = dimension(dim).sea;
        if (!may_stand(x, y, z)) return false;              // the same at every height there: no need to look at the ground
        lone_column(t, w.column, dim, x, z, false, w.ground[0]);
        while (y > sea) {
            y--;
            if (w.ground[0][y + 1] == AIR_ && w.ground[0][y] == SOLID_) break;
        }
        if (y <= sea) return false;
        int turn = r.next_int(4);
        add_template(PIECE_NETHER_FOSSIL, fossils[r.next_int(14)], {x, y, z}, turn, MIRROR_NONE, {0, 0, 0});
        return true;
    }

    MCCUDA_HD_FN bool ruined_portal() {
        constexpr uint16_t portals[] = {Piece::RUINED_PORTAL_PORTAL_1, Piece::RUINED_PORTAL_PORTAL_2, Piece::RUINED_PORTAL_PORTAL_3, Piece::RUINED_PORTAL_PORTAL_4, Piece::RUINED_PORTAL_PORTAL_5,
            Piece::RUINED_PORTAL_PORTAL_6, Piece::RUINED_PORTAL_PORTAL_7, Piece::RUINED_PORTAL_PORTAL_8, Piece::RUINED_PORTAL_PORTAL_9, Piece::RUINED_PORTAL_PORTAL_10};
        constexpr uint16_t giants[] = {Piece::RUINED_PORTAL_GIANT_PORTAL_1, Piece::RUINED_PORTAL_GIANT_PORTAL_2, Piece::RUINED_PORTAL_GIANT_PORTAL_3};
        PortalSetup s = portal_setup(rule.first);
        if (rule.variant > 1) {
            float total = 0.0f, v = f(r);
            for (int i = 0; i < rule.variant; i++) total += portal_setup(rule.first + i).weight;
            for (int i = 0; i < rule.variant; i++) { s = portal_setup(rule.first + i); v -= s.weight / total; if (v < 0.0f) break; }
        }
        bool pocket = s.air_pocket == 0.0f ? false : s.air_pocket == 1.0f ? true : f(r) < s.air_pocket;
        int piece = f(r) < 0.05f ? giants[r.next_int(3)] : portals[r.next_int(10)];
        int turn = r.next_int(4), mirror = f(r) < 0.5f ? MIRROR_NONE : MIRROR_FRONT_BACK;
        const PieceInfo& info = made.pieces[piece];
        Pos pivot{info.size[0] / 2, 0, info.size[2] / 2}, at{cx * 16, 0, cz * 16};
        Box box = piece_box(info, at, mirror, turn, pivot);
        Pos c = box.center();
        bool on_floor = s.place == PORTAL_ON_OCEAN_FLOOR;
        int surface = free_height(c.x, c.z, on_floor) - 1, tall = box.high.y - box.low.y + 1, least = low() + 15, y;
        auto inside = [&](int from, int to) -> int { return from < to ? between(r, from, to) : to; };
        switch (s.place) {
        case PORTAL_IN_NETHER: y = pocket ? between(r, 32, 100) : f(r) < 0.5f ? between(r, 27, 29) : between(r, 29, 100); break;
        case PORTAL_IN_MOUNTAIN: y = inside(70, surface - tall); break;
        case PORTAL_UNDERGROUND: y = inside(least, surface - tall); break;
        case PORTAL_PARTLY_BURIED: y = surface - tall + between(r, 2, 8); break;
        default: y = surface;
        }
        Dimension d = dimension(dim);
        for (int i = 0; i < 4; i++) lone_column(t, w.column, dim, i & 1 ? box.high.x : box.low.x, i & 2 ? box.high.z : box.low.z, false, w.ground[i]);
        for (; y > least; y--) {
            int held = 0;
            for (int i = 0; i < 4; i++) {
                uint8_t g = y >= d.low && y < d.low + d.height ? w.ground[i][y - d.low] : static_cast<uint8_t>(AIR_);
                held += on_floor ? g == SOLID_ : g != AIR_;
            }
            if (held >= 3) break;
        }
        at.y = y;
        int biome = noise_biome(t, dim, at.x, at.y, at.z);
        if (!has_biome(rule.biomes, biome)) return false;
        bool cold = s.can_be_cold && biome_temperature(t, biome, at.x, at.y, at.z, d.sea) < 0.15f;
        BuiltPiece& p = add_template(PIECE_RUINED_PORTAL, piece, at, turn, mirror, pivot);
        p.a = s.place; p.f = s.moss;
        p.b = int(cold) | pocket << 1 | s.overgrown << 2 | s.vines << 3 | s.blackstone << 4;
        return true;
    }

    // ------------------------------------------------------------------------------------------------ those built room by room

    // A box in front of a foot, looking that way
    MCCUDA_HD static Box ahead(Pos f, int x, int y, int width, int height, int length, int d) {
        int y0 = f.y + y, y1 = y0 + height - 1;
        if (d == NORTH) return {{f.x + x, y0, f.z - length + 1}, {f.x + x + width - 1, y1, f.z}};
        if (d == SOUTH) return {{f.x + x, y0, f.z}, {f.x + x + width - 1, y1, f.z + length - 1}};
        if (d == WEST) return {{f.x - length + 1, y0, f.z + x}, {f.x, y1, f.z + x + width - 1}};
        return {{f.x, y0, f.z + x}, {f.x + length - 1, y1, f.z + x + width - 1}};
    }
    MCCUDA_HD int hit(const Box& box) const { for (int i = first; i < b.pieces; i++) if (b.piece[i].box.meets(box)) return i; return -1; }
    MCCUDA_HD bool coin() { return r.next_bits(1) != 0; }
    MCCUDA_HD Box whole() const { Box box = b.piece[first].box; for (int i = first + 1; i < b.pieces; i++) box.add(b.piece[i].box); return box; }
    MCCUDA_HD void lift(int dy) {
        for (int i = first; i < b.pieces; i++) {
            b.piece[i].box = b.piece[i].box.moved(0, dy, 0);
            for (int j = b.piece[i].first_junction; j >= 0; j = b.junction[j].next) b.junction[j].p.y += dy;
        }
    }
    MCCUDA_HD int sink(int sea) {                   // under the sea, 10 blocks at least
        Box box = whole();
        int tall = box.high.y - box.low.y + 1, y = tall + low() + 1;
        if (y < sea - 10) y += r.next_int(sea - 10 - y);
        lift(y - box.high.y);
        return y - box.high.y;
    }
    MCCUDA_HD BuiltPiece& room(PieceKind kind, Box box, int facing, int depth) {
        BuiltPiece& p = add(kind, box);
        p.facing = static_cast<int8_t>(facing); p.depth = static_cast<int16_t>(depth);
        return p;
    }

    MCCUDA_HD_FN int dig(Pos f, int d, int depth) {
        const Box start = b.piece[first].box;
        if (depth > 8 || iabs(f.x - start.low.x) > 80 || iabs(f.z - start.low.z) > 80) return -1;
        depth++;
        int chosen = r.next_int(100), made_piece = b.pieces;
        if (chosen >= 80) {
            Box box = ahead(f, -1, 0, 5, r.next_int(4) == 0 ? 7 : 3, 5, d);
            if (hit(box) >= 0) return -1;
            BuiltPiece& p = room(MINE_CROSSING, box, -1, depth);
            p.a = d;
        } else if (chosen >= 70) {
            Box box = ahead(f, 0, -5, 3, 8, 9, d);
            if (hit(box) >= 0) return -1;
            room(MINE_STAIRS, box, d, depth);
        } else {
            int n = r.next_int(3) + 2;
            for (; n > 0; n--) if (hit(ahead(f, 0, 0, 3, 3, n * 5, d)) < 0) break;
            if (!n) return -1;
            BuiltPiece& p = room(MINE_CORRIDOR, ahead(f, 0, 0, 3, 3, n * 5, d), d, depth);
            p.a = n;
            p.b = r.next_int(3) == 0 ? 1 : 0;                       // 1: rails, 2: spiders
            if (!p.b && r.next_int(23) == 0) p.b = 2;
        }
        dig_on(made_piece);
        return made_piece;
    }
    MCCUDA_HD_FN void dig_on(int piece) {
        const BuiltPiece p = b.piece[piece];
        Pos lo = p.box.low, hi = p.box.high;
        int depth = p.depth, d = p.facing;
        if (p.kind == MINE_STAIRS) dig(d == NORTH ? off(lo, 0, 0, -1) : d == SOUTH ? Pos{lo.x, lo.y, hi.z + 1} : d == WEST ? off(lo, -1, 0, 0) : Pos{hi.x + 1, lo.y, lo.z}, d, depth);
        if (p.kind == MINE_CROSSING) {
            Pos north = off(lo, 1, 0, -1), south{lo.x + 1, lo.y, hi.z + 1}, west = off(lo, -1, 0, 1), east{hi.x + 1, lo.y, lo.z + 1};
            if (p.a != SOUTH) dig(north, NORTH, depth);
            if (p.a != NORTH) dig(south, SOUTH, depth);
            if (p.a != EAST) dig(west, WEST, depth);
            if (p.a != WEST) dig(east, EAST, depth);
            if (hi.y - lo.y + 1 > 3) {
                if (coin()) dig(off(north, 0, 4, 0), NORTH, depth);
                if (coin()) dig(off(west, 0, 4, 0), WEST, depth);
                if (coin()) dig(off(east, 0, 4, 0), EAST, depth);
                if (coin()) dig(off(south, 0, 4, 0), SOUTH, depth);
            }
        }
        if (p.kind != MINE_CORRIDOR) return;
        int end = r.next_int(4), y = lo.y - 1 + r.next_int(3), x = d == EAST ? hi.x - 3 : lo.x, z = d == SOUTH ? hi.z - 3 : lo.z;
        if (axis_of(d) == AXIS_Z) {
            if (end <= 1) dig({lo.x, y, d == NORTH ? lo.z - 1 : hi.z + 1}, d, depth);
            else if (end == 2) dig({lo.x - 1, y, z}, WEST, depth);
            else dig({hi.x + 1, y, z}, EAST, depth);
        } else {
            if (end <= 1) dig({d == WEST ? lo.x - 1 : hi.x + 1, y, lo.z}, d, depth);
            else if (end == 2) dig({x, y, lo.z - 1}, NORTH, depth);
            else dig({x, y, hi.z + 1}, SOUTH, depth);
        }
        if (depth >= 8) return;
        if (axis_of(d) == AXIS_X)
            for (int x = lo.x + 3; x + 3 <= hi.x; x += 5) {
                int k = r.next_int(5);
                if (k == 0) dig({x, lo.y, lo.z - 1}, NORTH, depth + 1);
                if (k == 1) dig({x, lo.y, hi.z + 1}, SOUTH, depth + 1);
            }
        else
            for (int z = lo.z + 3; z + 3 <= hi.z; z += 5) {
                int k = r.next_int(5);
                if (k == 0) dig({lo.x - 1, lo.y, z}, WEST, depth + 1);
                if (k == 1) dig({hi.x + 1, lo.y, z}, EAST, depth + 1);
            }
    }
    MCCUDA_HD_FN bool mineshaft() {
        r.next_double();
        int x = cx * 16 + 2, z = cz * 16 + 2, sx = r.next_int(6), sy = r.next_int(6), sz = r.next_int(6);
        Box box{{x, 50, z}, {x + 7 + sx, 54 + sy, z + 7 + sz}};
        room(MINE_ROOM, box, -1, 0);
        int space = imax(box.high.y - box.low.y + 1 - 4, 1);
        constexpr int sides[] = {NORTH, SOUTH, WEST, EAST};
        for (int d : sides) {                       // the ways out, each a hole in the wall: two places, low and high
            bool along_x = axis_of(d) == AXIS_Z;
            int span = along_x ? 8 + sx : 8 + sz;
            for (int pos = 0; pos < span; pos += 4) {
                pos += r.next_int(span);
                if (pos + 3 > span) break;
                int y = box.low.y + r.next_int(space) + 1;
                Pos f = d == NORTH ? Pos{x + pos, y, z - 1} : d == SOUTH ? Pos{x + pos, y, box.high.z + 1} : d == WEST ? Pos{x - 1, y, z + pos} : Pos{box.high.x + 1, y, z + pos};
                int child = dig(f, d, 0);
                if (child < 0) continue;
                Box c = b.piece[child].box;
                if (along_x) { c.low.z = d == NORTH ? z : box.high.z - 1; c.high.z = c.low.z + 1; } else { c.low.x = d == WEST ? x : box.high.x - 1; c.high.x = c.low.x + 1; }
                junction(first, c.low);
                junction(first, c.high);
            }
        }
        int sea = dimension(dim).sea, dy;
        if (rule.variant) {
            Pos c = whole().center();
            int top = free_height(c.x, c.z);
            dy = (top <= sea ? sea : between(r, sea, top)) - c.y;
            lift(dy);
        } else dy = sink(sea);
        return may_stand(cx * 16 + 8, 50 + dy, cz * 16);
    }

    struct Rooms {
        int placed[24], previous, imposed, portal, waiting;
        bool fort;
    };
    MCCUDA_HD_FN int one_room(Rooms& s, int kind, Pos f, int d, int depth) {
        RoomRule q = room_rule(kind);
        Box box = ahead(f, q.x, q.y, q.width, q.height, q.length, d);
        if (box.low.y <= 10) return -1;
        if (hit(box) >= 0) {
            if (q.kind != HOLD_LIBRARY) return -1;
            box = ahead(f, q.x, q.y, q.width, 6, q.length, d);
            if (hit(box) >= 0) return -1;
        }
        int at = b.pieces;
        BuiltPiece& p = room(q.kind, box, d, depth);
        if (q.kind < HOLD_PORTAL) p.a = r.next_int(5);              // its door
        if (q.kind == HOLD_FIVE) { for (int i = 0; i < 3; i++) p.b |= coin() << i; p.b |= (r.next_int(3) > 0) << 3; }
        if (q.kind == HOLD_STRAIGHT) for (int i = 0; i < 2; i++) p.b |= (r.next_int(2) == 0) << i;
        if (q.kind == HOLD_ROOM) p.b = r.next_int(5);
        if (q.kind == FORT_LEFT || q.kind == FORT_RIGHT) p.b = r.next_int(3) == 0;
        return at;
    }
    MCCUDA_HD_FN int bridge_end(Pos f, int d, int depth, bool keep) {
        Box box = ahead(f, -1, -3, 5, 10, 8, d);
        if (box.low.y <= 10 || hit(box) >= 0) return -1;
        int seed = r.next_int(), at = b.pieces;
        if (!keep) return -1;
        room(FORT_END, box, d, depth).a = seed;
        return at;
    }
    MCCUDA_HD_FN int any_room(Rooms& s, Pos f, int d, int depth, bool castle) {
        int from = !s.fort ? 0 : castle ? 17 : 11, to = !s.fort ? 11 : castle ? 24 : 17, total = 0;
        bool some = false;
        for (int i = from; i < to; i++) {
            RoomRule q = room_rule(i);
            if (q.most && s.placed[i] >= q.most) continue;          // no more of them: out of the list
            some |= q.most > 0;
            total += q.weight;
        }
        if (!s.fort) {
            if (!some) return -1;
            if (s.imposed >= 0) { int at = one_room(s, s.imposed, f, d, depth); s.imposed = -1; if (at >= 0) return at; }
        }
        for (int t = 0; t < 5 && (!s.fort || (some && total > 0 && depth <= 30)); t++) {
            int v = r.next_int(total);
            for (int i = from; i < to; i++) {
                RoomRule q = room_rule(i);
                if (q.most && s.placed[i] >= q.most) continue;
                v -= q.weight;
                if (v >= 0) continue;
                if ((q.deeper && depth <= q.deeper) || (s.previous == i && !q.again)) break;
                int at = one_room(s, i, f, d, depth);
                if (at >= 0) { s.placed[i]++; s.previous = i; return at; }
            }
        }
        if (s.fort) return bridge_end(f, d, depth, true);
        Box box = ahead(f, -1, -1, 5, 5, 4, d);
        int wall = hit(box);
        if (wall < 0 || b.piece[wall].box.low.y != box.low.y || box.low.y <= 1) return -1;
        for (int n = 2; n >= 1; n--) {
            if (b.piece[wall].box.meets(ahead(f, -1, -1, 5, 5, n, d))) continue;
            wall = b.pieces;
            room(HOLD_FILLER, ahead(f, -1, -1, 5, 5, n + 1, d), d, depth).a = n + 1;
            return wall;
        }
        return -1;
    }
    // way: 0 ahead, u blocks aside and v up; 1 left, 2 right, u blocks up and v along
    MCCUDA_HD_FN void door(Rooms& s, int piece, int way, int u, int v, bool castle = false) {
        const BuiltPiece p = b.piece[piece];
        Pos lo = p.box.low, hi = p.box.high, f;
        int d = p.facing;
        bool along_z = axis_of(d) == AXIS_Z;
        if (way == 0) f = d == NORTH ? off(lo, u, v, -1) : d == SOUTH ? Pos{lo.x + u, lo.y + v, hi.z + 1} : d == WEST ? off(lo, -1, v, u) : Pos{hi.x + 1, lo.y + v, lo.z + u};
        else if (way == 1) { f = along_z ? off(lo, -1, u, v) : off(lo, v, u, -1); d = along_z ? WEST : NORTH; }
        else { f = along_z ? Pos{hi.x + 1, lo.y + u, lo.z + v} : Pos{lo.x + v, lo.y + u, hi.z + 1}; d = along_z ? EAST : SOUTH; }
        const Box start = b.piece[first].box;
        if (!s.fort && p.depth > 50) return;
        if (iabs(f.x - start.low.x) > 112 || iabs(f.z - start.low.z) > 112) { if (s.fort) bridge_end(f, d, p.depth, false); return; }
        int at = any_room(s, f, d, p.depth + 1, castle);
        if (at < 0) return;
        if (s.waiting == BuilderWork::WAITING) b.overflows++; else w.taken[s.waiting++] = at;
    }
    MCCUDA_HD_FN void doors(Rooms& s, int piece) {
        int flags = b.piece[piece].b, d = b.piece[piece].facing;
        bool back = d == WEST || d == NORTH, left = d == NORTH || d == EAST;
        switch (b.piece[piece].kind) {
        case HOLD_STAIRS: if (piece == first) s.imposed = 7; door(s, piece, 0, 1, 1); break;
        case HOLD_CHEST: case HOLD_PRISON: case HOLD_STRAIGHT_STAIRS: door(s, piece, 0, 1, 1); break;
        case HOLD_STRAIGHT: door(s, piece, 0, 1, 1); if (flags & 1) door(s, piece, 1, 1, 2); if (flags & 2) door(s, piece, 2, 1, 2); break;
        case HOLD_LEFT: door(s, piece, left ? 1 : 2, 1, 1); break;
        case HOLD_RIGHT: door(s, piece, left ? 2 : 1, 1, 1); break;
        case HOLD_ROOM: door(s, piece, 0, 4, 1); door(s, piece, 1, 1, 4); door(s, piece, 2, 1, 4); break;
        case HOLD_PORTAL: s.portal = piece; break;
        case HOLD_FIVE: {
            int a = back ? 5 : 3, c = back ? 3 : 5;
            door(s, piece, 0, 5, 1);
            if (flags & 1) door(s, piece, 1, a, 1);
            if (flags & 2) door(s, piece, 1, c, 7);
            if (flags & 4) door(s, piece, 2, a, 1);
            if (flags & 8) door(s, piece, 2, c, 7);
            break;
        }
        case FORT_BRIDGE: door(s, piece, 0, 1, 3); break;
        case FORT_CROSSING: door(s, piece, 0, 8, 3); door(s, piece, 1, 3, 8); door(s, piece, 2, 3, 8); break;
        case FORT_ROOM: door(s, piece, 0, 2, 0); door(s, piece, 1, 0, 2); door(s, piece, 2, 0, 2); break;
        case FORT_STAIRS: door(s, piece, 2, 6, 2); break;
        case FORT_ENTRANCE: door(s, piece, 0, 5, 3, true); break;
        case FORT_CORRIDOR: case FORT_CORRIDOR_STAIRS: door(s, piece, 0, 1, 0, true); break;
        case FORT_CORRIDOR_CROSSING: door(s, piece, 0, 1, 0, true); door(s, piece, 1, 0, 1, true); door(s, piece, 2, 0, 1, true); break;
        case FORT_LEFT: door(s, piece, 1, 0, 1, true); break;
        case FORT_RIGHT: door(s, piece, 2, 0, 1, true); break;
        case FORT_BALCONY: for (int way = 1; way <= 2; way++) { bool castle = r.next_int(8) > 0; door(s, piece, way, 0, back ? 5 : 1, castle); } break;
        case FORT_STALKS: door(s, piece, 0, 5, 3, true); door(s, piece, 0, 5, 11, true); break;
        default: break;
        }
    }
    MCCUDA_HD_FN void rooms(Rooms& s, PieceKind kind, int width, int tall) {
        s = Rooms{};
        s.previous = s.imposed = s.portal = -1;
        s.fort = kind == FORT_CROSSING;
        int d = side_of(r.next_int(4)), x = cx * 16 + 2, z = cz * 16 + 2;
        room(kind, {{x, 64, z}, {x + width - 1, 64 + tall - 1, z + width - 1}}, d, 0).b = 0;
        doors(s, first);
        while (s.waiting) {
            int k = r.next_int(s.waiting), piece = w.taken[k];
            s.waiting--;
            for (int i = k; i < s.waiting; i++) w.taken[i] = w.taken[i + 1];
            doors(s, piece);
        }
    }
    MCCUDA_HD_FN bool stronghold() {
        if (!may_stand(cx * 16, 0, cz * 16)) return false;
        Rooms s;
        int junctions = b.junctions;
        for (int64_t t2 = 0;; t2++) {
            b.pieces = first; b.junctions = junctions;
            r = large_feature_random(t.seed + t2, cx, cz);
            rooms(s, HOLD_STAIRS, 5, 11);
            sink(dimension(dim).sea);
            if (s.portal >= 0) return true;
        }
    }
    MCCUDA_HD_FN bool fortress() {
        if (!may_stand(cx * 16, 64, cz * 16)) return false;
        Rooms s;
        rooms(s, FORT_CROSSING, 19, 10);
        Box box = whole();
        int span = 70 - 48 + 1 - (box.high.y - box.low.y + 1), y = span > 1 ? 48 + r.next_int(span) : 48;
        lift(y - box.low.y);
        return true;
    }

    // ------------------------------------------------------------------------------------------------ all of them

    MCCUDA_HD_FN bool make(int structure) {
        rule = structure_rule(structure);
        r = large_feature_random(t.seed, cx, cz);
        Pos p;
        switch (rule.kind) {
        case BUILD_JIGSAW: return jigsaw(structure);
        case BUILD_IGLOO: return igloo();
        case BUILD_SHIPWRECK: return shipwreck();
        case BUILD_OCEAN_RUIN: return ocean_ruin();
        case BUILD_NETHER_FOSSIL: return nether_fossil();
        case BUILD_RUINED_PORTAL: return ruined_portal();
        case BUILD_BURIED_TREASURE:
            if (!on_chunk_center(true, p) || !may_stand(p.x, p.y, p.z)) return false;
            add(PIECE_BURIED_TREASURE, {{cx * 16 + 9, 90, cz * 16 + 9}, {cx * 16 + 9, 90, cz * 16 + 9}});
            return true;
        case BUILD_SWAMP_HUT:
            if (!on_chunk_center(false, p) || !may_stand(p.x, p.y, p.z)) return false;
            scattered(PIECE_SWAMP_HUT, 7, 7, 9);
            return true;
        case BUILD_JUNGLE_TEMPLE: case BUILD_DESERT_PYRAMID: {
            bool jungle = rule.kind == BUILD_JUNGLE_TEMPLE;
            int width = jungle ? 12 : 21, depth = jungle ? 15 : 21;
            if (!on_chunk_center(false, p) || !may_stand(p.x, p.y, p.z) || lowest(cx * 16, width, cz * 16, depth) < dimension(dim).sea) return false;
            scattered(jungle ? PIECE_JUNGLE_TEMPLE : PIECE_DESERT_PYRAMID, width, jungle ? 10 : 15, depth);
            return true;
        }
        case BUILD_MINESHAFT: return mineshaft();
        case BUILD_STRONGHOLD: return stronghold();
        case BUILD_FORTRESS: return fortress();
        default: return false;
        }
    }
    MCCUDA_HD void scattered(PieceKind kind, int width, int tall, int depth) {
        int d = side_of(r.next_int(4)), x = cx * 16, z = cz * 16;
        bool along_z = axis_of(d) == AXIS_Z;
        add(kind, {{x, 64, z}, {x + (along_z ? width : depth) - 1, 64 + tall - 1, z + (along_z ? depth : width) - 1}}).facing = static_cast<int8_t>(d);
    }

    MCCUDA_HD_FN bool try_start(int structure) {
        int pieces = b.pieces, junctions = b.junctions;
        first = pieces;
        if (b.starts == Buildings::STARTS) { b.overflows++; return false; }
        if (!make(structure) || b.pieces == pieces) { b.pieces = pieces; b.junctions = junctions; return false; }
        BuiltStart& s = b.start[b.starts++];
        s = {structure, cx, cz, pieces, b.pieces - pieces, b.piece[pieces].box};
        for (int i = pieces + 1; i < b.pieces; i++) s.box.add(b.piece[i].box);
        if (rule.adapt != ADAPT_NONE) s.box = s.box.inflated(12);
        return true;
    }

    MCCUDA_HD_FN void chunk(int x, int z) {
        cx = x; cz = z;
        for (int i = 0; i < STRUCTURE_SETS; i++) {
            SetRule s = set_rule(i);
            if (!(s.dims >> dim & 1) || !set_starts_here(i, t.seed, plan, x, z)) continue;
            if (s.count == 1) { try_start(set_entry(s.first).structure); continue; }
            SetEntry left[24];
            int n = s.count, total = 0;
            for (int k = 0; k < n; k++) { left[k] = set_entry(s.first + k); total += left[k].weight; }
            R choose = large_feature_random(t.seed, x, z);
            while (n > 0) {
                int v = choose.next_int(total), k = 0;
                for (; k < n; k++) { v -= left[k].weight; if (v < 0) break; }
                if (try_start(left[k].structure)) break;
                total -= left[k].weight;
                n--;
                for (int j = k; j < n; j++) left[j] = left[j + 1];
            }
        }
    }
};

// ---------------------------------------------------------------------------------------------------- what the ground does about them

MCCUDA_HD_FN void find_beard(const Buildings& b, const WorldPlan& plan, int cx, int cz, Beard& out) {
    out.kernel = plan.kernel;
    out.rigids = out.junctions = 0;
    out.any = out.full = false;
    int x0 = cx * 16, z0 = cz * 16;
    Box all{};
    auto include = [&](const Box& v) { if (out.any) all.add(v); else all = v; out.any = true; };
    for (int i = 0; i < b.starts; i++) {
        const BuiltStart& s = b.start[i];
        StructureRule rule = structure_rule(s.structure);
        if (rule.adapt == ADAPT_NONE || iabs(s.cx - cx) > 8 || iabs(s.cz - cz) > 8 || !s.box.meets_columns(x0, z0, x0 + 15, z0 + 15)) continue;
        for (int k = s.first; k < s.first + s.count; k++) {
            const BuiltPiece& p = b.piece[k];
            if (!p.box.meets_columns(x0 - 12, z0 - 12, x0 + 27, z0 + 27)) continue;
            if (p.rigid) {
                if (out.rigids == Beard::RIGIDS) { out.full = true; return; }
                out.rigid[out.rigids++] = {p.box.low.x, p.box.low.y, p.box.low.z, p.box.high.x, p.box.high.y, p.box.high.z, p.ground, rule.adapt};
                include(p.box);
            }
            for (int j = p.first_junction; j >= 0; j = b.junction[j].next) {
                Pos q = b.junction[j].p;
                if (q.x <= x0 - 12 || q.z <= z0 - 12 || q.x >= x0 + 27 || q.z >= z0 + 27) continue;
                if (out.junctions == Beard::JUNCTIONS) { out.full = true; return; }
                out.junction[out.junctions++] = {q.x, q.y, q.z};
                include({q, q});
            }
        }
    }
    all = all.inflated(24);
    out.low[0] = all.low.x; out.low[1] = all.low.y; out.low[2] = all.low.z;
    out.high[0] = all.high.x; out.high[1] = all.high.y; out.high[2] = all.high.z;
}

} // namespace mccuda
