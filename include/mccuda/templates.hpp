#pragma once
// A piece of a building put in the world: StructureTemplate.placeInWorld of Minecraft 26.4.1 and what changes its blocks on the way
#include "mccuda/trees.hpp"
#include "mccuda/structure_data.hpp"

namespace mccuda {

struct Box {
    Pos low, high;
    MCCUDA_HD bool holds(Pos p) const { return p.x >= low.x && p.x <= high.x && p.y >= low.y && p.y <= high.y && p.z >= low.z && p.z <= high.z; }
    MCCUDA_HD bool meets(const Box& b) const { return high.x >= b.low.x && low.x <= b.high.x && high.z >= b.low.z && low.z <= b.high.z && high.y >= b.low.y && low.y <= b.high.y; }
    MCCUDA_HD bool meets_columns(int x0, int z0, int x1, int z1) const { return high.x >= x0 && low.x <= x1 && high.z >= z0 && low.z <= z1; }
    MCCUDA_HD void add(const Box& b) {
        low = {imin(low.x, b.low.x), imin(low.y, b.low.y), imin(low.z, b.low.z)};
        high = {imax(high.x, b.high.x), imax(high.y, b.high.y), imax(high.z, b.high.z)};
    }
    MCCUDA_HD Box moved(int x, int y, int z) const { return {off(low, x, y, z), off(high, x, y, z)}; }
    MCCUDA_HD Box inflated(int n) const { return {off(low, -n, -n, -n), off(high, n, n, n)}; }
    MCCUDA_HD Pos center() const { return {low.x + (high.x - low.x + 1) / 2, low.y + (high.y - low.y + 1) / 2, low.z + (high.z - low.z + 1) / 2}; }
    MCCUDA_HD static Box of(Pos a, Pos b) { return {{imin(a.x, b.x), imin(a.y, b.y), imin(a.z, b.z)}, {imax(a.x, b.x), imax(a.y, b.y), imax(a.z, b.z)}}; }
};

// A place inside a piece once mirrored, then turned around a pivot
MCCUDA_HD Pos piece_place(Pos p, int mirror, int turn, Pos pivot) {
    if (mirror == MIRROR_LEFT_RIGHT) p.z = -p.z;
    if (mirror == MIRROR_FRONT_BACK) p.x = -p.x;
    switch (turn) {
    case 1: return {pivot.x + pivot.z - p.z, p.y, pivot.z - pivot.x + p.x};
    case 2: return {2 * pivot.x - p.x, p.y, 2 * pivot.z - p.z};
    case 3: return {pivot.x - pivot.z + p.z, p.y, pivot.x + pivot.z - p.x};
    }
    return p;
}
MCCUDA_HD int turned(int d, int turn) { for (int i = 0; i < turn && d > UP; i++) d = clockwise(d); return d; }
MCCUDA_HD int mirrored(int d, int mirror) { return (mirror == MIRROR_LEFT_RIGHT && axis_of(d) == AXIS_Z) || (mirror == MIRROR_FRONT_BACK && axis_of(d) == AXIS_X) ? opposite(d) : d; }
MCCUDA_HD Box piece_box(const PieceInfo& t, Pos at, int mirror, int turn, Pos pivot) {
    Box b = Box::of(piece_place({0, 0, 0}, mirror, turn, pivot), piece_place({t.size[0] - 1, t.size[1] - 1, t.size[2] - 1}, mirror, turn, pivot));
    return b.moved(at.x, at.y, at.z);
}
// Where the corner of a piece goes for the turned piece to start at p
MCCUDA_HD Pos piece_corner(const PieceInfo& t, Pos p, int mirror, int turn) {
    int x = t.size[0] - 1, z = t.size[2] - 1, mx = mirror == MIRROR_FRONT_BACK ? x : 0, mz = mirror == MIRROR_LEFT_RIGHT ? z : 0;
    return turn == 3 ? off(p, mz, 0, x - mx) : turn == 1 ? off(p, z - mz, 0, mx) : turn == 2 ? off(p, x - mx, 0, z - mz) : off(p, mx, 0, mz);
}

MCCUDA_HD float inverse_lerp_f(float v, float low, float high) { return (v - low) / (high - low); }
MCCUDA_HD float clamped_lerp_f(float a, float low, float high) { return a < 0.0f ? low : a > 1.0f ? high : low + a * (high - low); }

// A block on its way from a piece to the world
struct PieceBlock {
    Pos p, inside, reference;       // where it goes, where it is in the piece, where the building is
    int state;                      // as in the piece, neither mirrored nor turned
    bool nbt;
    int joint;                      // which jigsaw it is, -1: none
    FeatureRandom* shared;          // null: each block has its own random numbers, from its place
    MCCUDA_HD float roll() const {
        if (shared) return shared->next_float();
        LegacyRandomSource r = LegacyRandomSource::from_seed(position_seed(p.x, p.y, p.z));
        return next_float(r);
    }
};

enum StepKind : uint8_t { STEP_NO_MARKS, STEP_NO_AIR, STEP_JIGSAW, STEP_LIST, STEP_TO_SURFACE, STEP_AGE, STEP_BLACKSTONE, STEP_IN_LAVA, STEP_ROT };
struct PieceStep { StepKind kind; int list; float amount; };

struct PieceSettings {
    int mirror = MIRROR_NONE, turn = 0;
    Pos pivot{0, 0, 0};
    const Box* box = nullptr;       // nothing is placed out of it
    bool floods = true;             // what was water before floods the blocks that let it in
    bool known_shape = false;       // the blocks do not look at their neighbours
    FeatureRandom* shared = nullptr;
    PieceStep steps[10];
    int count = 0;
    MCCUDA_HD void add(StepKind k, int list = 0, float amount = 0.0f) { steps[count++] = {k, list, amount}; }
};

constexpr int PIECE_BLOCKS = 16384, PIECE_BITS = 32 * 32 * 384;
struct PlacedBlock { int16_t x, y, z; uint16_t state; int16_t cell_y; bool nbt; };
struct PieceWork {
    PlacedBlock blocks[PIECE_BLOCKS];
    int order[PIECE_BLOCKS];        // which of them count for the changes that happen to so many blocks only; then the blocks to flood
    uint64_t box[PIECE_BITS / 64], still[PIECE_BITS / 64];
};

MCCUDA_HD_FN bool process_block(int list, const FeatureLevel& l, PieceBlock& b);
MCCUDA_HD_FN bool process_some(int list, int k, const FeatureLevel& l, PieceBlock& b, int& limit);

MCCUDA_HD_FN int aged(int s, float moss, FeatureRandom* shared, Pos p) {
    LegacyRandomSource own = LegacyRandomSource::from_seed(position_seed(p.x, p.y, p.z));
    auto roll = [&]() -> float { return shared ? shared->next_float() : next_float(own); };
    auto pick = [&](int n) -> int { return shared ? shared->next_int(n) : own.next_int(n); };
    int b = state_block(s);
    if (b == BlockId::STONE_BRICKS || b == BlockId::STONE || b == BlockId::CHISELED_STONE_BRICKS) {
        if (roll() >= 0.5f) return s;
        int stairs[2];
        for (int i = 0; i < 2; i++) {
            int f = side_of(pick(4)), half = pick(2) == 0 ? PropValue::HALF_TOP : PropValue::HALF_BOTTOM;
            stairs[i] = state_with(state_with(block_state(i ? BlockId::MOSSY_STONE_BRICK_STAIRS : BlockId::STONE_BRICK_STAIRS), P_FACING, f), P_HALF, half);
        }
        bool mossy = roll() < moss;
        return pick(2) ? stairs[mossy] : static_cast<int>(block_state(mossy ? BlockId::MOSSY_STONE_BRICKS : BlockId::CRACKED_STONE_BRICKS));
    }
    if (block_in(TAG_STAIRS, b)) {
        if (roll() >= 0.5f) return s;
        bool mossy = roll() < moss;
        int i = pick(2);
        if (mossy) return i ? static_cast<int>(block_state(BlockId::MOSSY_STONE_BRICK_SLAB)) : state_like(block_state(BlockId::MOSSY_STONE_BRICK_STAIRS), s);
        return block_state(i ? BlockId::STONE_BRICK_SLAB : BlockId::STONE_SLAB);
    }
    if (block_in(TAG_SLABS, b)) return roll() < moss ? state_like(block_state(BlockId::MOSSY_STONE_BRICK_SLAB), s) : s;
    if (block_in(TAG_WALLS, b)) return roll() < moss ? state_like(block_state(BlockId::MOSSY_STONE_BRICK_WALL), s) : s;
    if (b == BlockId::OBSIDIAN) return roll() < 0.15f ? static_cast<int>(block_state(BlockId::CRYING_OBSIDIAN)) : s;
    return s;
}

MCCUDA_HD_FN int in_blackstone(int s) {
    int b = state_block(s), to;
    switch (b) {
    case BlockId::COBBLESTONE: case BlockId::MOSSY_COBBLESTONE: to = BlockId::BLACKSTONE; break;
    case BlockId::STONE: to = BlockId::POLISHED_BLACKSTONE; break;
    case BlockId::STONE_BRICKS: case BlockId::MOSSY_STONE_BRICKS: to = BlockId::POLISHED_BLACKSTONE_BRICKS; break;
    case BlockId::COBBLESTONE_STAIRS: case BlockId::MOSSY_COBBLESTONE_STAIRS: to = BlockId::BLACKSTONE_STAIRS; break;
    case BlockId::STONE_STAIRS: to = BlockId::POLISHED_BLACKSTONE_STAIRS; break;
    case BlockId::STONE_BRICK_STAIRS: case BlockId::MOSSY_STONE_BRICK_STAIRS: to = BlockId::POLISHED_BLACKSTONE_BRICK_STAIRS; break;
    case BlockId::COBBLESTONE_SLAB: case BlockId::MOSSY_COBBLESTONE_SLAB: to = BlockId::BLACKSTONE_SLAB; break;
    case BlockId::SMOOTH_STONE_SLAB: case BlockId::STONE_SLAB: to = BlockId::POLISHED_BLACKSTONE_SLAB; break;
    case BlockId::STONE_BRICK_SLAB: case BlockId::MOSSY_STONE_BRICK_SLAB: to = BlockId::POLISHED_BLACKSTONE_BRICK_SLAB; break;
    case BlockId::STONE_BRICK_WALL: case BlockId::MOSSY_STONE_BRICK_WALL: to = BlockId::POLISHED_BLACKSTONE_BRICK_WALL; break;
    case BlockId::COBBLESTONE_WALL: case BlockId::MOSSY_COBBLESTONE_WALL: to = BlockId::BLACKSTONE_WALL; break;
    case BlockId::CHISELED_STONE_BRICKS: to = BlockId::CHISELED_POLISHED_BLACKSTONE; break;
    case BlockId::CRACKED_STONE_BRICKS: to = BlockId::CRACKED_POLISHED_BLACKSTONE_BRICKS; break;
    case BlockId::IRON_BARS: to = BlockId::IRON_CHAIN; break;
    default: return s;
    }
    int n = block_state(to);
    constexpr BlockProp kept[] = {P_FACING, P_HALF, P_TYPE};
    for (BlockProp q : kept) if (state_has(s, q)) n = state_with(n, q, state_get(s, q));
    return n;
}

// false: the block is not placed
MCCUDA_HD_FN bool process_step(const FeatureLevel& l, const PieceInfo& t, const PieceStep& s, PieceBlock& b) {
    int block = state_block(b.state);
    switch (s.kind) {
    case STEP_NO_MARKS: return block != BlockId::STRUCTURE_BLOCK;
    case STEP_NO_AIR: return block != BlockId::STRUCTURE_BLOCK && block != BlockId::AIR;
    case STEP_JIGSAW:
        if (block != BlockId::JIGSAW || b.joint < 0) return true;
        b.state = l.made->joints[t.first_joint + b.joint].final_state;
        b.nbt = false;
        return state_block(b.state) != BlockId::STRUCTURE_VOID;
    case STEP_LIST: return process_block(s.list, l, b);
    case STEP_TO_SURFACE: b.p.y = l.top(static_cast<HeightKind>(s.list), b.p.x, b.p.z) + static_cast<int>(s.amount) + b.inside.y; return true;
    case STEP_AGE: b.state = aged(b.state, s.amount, b.shared, b.p); return true;
    case STEP_BLACKSTONE: b.state = in_blackstone(b.state); return true;
    case STEP_IN_LAVA: if (l.block(b.p) == BlockId::LAVA && !state_is(b.state, IS_OUTLINE_FULL)) b.state = block_state(BlockId::LAVA); return true;
    case STEP_ROT: return b.roll() <= s.amount;
    }
    return true;
}

// Water poured in a block that may take it: fluid is the state it comes from
MCCUDA_HD int flooded(int s, int fluid) {
    int b = state_block(s);
    if (!state_is(fluid, IS_WATER) || state_get(s, P_WATERLOGGED) != 0) return s;
    if (state_get(s, P_TYPE) == PropValue::TYPE_DOUBLE && block_in(TAG_SLABS, b)) return s;
    s = state_with(s, P_WATERLOGGED, 1);
    return block_in(TAG_CAMPFIRES, b) || block_in(TAG_CANDLES, b) ? state_with(s, P_LIT, 0) : s;
}

MCCUDA_HD int from_neighbours(FeatureLevel& l, int s, Pos p) {
    constexpr int order[] = {WEST, EAST, NORTH, SOUTH, DOWN, UP};
    for (int d : order) s = update_shape(l, s, p, d, l.at(go(p, d)));
    return s;
}

// The piece with its corner at `at`; r: for what is in the chests
MCCUDA_HD_FN bool place_piece(FeatureLevel& l, int piece, Pos at, Pos reference, const PieceSettings& c, FeatureRandom& r) {
    const PieceInfo& t = l.made->pieces[piece];
    PieceWork& w = *l.pieces;
    if (!t.palettes) return false;
    int palette;
    if (c.shared) palette = c.shared->next_int(t.palettes);
    else { LegacyRandomSource q = LegacyRandomSource::from_seed(position_seed(at.x, at.y, at.z)); palette = q.next_int(t.palettes); }
    if (t.blocks == 0 || t.size[0] < 1 || t.size[1] < 1 || t.size[2] < 1) return false;
    const PieceCell* cells = l.made->cells + t.first_block + palette * t.blocks;
    bool whole = !c.box;
    int limit = 0, n = 0, joint = 0;
    PieceBlock none{at, at, reference, 0, false, -1, c.shared};
    for (int i = 0; i < c.count; i++) if (c.steps[i].kind == STEP_LIST && process_some(c.steps[i].list, 0, l, none, limit)) whole = true;
    for (int i = 0; i < t.blocks; i++) {
        const PieceCell& cell = cells[i];
        Pos inside{cell.x, cell.y, cell.z}, q = piece_place(inside, c.mirror, c.turn, c.pivot);
        PieceBlock b{off(at, q.x, q.y, q.z), inside, reference, cell.state, (cell.kind & CELL_HAS_NBT) != 0, cell.kind & CELL_IS_JIGSAW ? joint++ : -1, c.shared};
        if (!whole && !c.box->holds(b.p)) continue;
        bool kept = true;
        for (int k = 0; k < c.count && kept; k++) kept = process_step(l, t, c.steps[k], b);
        if (!kept) continue;
        if (n == PIECE_BLOCKS) { l.work->overflows++; return false; }
        w.blocks[n++] = {static_cast<int16_t>(b.p.x - at.x), static_cast<int16_t>(b.p.y - at.y), static_cast<int16_t>(b.p.z - at.z), static_cast<uint16_t>(b.state), static_cast<int16_t>(cell.y), b.nbt};
    }
    auto place_of = [&](const PlacedBlock& b) { return off(at, b.x, b.y, b.z); };
    for (int i = 0; i < c.count && n; i++) {
        if (c.steps[i].kind != STEP_LIST) continue;
        for (int k = 0; process_some(c.steps[i].list, k, l, none, limit); k++) {
            LegacyRandomSource q = LegacyRandomSource::from_seed(l.t->seed);
            LegacyRandomSource own = random_at(LegacyPositional::fork(q), at.x, at.y, at.z);
            int most = imin(limit, n), changed = 0;
            for (int j = 0; j < n; j++) w.order[j] = j;
            for (int j = n; j > 1; j--) { int o = own.next_int(j), v = w.order[j - 1]; w.order[j - 1] = w.order[o]; w.order[o] = v; }
            for (int j = 0; j < n && changed < most; j++) {
                PlacedBlock& b = w.blocks[w.order[j]];
                PieceBlock one{place_of(b), {0, b.cell_y, 0}, reference, b.state, b.nbt, -1, c.shared};
                if (!process_some(c.steps[i].list, k, l, one, limit) || (one.state == b.state && one.nbt == b.nbt)) continue;
                b.state = static_cast<uint16_t>(one.state); b.nbt = one.nbt;
                changed++;
            }
        }
    }
    if (c.box) { int m = 0; for (int i = 0; i < n; i++) if (c.box->holds(place_of(w.blocks[i]))) w.blocks[m++] = w.blocks[i]; n = m; }
    if (!n) return true;
    TreeBox b{w.box, {INT_MAX, INT_MAX, INT_MAX}, {INT_MIN, INT_MIN, INT_MIN}, 0, 0, 0};
    for (int i = 0; i < n; i++) {
        Pos p = place_of(w.blocks[i]);
        if (!l.may_write(p.x, p.z)) continue;
        b.low = {imin(b.low.x, p.x), imin(b.low.y, p.y), imin(b.low.z, p.z)};
        b.high = {imax(b.high.x, p.x), imax(b.high.y, p.y), imax(b.high.z, p.z)};
    }
    if (b.low.x > b.high.x) return true;
    b.nx = b.high.x - b.low.x + 1; b.ny = b.high.y - b.low.y + 1; b.nz = b.high.z - b.low.z + 1;
    if (static_cast<int64_t>(b.nx) * b.ny * b.nz > PIECE_BITS) { l.work->overflows++; return false; }
    for (int i = 0; i < (b.nx * b.ny * b.nz + 63) / 64; i++) w.box[i] = w.still[i] = 0;
    TreeBox still = b;
    still.bits = w.still;
    int m = 0, dry = 0;
    for (int i = 0; i < n; i++) {
        Pos p = place_of(w.blocks[i]);
        int was = l.at(p), s = state_turned(w.blocks[i].state, c.mirror, c.turn);
        if (!l.set(p, s)) continue;
        w.blocks[m++] = w.blocks[i];
        b.fill(p);
        if (w.blocks[i].nbt && state_is(s, IS_LOOT_CONTAINER)) r.next_long();
        if (!c.floods) continue;
        if (state_is(s, IS_SOURCE)) still.fill(p);
        else if (state_is(s, HOLDS_LIQUID)) {
            int now = flooded(s, was);
            if (now != s) l.set(p, now);
            if (!state_is(was, IS_SOURCE)) w.order[dry++] = m - 1;
        }
    }
    for (bool filled = true; filled && dry;) {
        filled = false;
        int left = 0;
        for (int i = 0; i < dry; i++) {
            constexpr int from[] = {UP, NORTH, EAST, SOUTH, WEST};
            Pos p = place_of(w.blocks[w.order[i]]);
            int s = l.at(p), fluid = s;
            for (int k = 0; k < 5 && !state_is(fluid, IS_SOURCE); k++) {
                Pos q = go(p, from[k]);
                int f = l.at(q);
                if (state_is(f, IS_SOURCE) && !still.full(q)) fluid = f;
            }
            if (!state_is(fluid, IS_SOURCE) || !state_is(s, HOLDS_LIQUID)) { w.order[left++] = w.order[i]; continue; }
            int now = flooded(s, fluid);
            if (now != s) l.set(p, now);
            filled = true;
        }
        dry = left;
    }
    if (c.known_shape) return true;
    shape_edges(l, b);
    for (int i = 0; i < m; i++) {
        Pos p = place_of(w.blocks[i]);
        int s = l.at(p), now = from_neighbours(l, s, p);
        if (now != s) l.set(p, now);
    }
    return true;
}

// ---------------------------------------------------------------------------------------------------- decorations made of pieces

// turns: a bit for each way it may be turned
MCCUDA_HD_FN bool place_template(FeatureLevel& l, FeatureRandom& r, Pos p, int piece, int turn, int processors) {
    const PieceInfo& t = l.made->pieces[piece];
    int dx = turned(WEST, turn), dz = turned(NORTH, turn);
    Pos at = go(go(p, dx, t.size[0] / 2), dz, t.size[2] / 2);
    PieceSettings c;
    c.turn = turn; c.shared = &r;
    if (processors >= 0) c.add(STEP_LIST, processors);
    return place_piece(l, piece, at, at, c, r);
}

MCCUDA_HD_FN bool place_fossil(FeatureLevel& l, FeatureRandom& r, Pos p, const uint16_t* bones, const uint16_t* overlays, int count, int bone_rules, int overlay_rules, int most_open) {
    int turn = r.next_int(4), which = r.next_int(count);
    const PieceInfo& t = l.made->pieces[bones[which]];
    int cx = p.x >> 4, cz = p.z >> 4;
    Box box{{cx * 16 - 16, l.low, cz * 16 - 16}, {cx * 16 + 31, l.top_y(), cz * 16 + 31}};
    int sx = t.size[turn & 1 ? 2 : 0], sz = t.size[turn & 1 ? 0 : 2];
    Pos corner = off(p, -sx / 2, 0, -sz / 2);
    int lowest = p.y;
    for (int x = 0; x < sx; x++) for (int z = 0; z < sz; z++) lowest = imin(lowest, l.top(OCEAN_FLOOR_WG, corner.x + x, corner.z + z));
    corner.y = imax(lowest - 15 - r.next_int(10), l.low + 10);
    Pos at = piece_corner(t, corner, MIRROR_NONE, turn);
    Box b = piece_box(t, at, MIRROR_NONE, turn, {0, 0, 0});
    int open = 0;
    for (int i = 0; i < 8; i++) {
        int s = l.at({i & 1 ? b.high.x : b.low.x, i & 2 ? b.high.y : b.low.y, i & 4 ? b.high.z : b.low.z});
        open += state_is(s, IS_AIR) || state_block(s) == BlockId::LAVA || state_block(s) == BlockId::WATER;
    }
    if (open > most_open) return false;
    PieceSettings c;
    c.turn = turn; c.box = &box; c.shared = &r;
    c.add(STEP_LIST, bone_rules);
    place_piece(l, bones[which], at, at, c, r);
    c.count = 0;
    c.add(STEP_LIST, overlay_rules);
    place_piece(l, overlays[which], at, at, c, r);
    return true;
}

} // namespace mccuda
