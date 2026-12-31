#pragma once
// What each piece of a building puts in a chunk: StructurePiece and the postProcess of every coded building of Minecraft 26.4.1
#include "mccuda/structures.hpp"
#include "mccuda/templates.hpp"

namespace mccuda {

#define S(x) static_cast<int>(block_state(BlockId::x))

struct Carpenter {
    FeatureLevel& l;
    BuiltPiece& p;
    FeatureRandom& r;
    Box bb;                             // of the chunk being made: nothing is put or seen out of it
    int variant = 0;                    // of the structure: a mineshaft in the badlands
    bool moss = false;                  // boxes of a jungle temple, of mossy cobblestone here and there
    Box entrances[24];
    int doors = 0;

    // ------------------------------------------------------------------------------------------------ a place of the piece in the world
    MCCUDA_HD Pos world(int x, int y, int z) const {
        if (p.facing < 0) return {x, y, z};
        int wx = p.facing == WEST ? p.box.high.x - z : p.facing == EAST ? p.box.low.x + z : p.box.low.x + x;
        int wz = p.facing == NORTH ? p.box.high.z - z : p.facing == SOUTH ? p.box.low.z + z : p.box.low.z + x;
        return {wx, p.box.low.y + y, wz};
    }
    MCCUDA_HD static int with(int s, BlockProp prop, int v) { return state_with(s, prop, v); }
    MCCUDA_HD int get(int x, int y, int z) const { Pos q = world(x, y, z); return bb.holds(q) ? l.at(q) : AIR_STATE; }
    MCCUDA_HD bool replaceable(int x, int y, int z) const {             // a mineshaft keeps its own wood
        if (p.kind < MINE_ROOM || p.kind > MINE_STAIRS) return true;
        int b = state_block(get(x, y, z));
        return b != state_block(planks()) && b != state_block(wood()) && b != state_block(fence()) && b != BlockId::IRON_CHAIN;
    }
    MCCUDA_HD_FN void put(int s, int x, int y, int z) {
        Pos q = world(x, y, z);
        if (!bb.holds(q) || !replaceable(x, y, z)) return;
        if (p.facing == SOUTH) s = state_turned(s, MIRROR_LEFT_RIGHT, 0);
        else if (p.facing == WEST) s = state_turned(s, MIRROR_LEFT_RIGHT, 1);
        else if (p.facing == EAST) s = state_turned(s, MIRROR_NONE, 1);
        l.set(q, s);
    }
    MCCUDA_HD static bool inner(int x, int y, int z, int x0, int y0, int z0, int x1, int y1, int z1) { return x != x0 && x != x1 && y != y0 && y != y1 && z != z0 && z != z1; }
    MCCUDA_HD_FN void box(int x0, int y0, int z0, int x1, int y1, int z1, int edge, int fill, bool skip) {
        for (int y = y0; y <= y1; y++) for (int x = x0; x <= x1; x++) for (int z = z0; z <= z1; z++)
            if (!skip || !state_is(get(x, y, z), IS_AIR)) put(inner(x, y, z, x0, y0, z0, x1, y1, z1) ? fill : edge, x, y, z);
    }
    MCCUDA_HD void box(int x0, int y0, int z0, int x1, int y1, int z1, int edge) { box(x0, y0, z0, x1, y1, z1, edge, edge, false); }
    MCCUDA_HD void box(int x0, int y0, int z0, int x1, int y1, int z1, int edge, int fill) { box(x0, y0, z0, x1, y1, z1, edge, fill, false); }
    MCCUDA_HD void box(int x0, int y0, int z0, int x1, int y1, int z1, int edge, bool skip) { box(x0, y0, z0, x1, y1, z1, edge, edge, skip); }
    MCCUDA_HD void air(int x0, int y0, int z0, int x1, int y1, int z1) { box(x0, y0, z0, x1, y1, z1, AIR_STATE); }
    // Walls of stones taken at random: of a stronghold, or of a jungle temple
    MCCUDA_HD_FN void stones(int x0, int y0, int z0, int x1, int y1, int z1, bool skip = false) {
        for (int y = y0; y <= y1; y++) for (int x = x0; x <= x1; x++) for (int z = z0; z <= z1; z++) {
            if (skip && state_is(get(x, y, z), IS_AIR)) continue;
            int s;
            if (moss) s = r.next_float() < 0.4f ? S(COBBLESTONE) : S(MOSSY_COBBLESTONE);
            else if (inner(x, y, z, x0, y0, z0, x1, y1, z1)) s = S(CAVE_AIR);
            else {
                float v = r.next_float();
                s = v < 0.2f ? S(CRACKED_STONE_BRICKS) : v < 0.5f ? S(MOSSY_STONE_BRICKS) : v < 0.55f ? S(INFESTED_STONE_BRICKS) : S(STONE_BRICKS);
            }
            put(s, x, y, z);
        }
    }
    MCCUDA_HD bool interior(int x, int y, int z) const { Pos q = world(x, y + 1, z); return bb.holds(q) && q.y < l.top(OCEAN_FLOOR_WG, q.x, q.z); }
    MCCUDA_HD_FN void maybe_box(float chance, int x0, int y0, int z0, int x1, int y1, int z1, int edge, int fill, bool skip, bool inside = false) {
        for (int y = y0; y <= y1; y++) for (int x = x0; x <= x1; x++) for (int z = z0; z <= z1; z++)
            if (!(r.next_float() > chance) && (!skip || !state_is(get(x, y, z), IS_AIR)) && (!inside || interior(x, y, z)))
                put(inner(x, y, z, x0, y0, z0, x1, y1, z1) ? fill : edge, x, y, z);
    }
    MCCUDA_HD void maybe(float chance, int x, int y, int z, int s) { if (r.next_float() < chance) put(s, x, y, z); }
    MCCUDA_HD_FN bool gives_way(Pos q) const {                  // isReplaceableByStructures
        int s = l.at(q), b = state_block(s);
        return state_is(s, IS_AIR) || state_is(s, IS_LIQUID_BLOCK) || b == BlockId::GLOW_LICHEN || b == BlockId::SEAGRASS || b == BlockId::TALL_SEAGRASS;
    }
    MCCUDA_HD_FN void down(int s, int x, int y, int z) {
        Pos q = world(x, y, z);
        if (!bb.holds(q)) return;
        while (gives_way(q) && q.y > l.low + 1) { l.set(q, s); q.y--; }
    }
    MCCUDA_HD_FN bool chest(int x, int y, int z) {
        Pos q = world(x, y, z);
        if (!bb.holds(q) || l.block(q) == BlockId::CHEST) return false;
        constexpr int sides[] = {NORTH, EAST, SOUTH, WEST};
        int wall = -1, walls = 0;
        bool beside = false;
        for (int d : sides) {
            int s = l.at(go(q, d));
            if (state_block(s) == BlockId::CHEST) { beside = true; break; }
            if (state_is(s, IS_SOLID_RENDER)) { wall = d; walls++; }
            if (walls > 1) break;
        }
        int s = S(CHEST);
        if (!beside) {
            int f = state_get(s, P_FACING);
            if (walls == 1) f = opposite(wall);
            else {
                if (state_is(l.at(go(q, f)), IS_SOLID_RENDER)) f = opposite(f);
                if (state_is(l.at(go(q, f)), IS_SOLID_RENDER)) f = clockwise(f);
                if (state_is(l.at(go(q, f)), IS_SOLID_RENDER)) f = opposite(f);
            }
            s = state_with(s, P_FACING, f);
        }
        l.set(q, s);
        r.next_long();
        return true;
    }
    MCCUDA_HD_FN bool dispenser(int x, int y, int z, int facing) {
        Pos q = world(x, y, z);
        if (!bb.holds(q) || l.block(q) == BlockId::DISPENSER) return false;
        put(with(S(DISPENSER), P_FACING, facing), x, y, z);
        r.next_long();
        return true;
    }
    MCCUDA_HD void spawner(int x, int y, int z) { Pos q = world(x, y, z); if (bb.holds(q)) l.set(q, S(SPAWNER)); }
    // The temples find their height the first time a chunk makes them
    MCCUDA_HD_FN bool ground_mean(int offset) {
        if (p.settled) return true;
        int sum = 0, n = 0;
        for (int z = p.box.low.z; z <= p.box.high.z; z++) for (int x = p.box.low.x; x <= p.box.high.x; x++)
            if (bb.holds({x, bb.low.y, z})) { sum += l.top(MOTION_BLOCKING_NO_LEAVES, x, z); n++; }
        if (!n) return false;
        p.box = p.box.moved(0, sum / n - p.box.low.y + offset, 0);
        p.settled = true;
        return true;
    }
    MCCUDA_HD_FN bool ground_low(int offset) {
        if (p.settled) return true;
        int low = INT_MAX;
        for (int z = p.box.low.z; z <= p.box.high.z; z++) for (int x = p.box.low.x; x <= p.box.high.x; x++) low = imin(low, l.top(MOTION_BLOCKING_NO_LEAVES, x, z));
        p.box = p.box.moved(0, low - p.box.low.y + offset, 0);
        p.settled = true;
        return true;
    }
    MCCUDA_HD int planks() const { return variant ? S(DARK_OAK_PLANKS) : S(OAK_PLANKS); }
    MCCUDA_HD int wood() const { return variant ? S(DARK_OAK_LOG) : S(OAK_LOG); }
    MCCUDA_HD int fence() const { return variant ? S(DARK_OAK_FENCE) : S(OAK_FENCE); }

    MCCUDA_HD_FN void small_door(int type, int x, int y, int z) {
        int hole = S(CAVE_AIR), brick = S(STONE_BRICKS);
        if (type == 2 || type == 4) {                    // a frame and a door of wood or iron
            put(brick, x, y, z); put(brick, x, y + 1, z); put(brick, x, y + 2, z); put(brick, x + 1, y + 2, z);
            put(brick, x + 2, y + 2, z); put(brick, x + 2, y + 1, z); put(brick, x + 2, y, z);
            int door = type == 2 ? S(OAK_DOOR) : S(IRON_DOOR);
            put(door, x + 1, y, z); put(with(door, P_HALF, PropValue::HALF_UPPER), x + 1, y + 1, z);
            if (type == 4) { put(with(S(STONE_BUTTON), P_FACING, NORTH), x + 2, y + 1, z + 1); put(with(S(STONE_BUTTON), P_FACING, SOUTH), x + 2, y + 1, z - 1); }
        } else if (type == 3) {                          // bars
            int bars = S(IRON_BARS), west = with(bars, P_WEST, 1), east = with(bars, P_EAST, 1), both = with(east, P_WEST, 1);
            put(hole, x + 1, y, z); put(hole, x + 1, y + 1, z); put(west, x, y, z); put(west, x, y + 1, z);
            put(both, x, y + 2, z); put(both, x + 1, y + 2, z); put(both, x + 2, y + 2, z); put(east, x + 2, y + 1, z); put(east, x + 2, y, z);
        } else box(x, y, z, x + 2, y + 2, z, hole);
    }

#include "mccuda/building_mine.hpp"
#include "mccuda/building_rooms.hpp"
#include "mccuda/building_templates.hpp"

    MCCUDA_HD_FN void build(Pos reference) {
        switch (p.kind) {
        case PIECE_POOL: pool_piece(reference); break;
        case PIECE_IGLOO: igloo(reference); break;
        case PIECE_SHIPWRECK: shipwreck(reference); break;
        case PIECE_OCEAN_RUIN: ocean_ruin(reference); break;
        case PIECE_NETHER_FOSSIL: nether_fossil(reference); break;
        case PIECE_RUINED_PORTAL: ruined_portal(reference); break;
        case PIECE_BURIED_TREASURE: buried_treasure(); break;
        case MINE_ROOM: mine_room(); break;
        case MINE_CORRIDOR: mine_corridor(); break;
        case MINE_CROSSING: mine_crossing(); break;
        case MINE_STAIRS: mine_stairs(); break;
        case HOLD_STRAIGHT: hold_straight(); break;
        case HOLD_PRISON: hold_prison_hall(); break;
        case HOLD_LEFT: hold_left_turn(); break;
        case HOLD_RIGHT: hold_right_turn(); break;
        case HOLD_ROOM: hold_room_crossing(); break;
        case HOLD_STRAIGHT_STAIRS: hold_straight_stairs_down(); break;
        case HOLD_STAIRS: hold_stairs_down(); break;
        case HOLD_FIVE: hold_five_crossing(); break;
        case HOLD_CHEST: hold_chest_corridor(); break;
        case HOLD_LIBRARY: hold_library(); break;
        case HOLD_PORTAL: hold_portal_room(); break;
        case HOLD_FILLER: hold_filler_corridor(); break;
        case FORT_BRIDGE: fort_bridge_straight(); break;
        case FORT_CROSSING: fort_bridge_crossing(); break;
        case FORT_ROOM: fort_room_crossing(); break;
        case FORT_STAIRS: fort_stairs_room(); break;
        case FORT_THRONE: fort_monster_throne(); break;
        case FORT_ENTRANCE: fort_castle_entrance(); break;
        case FORT_CORRIDOR: fort_castle_small_corridor(); break;
        case FORT_CORRIDOR_CROSSING: fort_castle_small_corridor_crossing(); break;
        case FORT_RIGHT: fort_castle_small_corridor_right_turn(); break;
        case FORT_LEFT: fort_castle_small_corridor_left_turn(); break;
        case FORT_CORRIDOR_STAIRS: fort_castle_corridor_stairs(); break;
        case FORT_BALCONY: fort_castle_corridor_t_balcony(); break;
        case FORT_STALKS: fort_castle_stalk_room(); break;
        case FORT_END: fort_bridge_end_filler(); break;
        case PIECE_JUNGLE_TEMPLE: moss = true; jungle_temple(); break;
        case PIECE_DESERT_PYRAMID: desert_pyramid(); break;
        case PIECE_SWAMP_HUT: swamp_hut(); break;
        default: break;
        }
    }
};

#undef S

// The part of a start that falls in the chunk whose turn it is: StructureStart.placeInChunk, for its coded pieces
MCCUDA_HD_FN void place_start(FeatureLevel& l, FeatureRandom& r, Buildings& b, const BuiltStart& s) {
    Box bb{{l.cx * 16, l.low + 1, l.cz * 16}, {l.cx * 16 + 15, l.top_y(), l.cz * 16 + 15}};
    StructureRule rule = structure_rule(s.structure);
    int pyramid = -1;
    const Box& head = b.piece[s.first].box;
    Pos reference{head.center().x, head.low.y, head.center().z};
    for (int i = s.first; i < s.first + s.count; i++) {
        BuiltPiece& p = b.piece[i];
        if (!p.box.meets(bb)) continue;
        Carpenter c{l, p, r, bb};
        c.variant = rule.variant;
        if (p.kind == MINE_ROOM) {                       // where its ways out are: two corners each
            int corner = 0;
            Pos two[48];
            for (int j = p.first_junction; j >= 0 && corner < 48; j = b.junction[j].next) two[corner++] = b.junction[j].p;
            for (int k = 0; k + 1 < corner; k += 2) c.entrances[c.doors++] = Box::of(two[k], two[k + 1]);
        }
        c.build(reference);
    }
    for (int i = s.first; i < s.first + s.count; i++) if (b.piece[i].kind == PIECE_DESERT_PYRAMID) pyramid = i;
    if (pyramid >= 0) { Carpenter c{l, b.piece[pyramid], r, bb}; c.pyramid_sand(l.t->seed); }
}

// The buildings of one step, structure after structure; the starts of one in the order the game's set of them gives (LongOpenHashSet)
MCCUDA_HD_FN void place_step(FeatureLevel& l, FeatureRandom& r, uint64_t seed, int step) {
    Buildings& b = *l.buildings;
    for (int s = 0; s < STRUCTURES; s++) {
        StructureRule rule = structure_rule(s);
        if (rule.step != step) continue;
        r.set_seed(seed + rule.index + 10000 * step);
        int found[32], n = 0;
        for (int i = 0; i < b.starts && n < 32; i++) {
            const BuiltStart& v = b.start[i];
            if (v.structure != s || iabs(v.cx - l.cx) > 8 || iabs(v.cz - l.cz) > 8 || !v.box.meets_columns(l.cx * 16, l.cz * 16, l.cx * 16 + 15, l.cz * 16 + 15)) continue;
            int k = n++;                                 // as they were referenced: west to east, then north to south
            for (; k > 0 && (b.start[found[k - 1]].cx > v.cx || (b.start[found[k - 1]].cx == v.cx && b.start[found[k - 1]].cz > v.cz)); k--) found[k] = found[k - 1];
            found[k] = i;
        }
        if (!n) continue;
        int table[33], zero = -1;
        uint64_t keys[33];
        for (int i = 0; i < 32; i++) table[i] = -1;
        for (int i = 0; i < n; i++) {
            const BuiltStart& v = b.start[found[i]];
            uint64_t k = static_cast<uint32_t>(v.cx) | static_cast<uint64_t>(static_cast<uint32_t>(v.cz)) << 32;
            if (!k) { zero = found[i]; continue; }
            uint64_t h = k * 0x9E3779B97F4A7C15ull;
            h ^= h >> 32; h ^= h >> 16;
            int at = static_cast<int>(h & 31);
            while (table[at] >= 0) at = (at + 1) & 31;
            table[at] = found[i]; keys[at] = k;
        }
        if (zero >= 0) place_start(l, r, b, b.start[zero]);
        for (int at = 31; at >= 0; at--) if (table[at] >= 0) place_start(l, r, b, b.start[table[at]]);
    }
}

} // namespace mccuda
