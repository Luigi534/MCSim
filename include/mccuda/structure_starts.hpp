#pragma once
// Which structure of a set really starts in one of its chunks: Structure.findGenerationPoint of 26.4.1, then the biome at that point.
// Processor side only for now.
#include "mccuda/strongholds.hpp"
#include "mccuda/structure_data.hpp"
#include "mccuda/mineshaft.hpp"
#include <map>
#include <memory>
#include <utility>

namespace mccuda {

struct BiomeMask { uint64_t low, high; bool has(int b) const { return (b < 64 ? low >> b : high >> (b - 64)) & 1; } };
struct StructureInfo { const char* name; int kind; BiomeMask biomes; int pool, anchor, y, span, project, variant, step, index; };

struct PortalSetup { int structure, place; float air, weight; };

constexpr int START_NONE = -1;

} // namespace mccuda

#include "mccuda/generated/structure_table.hpp"

namespace mccuda {

// The ground before structures and carvers, a chunk at a time, and the biomes at points
class StartGround {
public:
    StartGround(const TerrainState& t, int dim) : t_(t), dim_(dim), d_(dimension(dim)) {}

    uint8_t at(int x, int y, int z) {
        if (y < d_.low || y >= d_.low + d_.height) return AIR_;
        return chunk(x >> 4, z >> 4).ground[((y - d_.low) * 16 + (z & 15)) * 16 + (x & 15)] & 3;
    }
    // getFirstOccupiedHeight: WORLD_SURFACE_WG counts fluids, OCEAN_FLOOR_WG does not
    int height(int x, int z, bool floor) {
        for (int y = d_.low + d_.height - 1; y >= d_.low; y--) {
            uint8_t g = at(x, y, z);
            if (floor ? g == SOLID_ : g != AIR_) return y;
        }
        return d_.low - 1;
    }
    int biome(int qx, int qy, int qz) {
        if (dim_ == 2) return end_biome(t_, qx * 4, qy * 4, qz * 4);
        int low = d_.low >> 2, high = low + (d_.height >> 2) - 1;
        qy = qy < low ? low : qy > high ? high : qy;
        Climate c;
        c.column(t_, dim_, qx * 4, qz * 4);
        c.height(dim_, qy * 4);
        bool tie = false;
        int leaf = nearest_leaf(t_.tree[dim_], dim_ == 0 ? OVERWORLD_BIOME_NODES : NETHER_BIOME_NODES, c.v, tie);
        return t_.tree[dim_][leaf].biome;
    }
    Dimension size() const { return d_; }

private:
    TerrainWork& chunk(int cx, int cz) {
        auto& w = chunks_[{cx, cz}];
        if (!w) {
            if (chunks_.size() > 64) { chunks_.clear(); return chunk(cx, cz); }
            w = std::make_unique<TerrainWork>();
            terrain_grids(*w, dim_, cx, cz);
            for (int i = 0; i < NR_NUM_CELL_GRIDS; i++)
                for (int k = 0, n = grid_size(w->cells.grid[i]); k < n; k++) terrain_corner(t_, *w, i, k);
            for (int i = 0; i < NR_NUM_CELL_GRIDS; i++) if (grid_size(w->cells.grid[i])) w->cells.grid[i].values = w->corners[i];
            for (int i = 0; i < 36; i++) terrain_biomes(t_, *w, i);
            terrain_ground(t_, *w);
        }
        return *w;
    }
    const TerrainState& t_;
    int dim_;
    Dimension d_;
    std::map<std::pair<int, int>, std::unique_ptr<TerrainWork>> chunks_;
};

// JigsawPlacement.addPieces up to the start piece: where the structure's point is
inline bool jigsaw_point(const StructureData& s, const StructureInfo& info, int64_t seed, StartGround& ground, LegacyRandomSource& r, int cx, int cz, Pos& point) {
    int y = info.y + (info.span > 1 ? r.next_int(info.span) : 0);
    Pos at{cx * 16, y, cz * 16};
    int turn = r.next_int(4);
    const PoolInfo& pool = s.pools[info.pool];
    if (pool.count <= 0) return false;
    const PoolElement& element = s.elements[s.weighted[pool.first + r.next_int(pool.count)]];
    if (element.kind != ELEMENT_PIECES) return false;
    Pos anchor = at;
    if (info.anchor >= 0) {
        const PieceInfo& t = s.pieces[s.parts[element.first].piece];
        int order[512], n = t.joints < 512 ? t.joints : 512;
        for (int i = 0; i < n; i++) order[i] = i;
        for (int i = n; i > 1; i--) std::swap(order[i - 1], order[r.next_int(i)]);
        int best = -1;
        for (int i = 0; i < n; i++) {
            const PieceJoint& j = s.joints[t.first_joint + order[i]];
            if (j.name == info.anchor && (best < 0 || j.selection_priority > s.joints[t.first_joint + best].selection_priority)) best = order[i];
        }
        if (best < 0) return false;
        const PieceJoint& j = s.joints[t.first_joint + best];
        Pos p = piece_place(Pos{j.x, j.y, j.z}, 0, turn, Pos{0, 0, 0});
        anchor = Pos{at.x + p.x, at.y + p.y, at.z + p.z};
    }
    Pos offset{anchor.x - at.x, anchor.y - at.y, anchor.z - at.z};
    Pos corner{at.x - offset.x, at.y - offset.y, at.z - offset.z};
    Box box = piece_box(s.pieces[s.parts[element.first].piece], corner, 0, turn, Pos{0, 0, 0});
    for (int k = 1; k < element.parts; k++) {
        box.add(piece_box(s.pieces[s.parts[element.first + k].piece], corner, 0, turn, Pos{0, 0, 0}));
    }
    int mx = (box.high.x + box.low.x) / 2, mz = (box.high.z + box.low.z) / 2;
    int bottom = info.project ? y + ground.height(mx, mz, false) + 1 : corner.y;
    point = Pos{mx, bottom + offset.y, mz};
    return true;
}

// RuinedPortalStructure: the setup, the piece and how it lies, then the first height down from the drawn one where three corners stand
inline Pos ruined_portal_point(const StructureData& s, int which, StartGround& ground, LegacyRandomSource& r, int cx, int cz) {
    const PortalSetup* setup = nullptr;
    int count = 0;
    float total = 0.0f;
    for (const PortalSetup& u : PORTAL_SETUP) if (u.structure == which) { count++; total += u.weight; setup = setup ? setup : &u; }
    if (count > 1) {
        float pick = next_float(r);
        for (const PortalSetup& u : PORTAL_SETUP)
            if (u.structure == which && (pick -= u.weight / total) < 0.0f) { setup = &u; break; }
    }
    bool air = setup->air >= 1.0f || (setup->air > 0.0f && next_float(r) < setup->air);
    int piece = next_float(r) < 0.05f ? PORTAL_PIECES[10 + r.next_int(3)] : PORTAL_PIECES[r.next_int(10)];
    int turn = r.next_int(4), mirror = next_float(r) < 0.5f ? MIRROR_NONE : MIRROR_FRONT_BACK;
    const PieceInfo& t = s.pieces[piece];
    Pos base{cx * 16, 0, cz * 16};
    Box box = piece_box(t, base, mirror, turn, Pos{t.size[0] / 2, 0, t.size[2] / 2});
    Pos middle = box.center();
    bool floor = setup->place == PORTAL_ON_OCEAN_FLOOR;
    int surface = ground.height(middle.x, middle.z, floor), span = box.high.y - box.low.y + 1, lowest = ground.size().low + 15, y;
    auto between = [&](int a, int b) { return a + r.next_int(b - a + 1); };
    auto within = [&](int a, int b) { return a < b ? between(a, b) : b; };
    switch (setup->place) {
    case PORTAL_IN_NETHER: y = air ? between(32, 100) : next_float(r) < 0.5f ? between(27, 29) : between(29, 100); break;
    case PORTAL_IN_MOUNTAIN: y = within(70, surface - span); break;
    case PORTAL_UNDERGROUND: y = within(lowest, surface - span); break;
    case PORTAL_PARTLY_BURIED: y = surface - span + between(2, 8); break;
    default: y = surface;
    }
    const int corner[4][2] = {{box.low.x, box.low.z}, {box.high.x, box.low.z}, {box.low.x, box.high.z}, {box.high.x, box.high.z}};
    for (; y > lowest; y--) {
        int stand = 0;
        for (const auto& c : corner) {
            uint8_t g = ground.at(c[0], y, c[1]);
            if ((floor ? g == SOLID_ : g != AIR_) && ++stand == 3) return Pos{base.x, y, base.z};
        }
    }
    return Pos{base.x, y, base.z};
}

// Does this one structure start in the chunk? 1 yes, 0 no
inline int structure_starts(const StructureData& s, int which, int64_t seed, StartGround& ground, int cx, int cz) {
    const StructureInfo& info = STRUCTURE_INFO[which];
    LegacyRandomSource r = large_feature_random(seed, cx, cz);
    Dimension d = ground.size();
    int x0 = cx * 16, z0 = cz * 16;
    Pos p{x0 + 8, 0, z0 + 8};
    auto on_top = [&](bool floor) { p.y = ground.height(p.x, p.z, floor); };
    auto lowest = [&](int x, int z, int w, int h) {
        int a = ground.height(x, z, false), b = ground.height(x, z + h, false), c = ground.height(x + w, z, false), e = ground.height(x + w, z + h, false);
        if (b < a) a = b;
        if (c < a) a = c;
        return e < a ? e : a;
    };
    switch (info.kind) {
    case START_JIGSAW: if (!jigsaw_point(s, info, seed, ground, r, cx, cz, p)) return 0; break;
    case START_DESERT_PYRAMID: case START_JUNGLE_TEMPLE:
        if (lowest(x0, z0, info.kind == START_DESERT_PYRAMID ? 21 : 12, info.kind == START_DESERT_PYRAMID ? 21 : 15) < d.sea) return 0;
        on_top(false); break;
    case START_SWAMP_HUT: case START_IGLOO: on_top(false); break;
    case START_OCEAN_RUIN: case START_BURIED_TREASURE: on_top(true); break;
    case START_SHIPWRECK: on_top(!info.variant); break;
    case START_OCEAN_MONUMENT: {
        int x = x0 + 9, z = z0 + 9;
        for (int qz = (z - 29) >> 2; qz <= (z + 29) >> 2; qz++)
            for (int qx = (x - 29) >> 2; qx <= (x + 29) >> 2; qx++)
                for (int qy = (d.sea - 29) >> 2; qy <= (d.sea + 29) >> 2; qy++)
                    if (!MONUMENT_SURROUNDING.has(ground.biome(qx, qy, qz))) return 0;
        on_top(true); break;
    }
    case START_WOODLAND_MANSION: case START_END_CITY: {
        int turn = r.next_int(4), w = turn == 1 || turn == 2 ? -5 : 5, h = turn == 2 || turn == 3 ? -5 : 5;
        p = Pos{x0 + 7, 0, z0 + 7};
        p.y = lowest(p.x, p.z, w, h);
        if (p.y < 60) return 0;
        break;
    }
    case START_FORTRESS: p = Pos{x0, 64, z0}; break;
    case START_STRONGHOLD: p = Pos{x0, 0, z0}; break;
    case START_NETHER_FOSSIL: {
        int x = x0 + r.next_int(16), z = z0 + r.next_int(16), top = d.low + d.height - 1 - 2, y = 32 + r.next_int(top - 32 + 1);
        while (y > d.sea) {
            y--;
            if (ground.at(x, y + 1, z) == AIR_ && ground.at(x, y, z) == SOLID_) break;
        }
        if (y <= d.sea) return 0;
        p = Pos{x, y, z};
        break;
    }
    case START_RUINED_PORTAL: p = ruined_portal_point(s, which, ground, r, cx, cz); break;
    case START_MINESHAFT: {
        r.next_double();
        Mineshaft shaft{{}, r};
        shaft.start(x0 + 2, z0 + 2);
        Box all = shaft.bounds();
        int dy;
        if (info.variant) {                     // the badlands kind: somewhere between the sea and the ground above its middle
            Pos m = all.center();
            int surface = ground.height(m.x, m.z, false) + 1;
            int target = surface <= d.sea ? d.sea : d.sea + r.next_int(surface - d.sea + 1);
            dy = target - m.y;
        } else {
            int top = d.sea - 10, y = all.high.y - all.low.y + 1 + d.low + 1;
            if (y < top) y += r.next_int(top - y);
            dy = y - all.high.y;
        }
        p = Pos{x0 + 8, 50 + dy, z0};
        break;
    }
    default: return 0;
    }
    return info.biomes.has(ground.biome(p.x >> 2, p.y >> 2, p.z >> 2)) ? 1 : 0;
}

// The structure the set starts in one of its chunks: its number, or START_NONE
inline int set_start(const StructureData& s, int set, int64_t seed, StartGround& ground, int cx, int cz) {
    const StructureSetInfo& info = STRUCTURE_SET_INFO[set];
    if (info.count == 1) return structure_starts(s, info.member[0], seed, ground, cx, cz) ? info.member[0] : START_NONE;
    int member[32], weight[32], count = info.count, total = 0;
    for (int i = 0; i < count; i++) { member[i] = info.member[i]; weight[i] = info.weight[i]; total += weight[i]; }
    LegacyRandomSource r = large_feature_random(seed, cx, cz);
    while (count) {
        int choice = r.next_int(total), k = 0;
        while (k < count - 1 && (choice -= weight[k]) >= 0) k++;
        if (structure_starts(s, member[k], seed, ground, cx, cz)) return member[k];
        total -= weight[k];
        for (int i = k; i + 1 < count; i++) { member[i] = member[i + 1]; weight[i] = weight[i + 1]; }
        count--;
    }
    return START_NONE;
}

} // namespace mccuda
