#pragma once
// The blocks of structures, put down chunk by chunk among the decorations as ChunkGenerator.applyBiomeDecoration of 26.4.1 does.
// Built so far: shipwrecks, buried treasures, igloos and witch huts (blocks only: no loot, no mobs). Processor side only for now.
#include "mccuda/structure_starts.hpp"
#include "mccuda/structure_placement.hpp"
#include <vector>

namespace mccuda {

struct BuiltStructure {             // one piece
    int structure, piece, turn;     // piece: a template, or -1
    Pos at;                         // the height of a ship and of a hut is set by the first chunk that builds it
    Box box;                        // which chunks it reaches
    bool raised;
    Pos pivot{0, 0, 0}, offset{0, 0, 0};    // an igloo's piece: its pivot, and where it sits under the top one
};

constexpr int BUILT_SETS[] = {SET_BURIED_TREASURE, SET_IGLOO, SET_SHIPWRECK, SET_SWAMP_HUT};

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
                LegacyRandomSource r = large_feature_random(seed, cx, cz);
                switch (STRUCTURE_INFO[which].kind) {
                case START_BURIED_TREASURE: {
                    Pos at{cx * 16 + 9, 90, cz * 16 + 9};
                    out.push_back({which, -1, 0, at, {at, at}, false});
                    break;
                }
                case START_SHIPWRECK: {
                    int turn = r.next_int(4);
                    int piece = STRUCTURE_INFO[which].variant ? SHIPS_BEACHED[r.next_int(11)] : SHIPS_OCEAN[r.next_int(20)];
                    Pos at{cx * 16, 90, cz * 16};
                    out.push_back({which, piece, turn, at, piece_box(s.pieces[piece], at, MIRROR_NONE, turn, {4, 0, 15}), false, {4, 0, 15}});
                    break;
                }
                case START_IGLOO: {
                    int turn = r.next_int(4);
                    auto piece = [&](int kind, int down) {      // 0 the dome, 1 the ladder, 2 the cellar
                        const Pos pivots[3] = {{3, 5, 5}, {1, 3, 1}, {3, 6, 7}}, offsets[3] = {{0, 0, 0}, {2, -3, 4}, {0, -3, -2}};
                        Pos o = offsets[kind], at{cx * 16 + o.x, 90 + o.y - down, cz * 16 + o.z};
                        out.push_back({which, IGLOO_PIECES[kind], turn, at, piece_box(s.pieces[IGLOO_PIECES[kind]], at, MIRROR_NONE, turn, pivots[kind]), false, pivots[kind], o});
                    };
                    if (r.next_double() < 0.5) {
                        int depth = r.next_int(8) + 4;
                        piece(2, depth * 3);
                        for (int i = 0; i < depth - 1; i++) piece(1, i * 3);
                    }
                    piece(0, 0);
                    break;
                }
                default: {                                      // a witch's hut, 7 wide and 9 deep as it faces
                    constexpr int facing[] = {NORTH, EAST, SOUTH, WEST};
                    int way = facing[r.next_int(4)];
                    bool along_z = way == NORTH || way == SOUTH;
                    Pos at{cx * 16, 64, cz * 16};
                    out.push_back({which, -1, way, at, {at, {at.x + (along_z ? 6 : 8), 70, at.z + (along_z ? 8 : 6)}}, false});
                }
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

// IglooPiece.postProcess: down to the ground at the entrance, and a lid of snow over a shaft that leads nowhere
inline void build_igloo(FeatureLevel& l, const BuiltStructure& b, const Box& chunk, FeatureRandom& r) {
    Pos e = piece_place({3 - b.offset.x, 0, -b.offset.z}, MIRROR_NONE, b.turn, b.pivot);
    Pos at{b.at.x, b.at.y + l.top(WORLD_SURFACE_WG, b.at.x + e.x, b.at.z + e.z) - 91, b.at.z};
    PieceSettings c;
    c.turn = b.turn; c.pivot = b.pivot; c.box = &chunk; c.floods = false;
    c.add(STEP_NO_MARKS);
    place_piece(l, b.piece, at, at, c, r);
    const PieceInfo& t = l.made->pieces[b.piece];
    for (int i = 0; i < t.marks; i++) {                 // where a chest is to be filled: air
        const PieceMark& m = l.made->marks[t.first_mark + i];
        Pos q = piece_place({m.x, m.y, m.z}, MIRROR_NONE, b.turn, b.pivot);
        if (m.kind == MARK_CHEST) l.set({at.x + q.x, at.y + q.y, at.z + q.z}, block_state(BlockId::AIR));
    }
    if (b.piece != IGLOO_PIECES[0]) return;
    Pos q = piece_place({3, 0, 5}, MIRROR_NONE, b.turn, b.pivot), lid{at.x + q.x, at.y + q.y, at.z + q.z};
    Pos under = go(lid, DOWN);
    if (!l.air(under) && l.block(under) != BlockId::LADDER) l.set(lid, block_state(BlockId::SNOW_BLOCK));
}

// SwampHutPiece.postProcess: at the average height of the ground of the first chunk that reaches it
inline void build_hut(FeatureLevel& l, BuiltStructure& b, const Box& chunk) {
    int way = b.turn, mirror = way == SOUTH || way == WEST ? MIRROR_LEFT_RIGHT : MIRROR_NONE, turn = way == WEST || way == EAST ? 1 : 0;
    if (!b.raised) {
        int sum = 0, count = 0;
        for (int z = b.box.low.z; z <= b.box.high.z; z++) for (int x = b.box.low.x; x <= b.box.high.x; x++)
            if (x >= chunk.low.x && x <= chunk.high.x && z >= chunk.low.z && z <= chunk.high.z) { sum += l.top(MOTION_BLOCKING_NO_LEAVES, x, z); count++; }
        if (!count) return;
        b.box = b.box.moved(0, sum / count - b.box.low.y, 0);
        b.raised = true;
    }
    auto world = [&](int x, int y, int z) {
        const Box& h = b.box;
        int wx = way == WEST ? h.high.x - z : way == EAST ? h.low.x + z : h.low.x + x;
        int wz = way == NORTH ? h.high.z - z : way == SOUTH ? h.low.z + z : h.low.z + x;
        return Pos{wx, h.low.y + y, wz};
    };
    auto put = [&](int state, int x, int y, int z) {
        Pos p = world(x, y, z);
        if (chunk.holds(p)) l.set(p, state_turned(state, mirror, turn));
    };
    auto fill = [&](int state, int x0, int y0, int z0, int x1, int y1, int z1) {
        for (int y = y0; y <= y1; y++) for (int x = x0; x <= x1; x++) for (int z = z0; z <= z1; z++) put(state, x, y, z);
    };
    auto of = [](int block) { return static_cast<int>(block_state(static_cast<uint16_t>(block))); };
    int planks = of(BlockId::SPRUCE_PLANKS), log = of(BlockId::OAK_LOG), fence = of(BlockId::OAK_FENCE), air = of(BlockId::AIR);
    fill(planks, 1, 1, 1, 5, 1, 7); fill(planks, 1, 4, 2, 5, 4, 7); fill(planks, 2, 1, 0, 4, 1, 0); fill(planks, 2, 2, 2, 3, 3, 2);
    fill(planks, 1, 2, 3, 1, 3, 6); fill(planks, 5, 2, 3, 5, 3, 6); fill(planks, 2, 2, 7, 4, 3, 7);
    fill(log, 1, 0, 2, 1, 3, 2); fill(log, 5, 0, 2, 5, 3, 2); fill(log, 1, 0, 7, 1, 3, 7); fill(log, 5, 0, 7, 5, 3, 7);
    put(fence, 2, 3, 2); put(fence, 3, 3, 7); put(air, 1, 3, 4); put(air, 5, 3, 4); put(air, 5, 3, 5);
    put(of(BlockId::POTTED_RED_MUSHROOM), 1, 3, 5); put(of(BlockId::CRAFTING_TABLE), 3, 2, 6); put(of(BlockId::CAULDRON), 4, 2, 6);
    put(fence, 1, 2, 1); put(fence, 5, 2, 1);
    auto stairs = [&](int d) { return static_cast<int>(state_with(of(BlockId::SPRUCE_STAIRS), P_FACING, d)); };
    int n = stairs(NORTH), e = stairs(EAST), w = stairs(WEST), s = stairs(SOUTH);
    fill(n, 0, 4, 1, 6, 4, 1); fill(e, 0, 4, 2, 0, 4, 7); fill(w, 6, 4, 2, 6, 4, 7); fill(s, 0, 4, 8, 6, 4, 8);
    put(state_with(n, P_SHAPE, PropValue::SHAPE_OUTER_RIGHT), 0, 4, 1); put(state_with(n, P_SHAPE, PropValue::SHAPE_OUTER_LEFT), 6, 4, 1);
    put(state_with(s, P_SHAPE, PropValue::SHAPE_OUTER_LEFT), 0, 4, 8); put(state_with(s, P_SHAPE, PropValue::SHAPE_OUTER_RIGHT), 6, 4, 8);
    for (int z = 2; z <= 7; z += 5) for (int x = 1; x <= 5; x += 4) {          // the stilts, down to the ground
        Pos p = world(x, -1, z);
        if (!chunk.holds(p)) continue;
        for (; p.y > l.low + 1; p.y--) {
            int here = l.at(p), block = state_block(here);
            if (!state_is(here, IS_AIR) && block != BlockId::WATER && block != BlockId::LAVA && block != BlockId::GLOW_LICHEN
                && block != BlockId::SEAGRASS && block != BlockId::TALL_SEAGRASS) break;
            l.set(p, state_turned(log, mirror, turn));
        }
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
            switch (STRUCTURE_INFO[which].kind) {
            case START_BURIED_TREASURE: build_treasure(l, b); break;
            case START_SHIPWRECK: build_ship(l, b, chunk, r); break;
            case START_IGLOO: build_igloo(l, b, chunk, r); break;
            default: build_hut(l, b, chunk);
            }
        }
    }
}

} // namespace mccuda
