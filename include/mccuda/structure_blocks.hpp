#pragma once
// The blocks of structures, put down chunk by chunk among the decorations as ChunkGenerator.applyBiomeDecoration of 26.4.1 does.
// Built so far: shipwrecks and buried treasures. Processor side only for now.
#include "mccuda/structure_starts.hpp"
#include "mccuda/structure_placement.hpp"
#include <vector>

namespace mccuda {

struct BuiltStructure {
    int structure, piece, turn;     // piece: the template of a shipwreck, -1 for a treasure
    Pos at;                         // a ship's height is set by the first chunk that builds it
    Box box;                        // which chunks it reaches
    bool raised;
};

constexpr int BUILT_SETS[] = {SET_BURIED_TREASURE, SET_SHIPWRECK};

inline int structure_set_number(int set) {          // StructureSetKind to the table's order, which has the strongholds among them
    const char* name = structure_grid(set).name;
    for (int i = 0; i < STRUCTURE_SET_COUNT; i++) {
        const char *a = name, *b = STRUCTURE_SET_INFO[i].name;
        while (*a && *a == *b) a++, b++;
        if (*a == *b) return i;
    }
    return -1;
}

// Every structure built here that starts in a chunk of the box, or eight chunks around it
inline std::vector<BuiltStructure> built_structures(const StructureData& s, const TerrainState& t, int dim, int x0, int z0, int nx, int nz) {
    std::vector<BuiltStructure> out;
    if (dim != 0) return out;
    StartGround ground(t, dim);
    int64_t seed = static_cast<int64_t>(t.seed);
    for (int cz = z0 - 8; cz < z0 + nz + 8; cz++)
        for (int cx = x0 - 8; cx < x0 + nx + 8; cx++)
            for (int set : BUILT_SETS) {
                if (!structure_chunk(set, seed, cx, cz)) continue;
                int which = set_start(s, structure_set_number(set), seed, ground, cx, cz);
                if (which == START_NONE) continue;
                if (STRUCTURE_INFO[which].kind == START_BURIED_TREASURE) {
                    Pos at{cx * 16 + 9, 90, cz * 16 + 9};
                    out.push_back({which, -1, 0, at, {at, at}, false});
                } else {
                    LegacyRandomSource r = large_feature_random(seed, cx, cz);
                    int turn = r.next_int(4);
                    int piece = STRUCTURE_INFO[which].variant ? SHIPS_BEACHED[r.next_int(11)] : SHIPS_OCEAN[r.next_int(20)];
                    Pos at{cx * 16, 90, cz * 16};
                    out.push_back({which, piece, turn, at, piece_box(s.pieces[piece], at, MIRROR_NONE, turn, {4, 0, 15}), false});
                }
            }
    return out;
}

// ShipwreckPiece.postProcess
inline void build_ship(FeatureLevel& l, BuiltStructure& b, const Box& chunk, FeatureRandom& r) {
    const PieceInfo& t = l.made->pieces[b.piece];
    if (!b.raised) {                                // the pieces too big to read the ground here are not among the ships of 26.4.1
        bool beached = STRUCTURE_INFO[b.structure].variant;
        HeightKind kind = beached ? WORLD_SURFACE_WG : OCEAN_FLOOR_WG;
        int lowest = l.low + l.height, sum = 0;
        for (int z = 0; z < t.size[2]; z++) for (int x = 0; x < t.size[0]; x++) {
            int h = l.top(kind, b.at.x + x, b.at.z + z);
            sum += h; lowest = imin(lowest, h);
        }
        int area = t.size[0] * t.size[2];
        b.at.y = beached ? lowest - t.size[1] / 2 - r.next_int(3) : sum / area;
        b.raised = true;
    }
    PieceSettings c;
    c.turn = b.turn; c.pivot = {4, 0, 15}; c.box = &chunk;
    c.add(STEP_NO_AIR);
    place_piece(l, b.piece, b.at, b.at, c, r);
}

// StructurePiece.createChest and reorient
inline void treasure_chest(FeatureLevel& l, Pos p) {
    if (l.block(p) == BlockId::CHEST) return;
    constexpr int around[] = {NORTH, EAST, SOUTH, WEST};
    int only = -1, facing = -1;
    bool two = false;
    for (int d : around) {
        int n = l.at(go(p, d));
        if (state_block(n) == BlockId::CHEST) { facing = state_get(block_state(BlockId::CHEST), P_FACING); two = true; break; }
        if (!state_is(n, IS_SOLID_RENDER)) continue;
        if (only < 0) only = d; else { two = true; only = -1; break; }
    }
    if (facing < 0 && only >= 0 && !two) facing = opposite(only);
    if (facing < 0) {
        auto solid = [&](int d) { return state_is(l.at(go(p, d)), IS_SOLID_RENDER); };
        facing = state_get(block_state(BlockId::CHEST), P_FACING);
        if (solid(facing)) facing = opposite(facing);
        if (solid(facing)) facing = clockwise(facing);
        if (solid(facing)) facing = opposite(facing);
    }
    l.set(p, state_with(block_state(BlockId::CHEST), P_FACING, facing));
}

// BuriedTreasurePiece.postProcess: down from the sea floor to the first rock, then close the space around the chest
inline void build_treasure(FeatureLevel& l, const BuiltStructure& b) {
    Pos p{b.at.x, l.top(OCEAN_FLOOR_WG, b.at.x, b.at.z), b.at.z};
    auto liquid = [](int s) { return state_block(s) == BlockId::WATER || state_block(s) == BlockId::LAVA; };
    for (; p.y > l.low; p.y--) {
        int here = l.at(p), below = l.at(go(p, DOWN)), rock = state_block(below);
        if (rock != BlockId::SANDSTONE && rock != BlockId::STONE && rock != BlockId::ANDESITE && rock != BlockId::GRANITE && rock != BlockId::DIORITE) continue;
        int soft = !state_is(here, IS_AIR) && !liquid(here) ? here : static_cast<int>(block_state(BlockId::SAND));
        for (int d = 0; d < 6; d++) {
            Pos q = go(p, d);
            int s = l.at(q);
            if (!state_is(s, IS_AIR) && !liquid(s)) continue;
            int under = l.at(go(q, DOWN));
            l.set(q, (state_is(under, IS_AIR) || liquid(under)) && d != UP ? below : soft);
        }
        treasure_chest(l, p);
        return;
    }
}

// FeatureLevel.build: the structures of one step in the chunk whose turn it is. built: the list of built_structures
inline void build_step(FeatureLevel& l, int step, uint64_t seed) {
    auto& all = *static_cast<std::vector<BuiltStructure>*>(l.built);
    int x0 = l.cx * 16, z0 = l.cz * 16;
    Box chunk{{x0, l.low + 1, z0}, {x0 + 15, l.top_y(), z0 + 15}};
    for (int which = 0; which < STRUCTURES; which++) {
        if (STRUCTURE_INFO[which].step != step) continue;
        FeatureRandom r;
        r.set_seed(seed + STRUCTURE_INFO[which].index + 10000 * step);
        for (BuiltStructure& b : all) {
            if (b.structure != which || !b.box.meets_columns(x0, z0, x0 + 15, z0 + 15)) continue;
            if (b.piece < 0) build_treasure(l, b);
            else build_ship(l, b, chunk, r);
        }
    }
}

} // namespace mccuda
