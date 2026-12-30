#pragma once
// The kinds of decorations of Minecraft 26.4.1, each with the game's own steps and draws. What they are made of comes as numbers:
// a provider (which block state goes here) and a condition (is this place all right) are cases of generated/feature_table.hpp.
#include "mccuda/block_rules.hpp"

namespace mccuda {

// ---------------------------------------------------------------------------------------------------- generated

// A provider below 0 is a function of the table; otherwise it is the state itself. NO_STATE: it has nothing to say
MCCUDA_HD_FN int provide_case(int id, const FeatureLevel& l, FeatureRandom& r, Pos p);
MCCUDA_HD_FN bool test(int id, const FeatureLevel& l, Pos p);
MCCUDA_HD_FN int number_case(int id, FeatureRandom& r);
constexpr int NUMBER_CASES = -1000;             // a number from there down is drawn, the others are themselves
MCCUDA_HD int number(int id, FeatureRandom& r) { return id > NUMBER_CASES ? id : number_case(NUMBER_CASES - id, r); }
MCCUDA_HD int maybe(int id, const FeatureLevel& l, FeatureRandom& r, Pos p) { return id >= 0 ? id : provide_case(id, l, r, p); }
MCCUDA_HD int provide(int id, const FeatureLevel& l, FeatureRandom& r, Pos p) { int s = maybe(id, l, r, p); return s == NO_STATE ? l.at(p) : s; }

constexpr int PATCH = 1024, LAYER_SPOTS = 4096, TREE = 4096, TREE_BOX = 1 << 18;

struct FoliageSpot { Pos p; int wider; bool wide; };

// What a tree is made of, while it grows
struct TreeWork {
    JavaPosSet<TREE> roots, trunks, leaves;
    Pos root_list[TREE], log_list[TREE], leaf_list[TREE], shuffled[TREE], added[TREE * 2], queue[2][TREE];
    int root_count, log_count, leaf_count, added_count;
    FoliageSpot foliage[256];
    int foliage_count;
    uint64_t box[TREE_BOX / 64];
};

// What the decorations need besides the level, too big for a stack
struct FeatureWork {
    XoroshiroPositional region;                 // seed the random numbers of a region, in the Overworld and elsewhere
    LegacyPositional old_region;
    NormalNoiseState noises[FEATURE_NOISES];
    Pos spots[LAYER_SPOTS];
    JavaPosSet<PATCH> patch, wet;
    TreeWork tree;
    int overflows;                              // lists that turned out too short: must stay 0
};

// ---------------------------------------------------------------------------------------------------- numbers

MCCUDA_HD float clamp_f(float v, float low, float high) { return v < low ? low : v > high ? high : v; }
MCCUDA_HD double clamp_d(double v, double low, double high) { return v < low ? low : v > high ? high : v; }
MCCUDA_HD double clamped_map(double v, double from0, double from1, double to0, double to1) {
    double a = (v - from0) / (from1 - from0);
    return a < 0.0 ? to0 : a > 1.0 ? to1 : to0 + a * (to1 - to0);
}
MCCUDA_HD float clamped_normal(FeatureRandom& r, float mean, float deviation, float low, float high) {
    return clamp_f(mean + static_cast<float>(r.next_gaussian()) * deviation, low, high);
}
MCCUDA_HD int iabs(int v) { return v < 0 ? -v : v; }
MCCUDA_HD int imin(int a, int b) { return a < b ? a : b; }
MCCUDA_HD int imax(int a, int b) { return a > b ? a : b; }
MCCUDA_HD int distance_manhattan(Pos a, Pos b) { return iabs(a.x - b.x) + iabs(a.y - b.y) + iabs(a.z - b.z); }
MCCUDA_HD double distance_sq(Pos a, Pos b) { double x = a.x - b.x, y = a.y - b.y, z = a.z - b.z; return x * x + y * y + z * z; }

// From the nearest to the farthest, as BlockPos.withinBoxByManhattanDistance; f says whether to go on
template <typename F> MCCUDA_HD void by_distance(Pos o, int rx, int ry, int rz, F&& f) {
    for (int depth = 0; depth <= rx + ry + rz; depth++) {
        int mx = imin(rx, depth);
        for (int x = -mx; x <= mx; x++) {
            int my = imin(ry, depth - iabs(x));
            for (int y = -my; y <= my; y++) {
                int z = depth - iabs(x) - iabs(y);
                if (z > rz) continue;
                if (!f(off(o, x, y, z)) || (z != 0 && !f(off(o, x, y, -z)))) return;
            }
        }
    }
}

// ---------------------------------------------------------------------------------------------------- places

// Goes from p towards d until a place is right; false: none in reach. allowed: what it may cross, -1 anything
MCCUDA_HD_FN bool scan_for(const FeatureLevel& l, Pos& p, int d, int steps, int target, int allowed) {
    if (allowed >= 0 && !test(allowed, l, p)) return false;
    for (int i = 0; i < steps; i++) {
        if (test(target, l, p)) return true;
        p = go(p, d);
        if (l.outside(p.y)) return false;
        if (allowed >= 0 && !test(allowed, l, p)) break;
    }
    return test(target, l, p);
}
// Every floor under the sky, the highest first: how many places it found
MCCUDA_HD_FN int spots_on_layers(FeatureLevel& l, FeatureRandom& r, Pos o, int count) {
    int n = 0, was = -1;
    auto open = [&](Pos p) { int b = l.block(p); return l.air(p) || b == BlockId::WATER || b == BlockId::LAVA; };
    for (int layer = 0; n != was; layer++) {
        was = n;
        for (int i = 0; i < number(count, r); i++) {
            Pos p{o.x + r.next_int(16), 0, 0};
            p.z = o.z + r.next_int(16);
            p.y = l.top(MOTION_BLOCKING, p.x, p.z);
            bool now = open(p);
            for (int on = 0; p.y >= l.low + 1; p.y--) {
                bool under = open(below(p));
                if (!under && now && l.block(below(p)) != BlockId::BEDROCK && on++ == layer) { if (n < LAYER_SPOTS) l.work->spots[n++] = p; else l.work->overflows++; break; }
                now = under;
            }
        }
    }
    return n;
}

// ---------------------------------------------------------------------------------------------------- helpers of the game

MCCUDA_HD bool water_source(int s) { return state_is(s, IS_WATER) && state_block(s) == BlockId::WATER; }
MCCUDA_HD bool air_or_water(int s) { return state_is(s, IS_AIR) || state_block(s) == BlockId::WATER; }
MCCUDA_HD int fluid_of(int s) { return static_cast<int>((state_flags(s) >> IS_WATER & 15) | (state_flags(s) >> IS_WET & 3) << 4); }
MCCUDA_HD int wetted(const FeatureLevel& l, Pos p, int s) { return state_with(s, P_WATERLOGGED, l.is(p, IS_WET)); }
MCCUDA_HD bool replace_unless(FeatureLevel& l, Pos p, int s, int kept) { return !l.in(p, kept) && l.set(p, s); }

// The state with the values another one has
MCCUDA_HD_FN int state_like(int s, int other) {
    int b = state_block(other);
    for (int i = block_prop_at(b); i < block_prop_at(b + 1); i++) {
        BlockProp q = static_cast<BlockProp>(block_prop_row(i).prop);
        s = state_with(s, q, state_get(other, q));
    }
    return s;
}
MCCUDA_HD int state_turned(int s, int d) {
    s = state_with(state_with(s, P_AXIS, axis_of(d)), P_FACING, d);
    return s;
}

MCCUDA_HD_FN int random_state(const uint16_t* states, int n, float noise) {
    float v = clamp_f((1.0f + noise) / 2.0f, 0.0f, 0.9999f);
    return states[static_cast<int>(v * n)];
}
MCCUDA_HD float noise_at(const NormalNoiseState& n, Pos p, double scale) { return n.get(p.x * scale, p.y * scale, p.z * scale); }
MCCUDA_HD float slow_noise_at(const NormalNoiseState& n, Pos p, float scale) { return n.get(p.x * scale, p.y * scale, p.z * scale); }

// ---------------------------------------------------------------------------------------------------- pale moss carpet

MCCUDA_HD_FN int moss_carpet_state(const FeatureLevel& l, int s, Pos p, bool make_sides) {
    make_sides |= state_get(s, P_BOTTOM) == 1;
    for (int i = 0; i < 4; i++) {
        int d = side_of(i);
        BlockProp q = side_prop(d);
        int side = attaches(l, p, d) ? (make_sides ? PropValue::EAST_LOW : state_get(s, q)) : PropValue::EAST_NONE;
        if (side == PropValue::EAST_LOW) {
            int up = l.at(above(p));
            if (state_block(up) == BlockId::PALE_MOSS_CARPET && state_get(up, q) != PropValue::EAST_NONE && state_get(up, P_BOTTOM) != 1) side = PropValue::EAST_TALL;
            if (state_get(s, P_BOTTOM) != 1) {
                int down = l.at(below(p));
                if (state_block(down) == BlockId::PALE_MOSS_CARPET && state_get(down, q) == PropValue::EAST_NONE) side = PropValue::EAST_NONE;
            }
        }
        s = state_with(s, q, side);
    }
    return s;
}
MCCUDA_HD_FN void place_moss_carpet(FeatureLevel& l, Pos p) {
    int plain = block_state(BlockId::PALE_MOSS_CARPET), under = moss_carpet_state(l, plain, p, true);
    l.set(p, under);
    Pos up = above(p);
    int before = l.at(up);
    bool same = state_block(before) == BlockId::PALE_MOSS_CARPET;
    if ((same && state_get(before, P_BOTTOM) == 1) || (!same && !state_is(before, IS_REPLACEABLE))) return;
    int top = moss_carpet_state(l, state_with(plain, P_BOTTOM, 0), up, true);
    bool any = false;
    for (int i = 0; i < 4; i++) {
        BlockProp q = side_prop(side_of(i));
        if (state_get(top, q) != PropValue::EAST_NONE && !l.own.next_boolean()) top = state_with(top, q, PropValue::EAST_NONE);
        any |= state_get(top, q) != PropValue::EAST_NONE;
    }
    if (!any || top == before) return;
    l.set(up, top);
    l.set(p, moss_carpet_state(l, under, p, true));
}

// ---------------------------------------------------------------------------------------------------- small ones

MCCUDA_HD bool double_plant(int block) { int k = survive_kind(block); return k == SURVIVE_DOUBLE_PLANT || k == SURVIVE_TALL_SEAGRASS || k == SURVIVE_SMALL_DRIPLEAF; }

MCCUDA_HD_FN bool place_simple_block(FeatureLevel& l, FeatureRandom& r, Pos p, int what) {
    int s = maybe(what, l, r, p);
    if (s == NO_STATE || !can_survive(l, s, p)) return false;
    if (double_plant(state_block(s))) {
        int up = l.at(above(p));
        if (!state_is(up, IS_AIR) && (fluid_of(s) != fluid_of(up) || !state_is(up, IS_REPLACEABLE))) return false;
        l.set(p, wetted(l, p, state_with(s, P_HALF, PropValue::HALF_LOWER)));
        l.set(above(p), wetted(l, above(p), state_with(s, P_HALF, PropValue::HALF_UPPER)));
    } else if (state_block(s) == BlockId::PALE_MOSS_CARPET) place_moss_carpet(l, p);
    else l.set(p, s);
    return true;
}

struct ColumnLayer { int height, what; };
MCCUDA_HD_FN bool place_block_column(FeatureLevel& l, FeatureRandom& r, Pos p, ColumnLayer* layer, int n, int d, int allowed, bool keep_tip) {
    int total = 0;
    for (int i = 0; i < n; i++) total += layer[i].height;
    if (total == 0) return false;
    Pos next = go(p, d);
    for (int y = 0; y < total; y++) {
        if (!test(allowed, l, next)) {
            int extra = total - y;
            for (int k = 0; k < n && extra > 0; k++) {
                int i = keep_tip ? k : n - 1 - k, cut = imin(layer[i].height, extra);
                extra -= cut;
                layer[i].height -= cut;
            }
            break;
        }
        next = go(next, d);
    }
    for (int i = 0; i < n; i++) for (int y = 0; y < layer[i].height; y++) { l.set(p, provide(layer[i].what, l, r, p)); p = go(p, d); }
    return true;
}

MCCUDA_HD_FN bool place_spring_feature(FeatureLevel& l, Pos p, int state, bool needs_floor, int rocks, int holes, int valid) {
    if (!l.in(above(p), valid) || (needs_floor && !l.in(below(p), valid))) return false;
    if (!l.air(p) && !l.in(p, valid)) return false;
    constexpr int around[] = {WEST, EAST, NORTH, SOUTH, DOWN};
    for (int i = 0; i < 5; i++) { Pos q = go(p, around[i]); rocks -= l.in(q, valid); holes -= l.air(q); }
    if (rocks != 0 || holes != 0) return false;
    l.set(p, state);
    return true;
}

MCCUDA_HD_FN bool place_disk(FeatureLevel& l, FeatureRandom& r, Pos o, int what, int target, int radius, int half) {
    bool any = false;
    for (int z = -radius; z <= radius; z++) for (int x = -radius; x <= radius; x++) {
        if (x * x + z * z > radius * radius) continue;
        for (int y = o.y + half; y >= o.y - half; y--) {
            Pos p{o.x + x, y, o.z + z};
            if (!test(target, l, p)) continue;
            int s = maybe(what, l, r, p);
            if (s != NO_STATE) { l.set(p, s); any = true; }
        }
    }
    return any;
}

MCCUDA_HD_FN bool place_block_pile(FeatureLevel& l, FeatureRandom& r, Pos o, int what) {
    if (o.y < l.low + 5) return false;
    int rx = 2 + r.next_int(2), rz = 2 + r.next_int(2);
    for (int z = -rz; z <= rz; z++) for (int y = 0; y <= 1; y++) for (int x = -rx; x <= rx; x++) {
        float a = r.next_float() * 10.0f;
        if (!(x * x + z * z <= a - r.next_float() * 6.0f) && !(r.next_float() < 0.031)) continue;
        Pos p = off(o, x, y, z);
        if (!l.air(p)) continue;
        if (l.block(below(p)) == BlockId::DIRT_PATH ? r.next_boolean() : sturdy(l, below(p), UP)) l.set(p, provide(what, l, r, p));
    }
    return true;
}

MCCUDA_HD_FN bool place_vines(FeatureLevel& l, Pos p) {
    if (!l.air(p)) return false;
    for (int d = 1; d < 6; d++) if (attaches(l, p, d)) { l.set(p, state_with(block_state(BlockId::VINE), side_prop(d), 1)); return true; }
    return false;
}

MCCUDA_HD bool warm(const FeatureLevel& l, Pos p, int biome) { return biome_temperature(*l.t, biome, p.x, p.y, p.z, l.sea) >= 0.15f; }
MCCUDA_HD_FN bool freezes(const FeatureLevel& l, Pos p, int biome) { return !warm(l, p, biome) && !l.outside(p.y) && l.block(p) == BlockId::WATER && l.is(p, IS_WATER); }

MCCUDA_HD_FN bool place_freeze_top_layer(FeatureLevel& l, Pos o) {
    for (int x = o.x; x < o.x + 16; x++) for (int z = o.z; z < o.z + 16; z++) {
        Pos p{x, l.top(MOTION_BLOCKING, x, z), z}, under = below(p);
        int biome = l.biome(p), snow = block_state(BlockId::SNOW);
        if (freezes(l, under, biome)) l.set(under, block_state(BlockId::ICE));
        if (!Biome::rains(biome) || warm(l, p, biome) || l.outside(p.y)) continue;
        if ((!l.air(p) && l.block(p) != BlockId::SNOW) || !can_survive(l, snow, p)) continue;
        l.set(p, snow);
        l.set(under, state_with(l.at(under), P_SNOWY, 1));
    }
    return true;
}

// ---------------------------------------------------------------------------------------------------- lichen and veins

MCCUDA_HD int multiface_state(const FeatureLevel& l, int block, int old, Pos p, int d) {
    bool same = state_block(old) == block;
    if ((same && state_get(old, side_prop(d)) == 1) || !attaches(l, p, d)) return NO_STATE;
    int s = same ? old : state_with(block_state(block), P_WATERLOGGED, state_is(old, IS_WATER));
    return state_with(s, side_prop(d), 1);
}
MCCUDA_HD_FN bool vein_may_replace(const FeatureLevel& l, int block, Pos from, Pos p, int d, int old) {
    if (block == BlockId::SCULK_VEIN) {
        int against = l.block(go(p, d));
        if (against == BlockId::SCULK || against == BlockId::SCULK_CATALYST || against == BlockId::MOVING_PISTON) return false;
        if (distance_manhattan(from, p) == 2 && sturdy(l, go(from, opposite(d)), d)) return false;
        if (fluid_of(old) != 0 && !state_is(old, IS_WATER)) return false;
        if (block_in(TAG_FIRE, state_block(old))) return false;
        if (state_is(old, IS_REPLACEABLE)) return true;
    }
    return state_is(old, IS_AIR) || state_block(old) == block || water_source(old);
}
// One step from the face `face` of the state s at p towards d; ways: same place, same plane, round the corner
MCCUDA_HD_FN bool spread_face(FeatureLevel& l, int block, int s, Pos p, int face, int d, int ways = 3) {
    if (axis_of(d) == axis_of(face)) return false;
    bool other = block == BlockId::SCULK_VEIN && state_block(s) != BlockId::SCULK_VEIN;
    if (!other && !(state_get(s, side_prop(face)) == 1 && state_get(s, side_prop(d)) != 1)) return false;
    for (int way = 0; way < ways; way++) {
        Pos q = way == 0 ? p : way == 1 ? go(p, d) : go(go(p, d), face);
        int on = way == 0 ? d : way == 1 ? face : opposite(d), old = l.at(q);
        if (!vein_may_replace(l, block, p, q, on, old)) continue;
        int put = multiface_state(l, block, old, q, on);
        if (put != NO_STATE) return l.set(q, put);
    }
    return false;
}
MCCUDA_HD bool spread_all(FeatureLevel& l, int block, int s, Pos p, int ways) {
    bool any = false, other = block == BlockId::SCULK_VEIN && state_block(s) != BlockId::SCULK_VEIN;
    for (int face = 0; face < 6; face++) if (other || state_get(s, side_prop(face)) == 1) for (int d = 0; d < 6; d++) any |= spread_face(l, block, s, p, face, d, ways);
    return any;
}

MCCUDA_HD_FN bool place_multiface_growth(FeatureLevel& l, FeatureRandom& r, Pos o, int block, int range, bool floor, bool ceiling, bool wall, float spreads, int on) {
    if (!air_or_water(l.at(o))) return false;
    int list[6], n = 0;
    if (ceiling) list[n++] = UP;
    if (floor) list[n++] = DOWN;
    if (wall) for (int i = 0; i < 4; i++) list[n++] = side_of(i);
    int dirs[6];
    for (int i = 0; i < n; i++) dirs[i] = list[i];
    r.shuffle(dirs, n);
    auto grow = [&](Pos p, int old, const int* ways, int m) {
        for (int i = 0; i < m; i++) {
            if (!l.in(go(p, ways[i]), on)) continue;
            int s = multiface_state(l, block, old, p, ways[i]);
            if (s == NO_STATE) return false;
            l.set(p, s);
            if (r.next_float() < spreads) {
                int all[6] = {0, 1, 2, 3, 4, 5};
                r.shuffle(all, 6);
                for (int k = 0; k < 6; k++) if (spread_face(l, block, s, p, ways[i], all[k])) break;
            }
            return true;
        }
        return false;
    };
    if (grow(o, l.at(o), dirs, n)) return true;
    for (int i = 0; i < n; i++) {
        int rest[6], m = 0;
        for (int k = 0; k < n; k++) if (list[k] != opposite(dirs[i])) rest[m++] = list[k];
        r.shuffle(rest, m);
        for (int k = 0; k < range; k++) {
            Pos p = go(o, dirs[i]);         // the game looks at the same place every time
            int s = l.at(p);
            if (!air_or_water(s) && state_block(s) != block) break;
            if (grow(p, s, rest, m)) return true;
        }
    }
    return false;
}

// ---------------------------------------------------------------------------------------------------- sculk

struct SculkCharge { Pos p; int charge, wait, decay, faces; };     // faces: -1 not known yet
MCCUDA_HD int sculk_kind(int s) { int b = state_block(s); return b == BlockId::SCULK ? 1 : b == BlockId::SCULK_VEIN ? 2 : 0; }

struct Sculk {
    FeatureLevel& l; FeatureRandom& r; Pos o;
    static constexpr int COST = 50, NEAR = 1, DECAY = 5, MORE_DECAY = 10;

    MCCUDA_HD_FN void discharged(int s, Pos p) {
        if (state_block(s) != BlockId::SCULK_VEIN) return;
        for (int d = 0; d < 6; d++) if (state_get(s, side_prop(d)) == 1 && l.block(go(p, d)) == BlockId::SCULK) s = state_with(s, side_prop(d), 0);
        if (!has_any_face(s)) s = fluid_of(l.at(p)) == 0 ? AIR_STATE : static_cast<int>(block_state(BlockId::WATER));
        l.set(p, s);
    }
    MCCUDA_HD_FN bool spread(int s, Pos p, int faces) {
        if (sculk_kind(s)) return spread_all(l, BlockId::SCULK_VEIN, s, p, 3);
        if (faces < 0) return spread_all(l, BlockId::SCULK_VEIN, s, p, 1);
        if (faces == 0) return spread_all(l, BlockId::SCULK_VEIN, s, p, 3);
        if (!state_is(s, IS_AIR) && !state_is(s, IS_WATER)) return false;
        int put = block_state(BlockId::SCULK_VEIN);
        bool any = false;
        for (int d = 0; d < 6; d++) if (faces >> d & 1 && attaches(l, p, d)) { put = state_with(put, side_prop(d), 1); any = true; }
        if (any) l.set(p, state_with(put, P_WATERLOGGED, fluid_of(s) != 0));
        return any;
    }
    MCCUDA_HD_FN bool grow_under(Pos p) {
        int s = l.at(p), dirs[6] = {0, 1, 2, 3, 4, 5};
        r.shuffle(dirs, 6);
        for (int i = 0; i < 6; i++) {
            if (state_get(s, side_prop(dirs[i])) != 1) continue;
            Pos q = go(p, dirs[i]);
            if (!l.in(q, TAG_SCULK_REPLACEABLE_WORLD_GEN)) continue;
            int sculk = block_state(BlockId::SCULK);
            l.set(q, sculk);
            spread_all(l, BlockId::SCULK_VEIN, sculk, q, 3);
            for (int d = 0; d < 6; d++) if (d != opposite(dirs[i])) discharged(l.at(go(q, d)), go(q, d));
            return true;
        }
        return false;
    }
    MCCUDA_HD bool may_grow(Pos p) {
        if (!l.air(above(p)) && !water_source(l.at(above(p)))) return false;
        int n = 0;
        for (int x = -4; x <= 4; x++) for (int y = 0; y <= 2; y++) for (int z = -4; z <= 4; z++) n += l.in(off(p, x, y, z), TAG_SCULK_GROWTH_INHIBITORS);
        return n <= 2;
    }
    MCCUDA_HD_FN int use(SculkCharge& c, int kind, bool veins) {
        if (kind == 0) return c.decay > 0 ? c.charge : 0;
        if (kind == 2) {
            if (veins && grow_under(c.p)) return c.charge - 1;
            return r.next_int(DECAY) == 0 ? floor_i(c.charge * 0.5f) : c.charge;
        }
        if (c.charge == 0 || r.next_int(DECAY) != 0) return c.charge;
        bool close = distance_sq(c.p, o) < NEAR * NEAR;
        if (!close && may_grow(c.p)) {
            if (r.next_int(COST) < c.charge) {
                Pos p = above(c.p);
                int s = r.next_int(11) == 0 ? state_with(block_state(BlockId::SCULK_SHRIEKER), P_CAN_SUMMON, 1) : static_cast<int>(block_state(BlockId::SCULK_SENSOR));
                if (fluid_of(l.at(p)) != 0) s = state_with(s, P_WATERLOGGED, 1);
                l.set(p, s);
            }
            return imax(0, c.charge - COST);
        }
        if (r.next_int(MORE_DECAY) != 0) return c.charge;
        if (close) return c.charge - 1;
        float far = static_cast<float>(sqrt(distance_sq(c.p, o))) - NEAR;
        far = far * far / ((24 - NEAR) * (24 - NEAR));
        return c.charge - imax(1, static_cast<int>(c.charge * (far < 1.0f ? far : 1.0f) * 0.5f));
    }
    MCCUDA_HD bool open(Pos p, int d) { return !sturdy(l, go(p, d), opposite(d)); }
    MCCUDA_HD_FN bool step(Pos p, Pos& to) {
        Pos all[18], best = p;
        int n = 0;
        for (int z = -1; z <= 1; z++) for (int y = -1; y <= 1; y++) for (int x = -1; x <= 1; x++) if ((x == 0 || y == 0 || z == 0) && (x || y || z)) all[n++] = {x, y, z};
        r.shuffle(all, 18);
        for (int i = 0; i < 18; i++) {
            Pos v = all[i], q = off(p, v.x, v.y, v.z);
            if ((o.x - q.x) * (o.x - q.x) + (o.z - q.z) * (o.z - q.z) > 144) continue;
            int s = l.at(q);
            if (!sculk_kind(s)) continue;
            if (iabs(v.x) + iabs(v.y) + iabs(v.z) != 1) {
                int dx = v.x < 0 ? WEST : EAST, dy = v.y < 0 ? DOWN : UP, dz = v.z < 0 ? NORTH : SOUTH;
                if (!(v.x == 0 ? open(p, dy) || open(p, dz) : v.y == 0 ? open(p, dx) || open(p, dz) : open(p, dx) || open(p, dy))) continue;
            }
            best = q;
            bool rests = false;
            if (state_block(s) == BlockId::SCULK_VEIN) for (int d = 0; d < 6 && !rests; d++) rests = state_get(s, side_prop(d)) == 1 && l.in(go(q, d), TAG_SCULK_REPLACEABLE);
            if (rests) break;
        }
        to = best;
        return !(best == p);
    }
    MCCUDA_HD_FN void update(SculkCharge& c, bool veins) {
        if (c.charge <= 0) return;
        if (c.wait > 0) { c.wait--; return; }
        int s = l.at(c.p), kind = sculk_kind(s);
        if (veins && spread(s, c.p, c.faces) && kind != 1) { s = l.at(c.p); kind = sculk_kind(s); }
        c.charge = use(c, kind, veins);
        if (c.charge <= 0) { discharged(kind ? s : AIR_STATE, c.p); return; }
        Pos to;
        bool moved = step(c.p, to);
        discharged(kind ? s : AIR_STATE, c.p);
        if (!moved) { c.charge = 0; return; }
        c.p = to;
        s = l.at(to);
        if (sculk_kind(s)) {
            c.faces = 0;
            if (state_block(s) == BlockId::SCULK_VEIN) for (int d = 0; d < 6; d++) c.faces |= (state_get(s, side_prop(d)) == 1) << d;
        }
        c.decay = kind == 0 ? imax(c.decay - 1, 0) : 1;
        c.wait = 1;
    }
};
MCCUDA_HD_FN bool place_sculk_patch(FeatureLevel& l, FeatureRandom& r, Pos o, int charges, int amount, int attempts, int growth, int spreads) {
    int here = l.at(o);
    if (!sculk_kind(here)) {
        if (!state_is(here, IS_AIR) && !water_source(here)) return false;
        bool any = false;
        for (int d = 0; d < 6; d++) any |= l.is(go(o, d), IS_FULL_CUBE);
        if (!any) return false;
    }
    Sculk k{l, r, o};
    SculkCharge list[32];
    for (int round = 0; round < spreads + growth; round++) {
        int n = 0;
        for (int i = 0; i < charges && n < 32; i++) list[n++] = {o, amount, 0, 1, -1};
        for (int i = 0; i < attempts; i++) {
            int left = 0;
            for (int j = 0; j < n; j++) { k.update(list[j], round < spreads); if (list[j].charge > 0) list[left++] = list[j]; }
            n = left;
        }
    }
    return true;
}

// ---------------------------------------------------------------------------------------------------- patches

struct VegetationPatch { int replaceable, ground; bool ceiling; int depth; float extra_bottom; int range; float vegetation; int radius; float extra_edge; bool wet; };

template <typename F> MCCUDA_HD_FN bool place_vegetation_patch(FeatureLevel& l, FeatureRandom& r, Pos o, const VegetationPatch& c, F&& plant) {
    int rx = number(c.radius, r) + 1, rz = number(c.radius, r) + 1;
    int in = c.ceiling ? UP : DOWN, out = opposite(in);
    auto& found = l.work->patch;
    found.clear();
    for (int dx = -rx; dx <= rx; dx++) for (int dz = -rz; dz <= rz; dz++) {
        bool ex = dx == -rx || dx == rx, ez = dz == -rz || dz == rz;
        if ((ex && ez) || ((ex || ez) && (c.extra_edge == 0.0f || r.next_float() > c.extra_edge))) continue;
        Pos p = off(o, dx, 0, dz);
        for (int i = 0; l.air(p) && i < c.range; i++) p = go(p, in);
        for (int i = 0; !l.air(p) && i < c.range; i++) p = go(p, out);
        Pos under = go(p, in);
        if (!l.air(p) || !sturdy(l, under, out)) continue;
        int depth = number(c.depth, r);
        if (c.extra_bottom > 0.0f && r.next_float() < c.extra_bottom) depth++;
        Pos ground = under;
        bool put = true;
        for (int i = 0; i < depth; i++) {
            int s = provide(c.ground, l, r, under), old = l.at(under);
            if (state_block(s) == state_block(old)) continue;
            if (!block_in(c.replaceable, state_block(old))) { put = i != 0; break; }
            l.set(under, s);
            under = go(under, in);
        }
        if (put && !found.add(ground)) l.work->overflows += found.count >= PATCH;
    }
    auto* spots = &found;
    if (c.wet) {
        auto& wet = l.work->wet;
        wet.clear();
        found.each([&](Pos p) {
            for (int i = 0; i < 4; i++) { int d = side_of(i); if (!sturdy(l, go(p, d), opposite(d))) return; }
            if (sturdy(l, below(p), UP)) wet.add(p);
        });
        wet.each([&](Pos p) { l.set(p, block_state(BlockId::WATER)); });
        spots = &wet;
    }
    spots->each([&](Pos p) {
        if (!(c.vegetation > 0.0f && r.next_float() < c.vegetation)) return;
        if (!plant(go(c.wet ? below(p) : p, out)) || !c.wet) return;
        int s = l.at(p);
        if (state_get(s, P_WATERLOGGED) == 0) l.set(p, state_with(s, P_WATERLOGGED, 1));
    });
    return spots->count > 0;
}

struct RootSystem { int space, test_distance, deviation, radius, replaceable, root, tries, height, hang_radius, hang_span, hanging, hang_tries, water, allowed; };

template <typename F> MCCUDA_HD_FN bool place_root_system(FeatureLevel& l, FeatureRandom& r, Pos o, const RootSystem& c, F&& tree) {
    if (!l.air(o)) return false;
    Pos p = o;
    for (int y = 0; y < c.height; y++) {
        p.y++;
        if (l.top(WORLD_SURFACE, p.x, p.z) < p.y) return true;
        if (!test(c.allowed, l, p)) continue;
        bool room = true;
        for (int i = 1; i <= c.space && room; i++) { int s = l.at(off(p, 0, i, 0)); room = state_is(s, IS_AIR) || (i + 1 <= c.water && state_is(s, IS_WET)); }
        if (c.test_distance > 0) for (int i = 0; i < 4 && room; i++) { Pos q = go(p, side_of(i), c.test_distance); room = !l.air(off(q, 0, -c.deviation, 0)) && l.air(off(q, 0, c.deviation, 0)); }
        if (!room) continue;
        if (l.is(below(p), IS_MOLTEN) || !l.is(below(p), IS_SOLID)) return true;
        if (!tree(p)) continue;
        for (int h = o.y; h < o.y + y; h++) for (int i = 0; i < c.tries; i++) {
            Pos q{o.x + minus(r, c.radius), h, 0};
            q.z = o.z + minus(r, c.radius);
            if (l.in(q, c.replaceable)) l.set(q, provide(c.root, l, r, q));
        }
        for (int i = 0; i < c.hang_tries; i++) {
            Pos q = o;
            q.x += minus(r, c.hang_radius); q.y += minus(r, c.hang_span); q.z += minus(r, c.hang_radius);
            if (!l.air(q)) continue;
            int s = provide(c.hanging, l, r, q);
            if (can_survive(l, s, q) && sturdy(l, above(q), DOWN)) l.set(q, s);
        }
        return true;
    }
    return true;
}

template <typename F> MCCUDA_HD_FN bool place_single_block_pillar(FeatureLevel& l, FeatureRandom& r, Pos p, int what, int replace, int d, float again, F&& cap) {
    while (test(replace, l, p) && r.next_float() < again && !l.outside(p.y)) { l.set(p, provide(what, l, r, p)); p = go(p, d); }
    cap(go(p, opposite(d)));
    return true;
}

MCCUDA_HD_FN bool place_projected_random_patchy_square(FeatureLevel& l, FeatureRandom& r, Pos o, int what, int through, int size, int most) {
    int bound = size * size + 1;
    for (int dx = -size; dx <= size; dx++) for (int dz = -size; dz <= size; dz++) {
        if (!(r.next_int(bound) < bound - iabs(dx) * iabs(dz))) continue;
        Pos p = off(o, dx, 0, dz);
        for (int drop = most; test(through, l, below(p));) { p.y--; if (--drop <= 0) break; }
        int s = maybe(what, l, r, p);
        if (s != NO_STATE) l.set(p, s);
    }
    return true;
}

template <typename A, typename H, typename V>
MCCUDA_HD_FN bool place_random_neighbor_spread(FeatureLevel& l, FeatureRandom& r, Pos o, int what, int neighbours, int replace, A&& attempts, H&& far, V&& high) {
    l.set(o, provide(what, l, r, o));
    for (int i = attempts(); i > 0; i--) {
        Pos p = o;
        p.x += far(); p.y += high(); p.z += far();
        if (!test(replace, l, p)) continue;
        int n = 0;
        for (int d = 0; d < 6 && n < 2; d++) n += l.in(go(p, d), neighbours);
        if (n == 1) l.set(p, provide(what, l, r, p));
    }
    return true;
}

MCCUDA_HD_FN bool place_bamboo(FeatureLevel& l, FeatureRandom& r, Pos o, float podzol) {
    if (!l.air(o)) return false;
    int trunk = state_with(block_state(BlockId::BAMBOO), P_AGE, 1);
    if (!can_survive(l, block_state(BlockId::BAMBOO), o)) return true;
    int height = r.next_int(12) + 5;
    if (r.next_float() < podzol) {
        int n = r.next_int(4) + 1;
        for (int x = -n; x <= n; x++) for (int z = -n; z <= n; z++) {
            if (x * x + z * z > n * n) continue;
            Pos p{o.x + x, l.top(WORLD_SURFACE, o.x + x, o.z + z) - 1, o.z + z};
            if (l.in(p, TAG_BENEATH_BAMBOO_PODZOL_REPLACEABLE)) l.set(p, block_state(BlockId::PODZOL));
        }
    }
    Pos p = o;
    for (int i = 0; i < height && l.air(p); i++) { l.set(p, trunk); p.y++; }
    if (p.y - o.y >= 3) {
        int large = state_with(trunk, P_LEAVES, PropValue::LEAVES_LARGE);
        l.set(p, state_with(large, P_STAGE, 1));
        l.set(off(p, 0, -1, 0), large);
        l.set(off(p, 0, -2, 0), state_with(trunk, P_LEAVES, PropValue::LEAVES_SMALL));
    }
    return true;
}

// ---------------------------------------------------------------------------------------------------- rocks, ice and holes

MCCUDA_HD_FN bool place_lake(FeatureLevel& l, FeatureRandom& r, Pos o, int fluid_id, int barrier_id, int can_place, int can_fill, int can_wall) {
    if (o.y <= l.low + 4) return false;
    o = off(o, -8, -4, -8);
    uint8_t grid[16 * 16] = {};             // a bit for each height
    for (int i = r.next_int(4) + 4; i > 0; i--) {
        double xr = r.next_double() * 6.0 + 3.0, yr = r.next_double() * 4.0 + 2.0, zr = r.next_double() * 6.0 + 3.0;
        double xp = r.next_double() * (16.0 - xr - 2.0) + 1.0 + xr / 2.0, yp = r.next_double() * (8.0 - yr - 4.0) + 2.0 + yr / 2.0;
        double zp = r.next_double() * (16.0 - zr - 2.0) + 1.0 + zr / 2.0;
        for (int x = 1; x < 15; x++) for (int z = 1; z < 15; z++) for (int y = 1; y < 7; y++) {
            double a = (x - xp) / (xr / 2.0), b = (y - yp) / (yr / 2.0), c = (z - zp) / (zr / 2.0);
            if (a * a + b * b + c * c < 1.0) grid[x * 16 + z] |= static_cast<uint8_t>(1 << y);
        }
    }
    auto hole = [&](int x, int y, int z) { return x >= 0 && z >= 0 && y >= 0 && x < 16 && z < 16 && y < 8 && (grid[x * 16 + z] >> y & 1); };
    auto edge = [&](int x, int y, int z) {
        return !hole(x, y, z) && (hole(x + 1, y, z) || hole(x - 1, y, z) || hole(x, y, z + 1) || hole(x, y, z - 1) || hole(x, y + 1, z) || hole(x, y - 1, z));
    };
    int fluid = provide(fluid_id, l, r, o);
    for (int x = 0; x < 16; x++) for (int z = 0; z < 16; z++) for (int y = 0; y < 8; y++) {
        if (!edge(x, y, z)) continue;
        Pos p = off(o, x, y, z);
        int s = l.at(p);
        if ((y >= 4 && state_is(s, IS_LIQUID)) || (y < 4 && !state_is(s, IS_SOLID) && s != fluid) || !test(can_place, l, p)) return false;
    }
    for (int x = 0; x < 16; x++) for (int z = 0; z < 16; z++) for (int y = 0; y < 8; y++)
        if (hole(x, y, z) && test(can_fill, l, off(o, x, y, z))) l.set(off(o, x, y, z), y >= 4 ? block_state(BlockId::CAVE_AIR) : fluid);
    int barrier = provide(barrier_id, l, r, o);
    if (!state_is(barrier, IS_AIR))
        for (int x = 0; x < 16; x++) for (int z = 0; z < 16; z++) for (int y = 0; y < 8; y++) {
            if (!edge(x, y, z) || (y >= 4 && r.next_int(2) == 0)) continue;
            Pos p = off(o, x, y, z);
            if (l.is(p, IS_SOLID) && test(can_wall, l, p)) l.set(p, barrier);
        }
    if (state_is(fluid, IS_WET))
        for (int x = 0; x < 16; x++) for (int z = 0; z < 16; z++) {
            Pos p = off(o, x, 4, z);
            if (freezes(l, p, l.biome(p)) && test(can_fill, l, p)) l.set(p, block_state(BlockId::ICE));
        }
    return true;
}

// A chest with its back to the only solid block beside it
MCCUDA_HD_FN int chest_state(const FeatureLevel& l, Pos p, int s) {
    int wall = -1;
    for (int i = 0; i < 4; i++) {
        int n = l.at(go(p, side_of(i)));
        if (state_block(n) == BlockId::CHEST) return s;
        if (!state_is(n, IS_SOLID_RENDER)) continue;
        if (wall >= 0) { wall = -1; break; }
        wall = side_of(i);
    }
    if (wall >= 0) return state_with(s, P_FACING, opposite(wall));
    int d = state_get(s, P_FACING);
    if (l.is(go(p, d), IS_SOLID_RENDER)) d = opposite(d);
    if (l.is(go(p, d), IS_SOLID_RENDER)) d = clockwise(d);
    if (l.is(go(p, d), IS_SOLID_RENDER)) d = opposite(d);
    return state_with(s, P_FACING, d);
}

MCCUDA_HD_FN bool place_monster_room(FeatureLevel& l, FeatureRandom& r, Pos o) {
    int xr = r.next_int(2) + 2, zr = r.next_int(2) + 2, holes = 0;
    int ax = -xr - 1, bx = xr + 1, az = -zr - 1, bz = zr + 1, air = block_state(BlockId::CAVE_AIR);
    for (int x = ax; x <= bx; x++) for (int y = -1; y <= 4; y++) for (int z = az; z <= bz; z++) {
        Pos p = off(o, x, y, z);
        if ((y == -1 || y == 4) && !l.is(p, IS_SOLID)) return false;
        if ((x == ax || x == bx || z == az || z == bz) && y == 0 && l.air(p) && l.air(above(p))) holes++;
    }
    if (holes < 1 || holes > 5) return false;
    for (int x = ax; x <= bx; x++) for (int y = 3; y >= -1; y--) for (int z = az; z <= bz; z++) {
        Pos p = off(o, x, y, z);
        int s = l.at(p);
        if (x == ax || y == -1 || z == az || x == bx || z == bz) {
            if (p.y >= l.low && !l.is(below(p), IS_SOLID)) l.set(p, air);
            else if (state_is(s, IS_SOLID) && state_block(s) != BlockId::CHEST)
                replace_unless(l, p, block_state(y == -1 && r.next_int(4) != 0 ? BlockId::MOSSY_COBBLESTONE : BlockId::COBBLESTONE), TAG_FEATURES_CANNOT_REPLACE);
        } else if (state_block(s) != BlockId::CHEST && state_block(s) != BlockId::SPAWNER) replace_unless(l, p, air, TAG_FEATURES_CANNOT_REPLACE);
    }
    for (int c = 0; c < 2; c++) for (int i = 0; i < 3; i++) {
        Pos p = o;
        p.x += r.next_int(xr * 2 + 1) - xr;
        p.z += r.next_int(zr * 2 + 1) - zr;
        if (!l.air(p)) continue;
        int walls = 0;
        for (int k = 0; k < 4; k++) walls += l.is(go(p, side_of(k)), IS_SOLID);
        if (walls != 1) continue;
        replace_unless(l, p, chest_state(l, p, block_state(BlockId::CHEST)), TAG_FEATURES_CANNOT_REPLACE);
        r.next_long();                      // of the loot
        break;
    }
    replace_unless(l, o, block_state(BlockId::SPAWNER), TAG_FEATURES_CANNOT_REPLACE);
    r.next_int(4);                          // of the mob
    return true;
}

MCCUDA_HD_FN bool place_spike(FeatureLevel& l, FeatureRandom& r, Pos o, int state, int on, int replace) {
    while (l.air(o) && o.y > l.low + 2) o.y--;
    if (!test(on, l, o)) return false;
    o.y += r.next_int(4);
    int height = r.next_int(4) + 7, width = height / 4 + r.next_int(2);
    if (width > 1 && r.next_int(60) == 0) o.y += 10 + r.next_int(30);
    auto put = [&](Pos p) { if (l.air(p) || test(replace, l, p)) l.set(p, state); };
    for (int y = 0; y < height; y++) {
        float scale = (1.0f - static_cast<float>(y) / height) * width;
        int n = ceil_i(scale);
        for (int x = -n; x <= n; x++) for (int z = -n; z <= n; z++) {
            float dx = iabs(x) - 0.25f, dz = iabs(z) - 0.25f;
            if ((x != 0 || z != 0) && dx * dx + dz * dz > scale * scale) continue;
            if ((x == -n || x == n || z == -n || z == n) && r.next_float() > 0.75f) continue;
            put(off(o, x, y, z));
            if (y != 0 && n > 1) put(off(o, x, -y, z));
        }
    }
    int pillar = clamp_i(width - 1, 0, 1);
    for (int x = -pillar; x <= pillar; x++) for (int z = -pillar; z <= pillar; z++) {
        Pos p = off(o, x, -1, z);
        int run = 50;
        if (iabs(x) == 1 && iabs(z) == 1) run = r.next_int(5);
        while (p.y > 50) {
            if (!l.air(p) && !test(replace, l, p) && l.at(p) != state) break;
            l.set(p, state);
            p.y--;
            if (--run <= 0) { p.y -= r.next_int(5) + 1; run = r.next_int(5); }
        }
    }
    return true;
}

MCCUDA_HD_FN bool place_block_blob(FeatureLevel& l, FeatureRandom& r, Pos o, int state, int on) {
    while (o.y > l.low + 3 && !test(on, l, below(o))) o.y--;
    if (o.y <= l.low + 3) return false;
    for (int c = 0; c < 3; c++) {
        int xr = r.next_int(2), yr = r.next_int(2), zr = r.next_int(2);
        float tr = (xr + yr + zr) * 0.333f + 0.5f;
        for (int z = -zr; z <= zr; z++) for (int y = -yr; y <= yr; y++) for (int x = -xr; x <= xr; x++) if (x * x + y * y + z * z <= tr * tr) l.set(off(o, x, y, z), state);
        o.x += -1 + r.next_int(2); o.y -= r.next_int(2); o.z += -1 + r.next_int(2);
    }
    return true;
}

MCCUDA_HD_FN bool place_netherrack_replace_blobs(FeatureLevel& l, FeatureRandom& r, Pos o, int target, int state, int radius) {
    o.y = clamp_i(o.y, l.low + 1, l.top_y());
    while (o.y > l.low + 1 && l.block(o) != target) o.y--;
    if (o.y <= l.low + 1) return false;
    int rx = number(radius, r), ry = number(radius, r), rz = number(radius, r), most = imax(rx, imax(ry, rz));
    bool any = false;
    by_distance(o, rx, ry, rz, [&](Pos p) {
        if (distance_manhattan(p, o) > most) return false;
        if (l.block(p) == target) { l.set(p, state); any = true; }
        return true;
    });
    return any;
}

MCCUDA_HD_FN bool delta_clear(const FeatureLevel& l, Pos p, int contents) {
    int b = l.block(p);
    if (b == contents || b == BlockId::BEDROCK || b == BlockId::NETHER_BRICKS || b == BlockId::NETHER_BRICK_FENCE || b == BlockId::NETHER_BRICK_STAIRS
        || b == BlockId::NETHER_WART || b == BlockId::CHEST || b == BlockId::SPAWNER) return false;
    for (int d = 0; d < 6; d++) if (l.air(go(p, d)) != (d == UP)) return false;
    return true;
}
MCCUDA_HD_FN bool place_delta_feature(FeatureLevel& l, FeatureRandom& r, Pos o, int contents, int rim, int size, int rim_size) {
    bool any = false, has = r.next_double() < 0.9;
    int ex = has ? number(rim_size, r) : 0, ez = has ? number(rim_size, r) : 0;
    has = has && ex != 0 && ez != 0;
    int rx = number(size, r), rz = number(size, r), most = imax(rx, rz);
    by_distance(o, rx, 0, rz, [&](Pos p) {
        if (distance_manhattan(p, o) > most) return false;
        if (!delta_clear(l, p, state_block(contents))) return true;
        if (has) { any = true; l.set(p, rim); }
        Pos q = off(p, ex, 0, ez);
        if (delta_clear(l, q, state_block(contents))) { any = true; l.set(q, contents); }
        return true;
    });
    return any;
}

struct Columns { int what, through, replace, not_on, cluster, count, reach, height; };
MCCUDA_HD_FN bool place_stepped_column_cluster(FeatureLevel& l, FeatureRandom& r, Pos o, const Columns& c) {
    auto stands = [&](Pos p) { return test(c.replace, l, p) && !l.air(below(p)) && !l.in(below(p), c.not_on); };
    if (!stands(o)) return false;
    int height = number(c.height, r), cluster = imin(height, number(c.cluster, r)), count = number(c.count, r);
    bool any = false;
    for (int i = 0; i < count; i++) {
        Pos q = o;
        q.x += r.next_int(2 * cluster + 1) - cluster;
        r.next_int(1);
        q.z += r.next_int(2 * cluster + 1) - cluster;
        int tall = height - distance_manhattan(q, o);
        if (tall < 0) continue;
        int reach = number(c.reach, r);
        for (int z = -reach; z <= reach; z++) for (int x = -reach; x <= reach; x++) {
            Pos p = off(q, x, 0, z);
            int limit = iabs(x) + iabs(z), left = limit;
            bool found = false;
            if (test(c.replace, l, p)) {
                while (p.y > l.low + 1 && left > 0) { left--; if (stands(p)) { found = true; break; } p.y--; }
            } else {
                while (p.y <= l.top_y() && left > 0) {
                    left--;
                    if (l.in(p, c.not_on)) break;
                    if (l.air(p)) { found = true; break; }
                    p.y++;
                }
            }
            if (!found) continue;
            for (int n = tall - limit / 2; n >= 0; n--, p.y++) {
                if (test(c.replace, l, p)) { l.set(p, provide(c.what, l, r, p)); any = true; }
                else if (!test(c.through, l, p)) break;
            }
        }
    }
    return any;
}

MCCUDA_HD_FN bool place_underwater_magma(FeatureLevel& l, FeatureRandom& r, Pos o, int range, int radius, float chance) {
    if (l.block(o) != BlockId::WATER) return false;
    for (int i = 1; i < range && l.block(o) == BlockId::WATER; i++) o.y--;
    if (l.block(o) == BlockId::WATER) return false;
    bool any = false;
    for (int z = -radius; z <= radius; z++) for (int y = -radius; y <= radius; y++) for (int x = -radius; x <= radius; x++) {
        if (!(r.next_float() < chance)) continue;
        Pos p = off(o, x, y, z);
        if (air_or_water(l.at(p)) || !l.is(below(p), FACE_HIDES + UP)) continue;
        bool shut = true;
        for (int i = 0; i < 4 && shut; i++) { int d = side_of(i); shut = l.is(go(p, d), FACE_HIDES + opposite(d)); }
        if (shut) { l.set(p, block_state(BlockId::MAGMA_BLOCK)); any = true; }
    }
    return any;
}

MCCUDA_HD_FN bool place_blue_ice(FeatureLevel& l, FeatureRandom& r, Pos o) {
    if (o.y > l.sea - 1 || (l.block(o) != BlockId::WATER && l.block(below(o)) != BlockId::WATER)) return false;
    bool packed = false;
    for (int d = 1; d < 6; d++) packed |= l.block(go(o, d)) == BlockId::PACKED_ICE;
    if (!packed) return false;
    l.set(o, block_state(BlockId::BLUE_ICE));
    for (int i = 0; i < 200; i++) {
        int y = r.next_int(5);
        y -= r.next_int(6);
        int n = y < 2 ? 3 + y / 2 : 3;
        if (n < 1) continue;
        int x = minus(r, n), z = minus(r, n);
        Pos p = off(o, x, y, z);
        int b = l.block(p);
        if (!l.air(p) && b != BlockId::WATER && b != BlockId::PACKED_ICE && b != BlockId::ICE) continue;
        for (int d = 0; d < 6; d++) if (l.block(go(p, d)) == BlockId::BLUE_ICE) { l.set(p, block_state(BlockId::BLUE_ICE)); break; }
    }
    return true;
}

// ---------------------------------------------------------------------------------------------------- icebergs

struct Iceberg {
    FeatureLevel& l; FeatureRandom& r; Pos o; int state;
    MCCUDA_HD static double sq(double v) { return v * v; }
    MCCUDA_HD static bool ice(int b) { return b == BlockId::PACKED_ICE || b == BlockId::SNOW_BLOCK || b == BlockId::BLUE_ICE; }
    MCCUDA_HD int round_radius(int y, int height, int width) {
        float k = 3.5f - r.next_float();
        float scale = (1.0f - static_cast<float>(sq(y)) / (height * k)) * width;
        if (height > 15 + r.next_int(5)) {
            int h = y < 3 + r.next_int(6) ? y / 2 : y;
            scale = (1.0f - h / (height * k * 0.4f)) * width;
        }
        return ceil_i(scale / 2.0f);
    }
    MCCUDA_HD int steep_radius(int y, int height, int width) {
        float k = 1.0f + r.next_float() / 2.0f, scale = (1.0f - y / (height * k)) * width;
        return ceil_i(scale / 2.0f);
    }
    MCCUDA_HD static double ellipse(int x, int z, int ox, int oz, int a, int c, double angle) {
        return sq(((x - ox) * cos(angle) - (z - oz) * sin(angle)) / a) + sq(((x - ox) * sin(angle) + (z - oz) * cos(angle)) / c) - 1.0;
    }
    MCCUDA_HD_FN void block(int height, int x, int y, int z, int radius, int a, bool oval, int ec, double angle, bool snow) {
        double d;
        if (oval) d = ellipse(x, z, 0, 0, a, y > 0 && height - y <= 3 ? ec - (4 - (height - y)) : ec, angle);
        else { float edge = 10.0f * clamp_f(r.next_float(), 0.2f, 0.8f) / radius; d = edge + sq(x) + sq(z) - sq(radius); }
        if (!(d < 0.0)) return;
        double compare = oval ? -0.5 : -6 - r.next_int(3);
        if (d > compare && r.next_double() > 0.9) return;
        Pos p = off(o, x, y, z);
        int b = l.block(p), left = height - y;
        if (!l.air(p) && b != BlockId::SNOW_BLOCK && b != BlockId::ICE && b != BlockId::WATER) return;
        bool some = !oval || r.next_double() > 0.05;
        int divisor = oval ? 3 : 2;
        bool white = snow && b != BlockId::WATER && left <= r.next_int(imax(1, height / divisor)) + height * 0.6 && some;
        l.set(p, white ? static_cast<int>(block_state(BlockId::SNOW_BLOCK)) : state);
    }
    MCCUDA_HD_FN void carve(int radius, int y, bool under, double angle, int ox, int oz, int ea, int ec) {
        int a = radius + 1 + ea / 3, c = imin(radius - 3, 3) + ec / 2 - 1;
        for (int x = -a; x < a; x++) for (int z = -a; z < a; z++) {
            if (!(ellipse(x, z, ox, oz, a, c, angle) < 0.0)) continue;
            Pos p = off(o, x, y, z);
            if (!ice(l.block(p))) continue;
            l.set(p, under ? static_cast<int>(block_state(BlockId::WATER)) : AIR_STATE);
            if (!under && l.block(above(p)) == BlockId::SNOW) l.set(above(p), AIR_STATE);
        }
    }
    MCCUDA_HD_FN void place() {
        constexpr double PI = 3.141592653589793;
        o.y = l.sea;
        bool snow = r.next_double() > 0.7;
        double angle = r.next_double() * 2.0 * PI;
        int ea = 11 - r.next_int(5), ec = 3 + r.next_int(3);
        bool oval = r.next_double() > 0.7;
        int over = oval ? r.next_int(6) + 6 : r.next_int(15) + 3;
        if (!oval && r.next_double() > 0.9) over += r.next_int(19) + 7;
        int under = imin(over + r.next_int(11), 18), width = over + r.next_int(7);
        width = imin(width - r.next_int(5), 11);
        int a = oval ? ea : 11;
        for (int x = -a; x < a; x++) for (int z = -a; z < a; z++) for (int y = 0; y < over; y++) {
            int radius = oval ? ceil_i((1.0f - static_cast<float>(sq(y)) / (over * 1.0f)) * width / 2.0f) : round_radius(y, over, width);
            if (oval || x < radius) block(over, x, y, z, radius, a, oval, ec, angle, snow);
        }
        int s = oval ? ea : width / 2;
        for (int x = -s; x <= s; x++) for (int z = -s; z <= s; z++) for (int y = 0; y <= over; y++) {
            Pos p = off(o, x, y, z);
            int b = l.block(p);
            if (!ice(b) && b != BlockId::SNOW) continue;
            if (l.air(below(p))) { l.set(p, AIR_STATE); l.set(above(p), AIR_STATE); continue; }
            if (!ice(b)) continue;
            int bare = 0;
            for (int i = 0; i < 4; i++) bare += !ice(l.block(go(p, side_of(i))));
            if (bare >= 3) l.set(p, AIR_STATE);
        }
        for (int x = -a; x < a; x++) for (int z = -a; z < a; z++) for (int y = -1; y > -under; y--) {
            int na = oval ? ceil_i(a * (1.0f - static_cast<float>(sq(y)) / (under * 8.0f))) : a, radius = steep_radius(-y, under, width);
            if (x < radius) block(under, x, y, z, radius, na, oval, ec, angle, snow);
        }
        if (!(oval ? r.next_double() > 0.1 : r.next_double() > 0.7)) return;
        int sx = r.next_boolean() ? -1 : 1, sz = r.next_boolean() ? -1 : 1;
        int ox = r.next_int(imax(width / 2 - 2, 1));
        if (r.next_boolean()) ox = width / 2 + 1 - r.next_int(imax(width - width / 2 - 1, 1));
        int oz = r.next_int(imax(width / 2 - 2, 1));
        if (r.next_boolean()) oz = width / 2 + 1 - r.next_int(imax(width - width / 2 - 1, 1));
        if (oval) ox = oz = r.next_int(imax(ea - 5, 1));
        double cut = oval ? angle + PI / 2 : r.next_double() * 2.0 * PI;
        for (int y = 0; y < over - 3; y++) carve(round_radius(y, over, width), y, false, cut, sx * ox, sz * oz, ea, ec);
        for (int y = -1; y > -over + r.next_int(5); y--) carve(steep_radius(-y, over, width), y, true, cut, sx * ox, sz * oz, ea, ec);
    }
};
MCCUDA_HD_FN bool place_iceberg(FeatureLevel& l, FeatureRandom& r, Pos o, int state) { Iceberg{l, r, o, state}.place(); return true; }

// ---------------------------------------------------------------------------------------------------- geodes

struct Geode { int filling, inner, other_inner, middle, outer, cannot_replace, invalid; double fill, in, mid, out, crack_chance, crack_size; int crack_offset; double placements, alternate; bool needs_alternate;
               int wall, wall_high, points, offset, from, to; double noise; int most_invalid; const uint16_t* buds; int bud_count; };

MCCUDA_HD double inv_sqrt(double v) { return 1.0 / sqrt(v); }
MCCUDA_HD_FN bool place_geode(FeatureLevel& l, FeatureRandom& r, Pos o, const Geode& c) {
    Pos point[8], crack[3];
    int extra[8], n = number(c.points, r), bad = 0;
    const NormalNoiseState& noise = l.work->noises[0];
    double adjust = static_cast<double>(n) / c.wall_high;
    double air = 1.0 / sqrt(c.fill), innermost = 1.0 / sqrt(c.in + adjust), inner = 1.0 / sqrt(c.mid + adjust), outer = 1.0 / sqrt(c.out + adjust);
    double crack_size = 1.0 / sqrt(c.crack_size + r.next_double() / 2.0 + (n > 3 ? adjust : 0.0));
    bool cracked = r.next_float() < c.crack_chance;
    for (int i = 0; i < n; i++) {
        int x = number(c.wall, r), y = number(c.wall, r), z = number(c.wall, r);
        point[i] = off(o, x, y, z);
        if ((l.air(point[i]) || l.in(point[i], c.invalid)) && ++bad > c.most_invalid) return false;
        extra[i] = number(c.offset, r);
    }
    if (cracked) {
        int way = r.next_int(4), far = n * 2 + 1, x = way == 0 || way == 2 ? far : 0, z = way == 1 || way == 2 ? far : 0;
        crack[0] = off(o, x, 7, z); crack[1] = off(o, x, 5, z); crack[2] = off(o, x, 1, z);
    }
    Pos* bud = l.work->spots;
    int buds = 0;
    for (int z = c.from; z <= c.to; z++) for (int y = c.from; y <= c.to; y++) for (int x = c.from; x <= c.to; x++) {
        Pos p = off(o, x, y, z);
        double shift = noise.get(p.x, p.y, p.z) * c.noise, shell = 0.0;
        for (int i = 0; i < n; i++) shell += inv_sqrt(distance_sq(p, point[i]) + extra[i]) + shift;
        if (shell < outer) continue;
        if (shell >= air) { replace_unless(l, p, provide(c.filling, l, r, p), c.cannot_replace); continue; }
        double split = 0.0;
        if (cracked) for (int i = 0; i < 3; i++) split += inv_sqrt(distance_sq(p, crack[i]) + c.crack_offset) + shift;
        if (cracked && split >= crack_size) replace_unless(l, p, AIR_STATE, c.cannot_replace);
        else if (shell >= innermost) {
            bool other = r.next_float() < c.alternate;
            replace_unless(l, p, provide(other ? c.other_inner : c.inner, l, r, p), c.cannot_replace);
            if ((!c.needs_alternate || other) && r.next_float() < c.placements) { if (buds < LAYER_SPOTS) bud[buds++] = p; else l.work->overflows++; }
        } else replace_unless(l, p, provide(shell >= inner ? c.middle : c.outer, l, r, p), c.cannot_replace);
    }
    for (int i = 0; i < buds; i++) {
        int s = c.buds[r.next_int(c.bud_count)];
        for (int d = 0; d < 6; d++) {
            Pos p = go(bud[i], d);
            int old = l.at(p);
            s = state_with(state_with(s, P_FACING, d), P_WATERLOGGED, state_is(old, IS_SOURCE));
            if (state_is(old, IS_AIR) || (state_block(old) == BlockId::WATER && state_is(old, IS_FULL_FLUID))) { replace_unless(l, p, s, c.cannot_replace); break; }
        }
    }
    return true;
}

// ---------------------------------------------------------------------------------------------------- dripstone, icicles, sulfur

MCCUDA_HD bool speleothem_base(int s, int base, int replaceable) { return state_block(s) == base || block_in(replaceable, state_block(s)); }
MCCUDA_HD bool put_base(FeatureLevel& l, Pos p, int base, int replaceable) { if (!l.in(p, replaceable)) return false; l.set(p, block_state(base)); return true; }

MCCUDA_HD_FN void grow_speleothem(FeatureLevel& l, Pos p, int tip, int height, bool merged, int base, int pointed, int replaceable, bool attached) {
    if (!speleothem_base(l.at(go(p, opposite(tip))), base, replaceable)) return;
    for (int left = height; left > 0; left--) {
        int thick = left == 2 ? PropValue::THICKNESS_FRUSTUM : left == 1 ? (merged ? PropValue::THICKNESS_TIP_MERGE : PropValue::THICKNESS_TIP)
                  : left == height ? PropValue::THICKNESS_BASE : PropValue::THICKNESS_MIDDLE;
        int s = state_with(state_with(block_state(pointed), P_VERTICAL_DIRECTION, tip), P_THICKNESS, thick);
        if (attached && left == height) s = state_with(s, P_ATTACHED, 1);
        l.set(p, wetted(l, p, s));
        p = go(p, tip);
    }
}

MCCUDA_HD_FN bool place_speleothem(FeatureLevel& l, FeatureRandom& r, Pos o, int base, int pointed, int replaceable, float taller, float spread1, float spread2, float spread3) {
    bool up = speleothem_base(l.at(above(o)), base, replaceable), down = speleothem_base(l.at(below(o)), base, replaceable);
    if (!up && !down) return false;
    int tip = up && down ? (r.next_boolean() ? DOWN : UP) : up ? DOWN : UP;
    Pos root = go(o, opposite(tip));
    put_base(l, root, base, replaceable);
    for (int i = 0; i < 4; i++) {
        if (r.next_float() > spread1) continue;
        Pos p = go(root, side_of(i));
        put_base(l, p, base, replaceable);
        if (r.next_float() > spread2) continue;
        p = go(p, r.direction());
        put_base(l, p, base, replaceable);
        if (r.next_float() > spread3) continue;
        p = go(p, r.direction());
        put_base(l, p, base, replaceable);
    }
    int height = r.next_float() < taller && air_or_water(l.at(go(o, tip))) ? 2 : 1;
    grow_speleothem(l, o, tip, height, false, base, pointed, replaceable, false);
    return true;
}

// The heights of the first blocks above and below that are not of the column; NONE where the search ends too soon
constexpr int NONE = INT_MIN;
template <typename I, typename E> MCCUDA_HD bool scan_column(const FeatureLevel& l, Pos p, int range, I&& inside, E&& edge, int& ceiling, int& floor) {
    if (!inside(l.at(p))) return false;
    for (int d = UP; d >= DOWN; d--) {
        Pos q = p;
        for (int i = 1; i < range && inside(l.at(q)); i++) q = go(q, d);
        (d == UP ? ceiling : floor) = edge(l.at(q)) ? q.y : NONE;
    }
    return true;
}

struct SpeleothemCluster { int base, pointed, replaceable, range, height, radius, difference; int deviation, thick; float density_low, density_high;
                           float wet_mean, wet_deviation, wet_low, wet_high, far_chance; int edge, center; int mode; bool attached, in_water; };

MCCUDA_HD_FN bool place_speleothem_cluster(FeatureLevel& l, FeatureRandom& r, Pos o, const SpeleothemCluster& c) {
    if (!air_or_water(l.at(o))) return false;
    int tall = number(c.height, r);
    float wetness = c.wet_low == c.wet_high ? c.wet_low : clamped_normal(r, c.wet_mean, c.wet_deviation, c.wet_low, c.wet_high);
    float density = r.between_f(c.density_low, c.density_high);
    int rx = number(c.radius, r), rz = number(c.radius, r);
    auto room = [&](int s) { return state_is(s, IS_AIR) || (c.in_water && state_block(s) == BlockId::WATER); };
    auto shore = [&](Pos p) { return l.in(p, TAG_BASE_STONE_OVERWORLD) || l.is(p, IS_WET); };
    for (int dx = -rx; dx <= rx; dx++) for (int dz = -rz; dz <= rz; dz++) {
        double chance = clamped_map(imin(rx - iabs(dx), rz - iabs(dz)), 0.0f, static_cast<float>(c.edge), c.far_chance, 1.0f);
        chance = static_cast<float>(chance);
        int x = o.x + dx, z = o.z + dz, top, bottom;
        if (!scan_column(l, {x, o.y, z}, c.range, room, [](int s) { return !air_or_water(s); }, top, bottom)) continue;
        int most = c.mode != 0 && top != NONE && bottom != NONE ? imin(tall, top - bottom - 1) : tall;
        if (c.mode == 2) bottom = NONE;
        if (c.mode == 1) top = NONE;
        if (top == NONE && bottom == NONE) continue;
        bool pool = r.next_float() < wetness;
        if (pool && bottom != NONE) {
            Pos p{x, bottom, z};
            int b = l.block(p);
            bool can = b != BlockId::WATER && b != c.base && b != c.pointed && !l.is(above(p), IS_WET);
            for (int i = 0; i < 4 && can; i++) can = shore(go(p, side_of(i)));
            if (can && shore(below(p))) { bottom--; l.set(p, block_state(BlockId::WATER)); }
        }
        auto thicken = [&](Pos p, int d) { for (int n = number(c.thick, r); n > 0 && put_base(l, p, c.base, c.replaceable); n--) p = go(p, d); };
        auto height_of = [&](int limit) {
            if (r.next_float() > density) return 0;
            float mean = static_cast<float>(clamped_map(iabs(dx) + iabs(dz), 0.0, c.center, limit / 2.0, 0.0));
            return static_cast<int>(clamped_normal(r, mean, static_cast<float>(c.deviation), 0.0f, static_cast<float>(limit)));
        };
        bool want = r.next_double() < chance;
        int down = 0, up = 0;
        if (top != NONE && want && l.block({x, top, z}) != BlockId::LAVA) {
            thicken({x, top, z}, UP);
            down = height_of(c.mode == 0 && bottom != NONE ? imin(tall, top - bottom) : most);
        }
        want = r.next_double() < chance;
        if (bottom != NONE && want && l.block({x, bottom, z}) != BlockId::LAVA) {
            thicken({x, bottom, z}, DOWN);
            up = top != NONE ? imax(0, down + r.between(-c.difference, c.difference)) : height_of(most);
        }
        if (top != NONE && bottom != NONE && top - down <= bottom + up) {
            int a = imax(top - down, bottom + 1), b = imin(bottom + up, top - 1), meet = r.between(a, b + 1);
            down = top - meet;
            up = meet - 1 - bottom;
        }
        auto fits = [&](int y, int d, int want_height) { int n = 0; while (n < want_height && room(l.at({x, y + (d == UP ? n : -n), z}))) n++; return n; };
        if (top != NONE) down = fits(top - 1, DOWN, down);
        if (bottom != NONE) up = fits(bottom + 1, UP, up);
        bool merged = r.next_boolean() && down > 0 && up > 0 && top != NONE && bottom != NONE && down + up == top - bottom - 1;
        if (top != NONE) grow_speleothem(l, {x, top - 1, z}, DOWN, down, merged, c.base, c.pointed, c.replaceable, c.attached);
        if (bottom != NONE) grow_speleothem(l, {x, bottom + 1, z}, UP, up, merged, c.base, c.pointed, c.replaceable, c.attached);
    }
    return true;
}

struct LargeSpeleothem { int base, replaceable, range, radius_low, radius_high; float scale_low, scale_high, ratio, down_blunt_low, down_blunt_high, up_blunt_low, up_blunt_high, wind_low, wind_high; int wind_radius; float wind_blunt; };

MCCUDA_HD bool open_to(int s) { return state_is(s, IS_AIR) || state_block(s) == BlockId::WATER || state_block(s) == BlockId::LAVA; }
MCCUDA_HD_FN int speleothem_height(float from_center, int radius, double scale, double blunt) {
    double d = from_center < blunt ? blunt : from_center, x = d / radius * 0.384;
    double part1 = 0.75 * pow(x, 1.3333333333333333), part2 = pow(x, 0.6666666666666666), part3 = 0.3333333333333333 * log(x);
    double h = scale * (part1 - part2 - part3);
    if (!(h > 0.0)) h = 0.0;
    return static_cast<int>(h / 0.384 * radius);
}
MCCUDA_HD_FN bool place_large_speleothem(FeatureLevel& l, FeatureRandom& r, Pos o, const LargeSpeleothem& c) {
    int top, bottom;
    if (!scan_column(l, o, c.range, [](int s) { return air_or_water(s); }, [&](int s) { return speleothem_base(s, c.base, c.replaceable) || state_block(s) == BlockId::LAVA; }, top, bottom)) return false;
    if (top == NONE || bottom == NONE || top - bottom - 1 < 4) return false;
    int radius = r.between(c.radius_low, clamp_i(static_cast<int>((top - bottom - 1) * c.ratio), c.radius_low, c.radius_high));
    struct Half { Pos root; int radius; double blunt, scale; } half[2];
    half[0] = {{o.x, top - 1, o.z}, radius, 0, 0};
    half[0].blunt = r.between_f(c.down_blunt_low, c.down_blunt_high); half[0].scale = r.between_f(c.scale_low, c.scale_high);
    half[1] = {{o.x, bottom + 1, o.z}, radius, 0, 0};
    half[1].blunt = r.between_f(c.up_blunt_low, c.up_blunt_high); half[1].scale = r.between_f(c.scale_low, c.scale_high);
    bool windy = radius >= c.wind_radius && half[0].blunt >= c.wind_blunt && half[1].blunt >= c.wind_blunt;
    double wx = 0.0, wz = 0.0;
    int most = 16 - radius;
    if (windy) {
        float speed = r.between_f(c.wind_low, c.wind_high), way = r.between_f(0.0f, 3.1415927f);
        wx = game_cos(way) * speed; wz = game_sin(way) * speed;
    }
    auto blown = [&](Pos p) {
        if (!windy) return p;
        int dy = o.y - p.y;
        return off(p, clamp_i(floor_i(wx * dy), -most, most), 0, clamp_i(floor_i(wz * dy), -most, most));
    };
    auto buried = [&](Pos p, int n) {
        if (open_to(l.at(p))) return false;
        float step = 6.0f / n;
        for (float a = 0.0f; a < 6.2831855f; a += step) if (open_to(l.at(off(p, static_cast<int>(game_cos(a) * n), 0, static_cast<int>(game_sin(a) * n))))) return false;
        return true;
    };
    bool good[2];
    for (int k = 0; k < 2; k++) {
        Half& h = half[k];
        good[k] = false;
        bool lava = false;
        while (h.radius > 1 && !good[k] && !lava) {
            Pos p = h.root;
            int tries = imin(10, speleothem_height(0.0f, h.radius, h.scale, h.blunt));
            for (int i = 0; i < tries; i++) {
                if (l.block(p) == BlockId::LAVA) { lava = true; break; }
                if (buried(blown(p), h.radius)) { h.root = p; good[k] = true; break; }
                p.y += k ? -1 : 1;
            }
            if (!good[k]) h.radius /= 2;
        }
    }
    for (int k = 0; k < 2; k++) {
        if (!good[k]) continue;
        const Half& h = half[k];
        for (int dx = -h.radius; dx <= h.radius; dx++) for (int dz = -h.radius; dz <= h.radius; dz++) {
            float d = static_cast<float>(sqrt(static_cast<double>(static_cast<float>(dx * dx + dz * dz))));
            if (d > h.radius) continue;
            int height = speleothem_height(d, h.radius, h.scale, h.blunt);
            if (height <= 0) continue;
            if (r.next_float() < 0.2) height = static_cast<int>(height * r.between_f(0.8f, 1.0f));
            Pos p = off(h.root, dx, 0, dz);
            bool out = false;
            int limit = k ? l.top(WORLD_SURFACE_WG, p.x, p.z) : INT_MAX;
            for (int i = 0; i < height && p.y < limit; i++) {
                Pos q = blown(p);
                if (open_to(l.at(q))) { out = true; l.set(q, block_state(c.base)); }
                else if (out && l.in(q, TAG_BASE_STONE_OVERWORLD)) break;
                p.y += k ? 1 : -1;
            }
        }
    }
    return true;
}

// ---------------------------------------------------------------------------------------------------- corals

template <typename F> MCCUDA_HD_FN bool place_coral_tree(FeatureRandom& r, Pos p, F&& coral) {
    for (int i = r.next_int(3) + 1; i > 0; i--) { if (!coral(p)) return true; p.y++; }
    int n = r.next_int(3) + 2, dirs[4] = {NORTH, EAST, SOUTH, WEST};
    r.shuffle(dirs, 4);
    for (int k = 0; k < n; k++) {
        Pos q = go(p, dirs[k]);
        int height = r.next_int(5) + 2, segment = 0;
        for (int j = 0; j < height && coral(q); j++) {
            segment++;
            q.y++;
            if (j == 0 || (segment >= 2 && r.next_float() < 0.25f)) { q = go(q, dirs[k]); segment = 0; }
        }
    }
    return true;
}
template <typename F> MCCUDA_HD_FN bool place_coral_claw(FeatureRandom& r, Pos o, F&& coral) {
    if (!coral(o)) return false;
    int claw = r.side(), n = r.next_int(2) + 2, dirs[3] = {claw, clockwise(claw), counter_clockwise(claw)};
    r.shuffle(dirs, 3);
    for (int k = 0; k < n; k++) {
        int aside = r.next_int(2) + 1, in, way = claw;
        Pos p = go(o, dirs[k]);
        if (dirs[k] == claw) in = r.next_int(3) + 2;
        else { p.y++; way = r.next_int(2) == 0 ? dirs[k] : static_cast<int>(UP); in = r.next_int(3) + 3; }
        for (int i = 0; i < aside && coral(p); i++) p = go(p, way);
        p = go(p, opposite(way));
        p.y++;
        for (int i = 0; i < in; i++) {
            p = go(p, claw);
            if (!coral(p)) break;
            if (r.next_float() < 0.25f) p.y++;
        }
    }
    return true;
}

// ---------------------------------------------------------------------------------------------------- the End

MCCUDA_HD_FN bool place_end_island(FeatureLevel& l, FeatureRandom& r, Pos o) {
    float size = r.next_int(3) + 4.0f;
    for (int y = 0; size > 0.5f; y--) {
        for (int x = floor_i(-size); x <= ceil_i(size); x++) for (int z = floor_i(-size); z <= ceil_i(size); z++)
            if (x * x + z * z <= (size + 1.0f) * (size + 1.0f)) l.set(off(o, x, y, z), block_state(BlockId::END_STONE));
        size -= r.next_int(2) + 0.5f;
    }
    return true;
}

MCCUDA_HD_FN int chorus_state(const FeatureLevel& l, Pos p) {
    int s = block_state(BlockId::CHORUS_PLANT);
    for (int d = 0; d < 6; d++) {
        int b = l.block(go(p, d));
        s = state_with(s, side_prop(d), b == BlockId::CHORUS_PLANT || b == BlockId::CHORUS_FLOWER || (d == DOWN && block_in(TAG_SUPPORTS_CHORUS_PLANT, b)));
    }
    return s;
}
MCCUDA_HD bool alone(const FeatureLevel& l, Pos p, int but) { for (int i = 0; i < 4; i++) { int d = side_of(i); if (d != but && !l.air(go(p, d))) return false; } return true; }
MCCUDA_HD_FN bool place_chorus_plant(FeatureLevel& l, FeatureRandom& r, Pos o) {
    if (!l.air(o) || !l.in(below(o), TAG_SUPPORTS_CHORUS_PLANT)) return false;
    l.set(o, chorus_state(l, o));
    // A branch, and where to go on with the one it grew from
    struct Branch { Pos at; int height, stems; bool grew; } stack[6];
    int depth = 0;
    bool fresh = true;
    stack[0].at = o;
    while (depth >= 0) {
        Branch& b = stack[depth];
        if (fresh) {
            fresh = false;
            b.height = r.next_int(4) + 1 + (depth == 0);
            bool blocked = false;
            for (int i = 0; i < b.height && !blocked; i++) {
                Pos p = off(b.at, 0, i + 1, 0);
                if (!alone(l, p, -1)) { blocked = true; break; }
                l.set(p, chorus_state(l, p));
                l.set(below(p), chorus_state(l, below(p)));
            }
            if (blocked) { depth--; continue; }
            b.grew = false;
            b.stems = depth < 4 ? r.next_int(4) + (depth == 0) : 0;
        }
        if (b.stems <= 0) {
            if (!b.grew) l.set(off(b.at, 0, b.height, 0), state_with(block_state(BlockId::CHORUS_FLOWER), P_AGE, 5));
            depth--;
            continue;
        }
        b.stems--;
        int d = r.side();
        Pos p = go(off(b.at, 0, b.height, 0), d);
        if (iabs(p.x - o.x) >= 8 || iabs(p.z - o.z) >= 8 || !l.air(p) || !l.air(below(p)) || !alone(l, p, opposite(d))) continue;
        b.grew = true;
        l.set(p, chorus_state(l, p));
        Pos back = go(p, opposite(d));
        l.set(back, chorus_state(l, back));
        stack[++depth].at = p;
        fresh = true;
    }
    return true;
}

MCCUDA_HD_FN bool place_end_gateway(FeatureLevel& l, Pos o) {
    for (int z = -1; z <= 1; z++) for (int y = -2; y <= 2; y++) for (int x = -1; x <= 1; x++) {
        int b = BlockId::AIR;
        if (x == 0 && y == 0 && z == 0) b = BlockId::END_GATEWAY;
        else if (y != 0 && (iabs(y) == 2 ? x == 0 && z == 0 : x == 0 || z == 0)) b = BlockId::BEDROCK;
        l.set(off(o, x, y, z), block_state(b));
    }
    return true;
}
MCCUDA_HD_FN bool place_end_platform(FeatureLevel& l, Pos o) {
    for (int z = -2; z <= 2; z++) for (int x = -2; x <= 2; x++) for (int y = -1; y < 3; y++) {
        int b = y == -1 ? BlockId::OBSIDIAN : BlockId::AIR;
        if (l.block(off(o, x, y, z)) != b) l.set(off(o, x, y, z), block_state(b));
    }
    return true;
}

struct EndPillar { int x, z, radius, height; bool guarded; };
// The ten pillars of a seed, in the order the game goes through them
MCCUDA_HD_FN void end_pillars(uint64_t seed, EndPillar* out) {
    LegacyRandomSource a = LegacyRandomSource::from_seed(static_cast<int64_t>(seed));
    int64_t key = a.next_long() & 65535;
    LegacyRandomSource r = LegacyRandomSource::from_seed(key);
    int size[10];
    for (int i = 0; i < 10; i++) size[i] = i;
    for (int i = 10; i > 1; i--) { int k = r.next_int(i), v = size[i - 1]; size[i - 1] = size[k]; size[k] = v; }
    for (int i = 0; i < 10; i++) {
        double angle = 2.0 * (-3.141592653589793 + 3.141592653589793 / 10 * i);
        out[i] = {floor_i(42.0 * cos(angle)), floor_i(42.0 * sin(angle)), 2 + size[i] / 3, 76 + size[i] * 3, size[i] == 1 || size[i] == 2};
    }
}
MCCUDA_HD_FN bool place_end_spike(FeatureLevel& l, FeatureRandom& r, Pos o) {
    EndPillar all[10];
    end_pillars(static_cast<uint64_t>(l.t->seed), all);
    for (int i = 0; i < 10; i++) {
        const EndPillar& s = all[i];
        if (s.x >> 4 != o.x >> 4 || s.z >> 4 != o.z >> 4) continue;
        for (int z = -s.radius; z <= s.radius; z++) for (int y = l.low; y <= s.height + 10; y++) for (int x = -s.radius; x <= s.radius; x++) {
            if (x * x + z * z <= s.radius * s.radius + 1 && y < s.height) l.set({s.x + x, y, s.z + z}, block_state(BlockId::OBSIDIAN));
            else if (y > 65) l.set({s.x + x, y, s.z + z}, AIR_STATE);
        }
        if (s.guarded) for (int x = -2; x <= 2; x++) for (int z = -2; z <= 2; z++) for (int y = 0; y <= 3; y++) {
            bool lid = y == 3, ex = iabs(x) == 2 || lid, ez = iabs(z) == 2 || lid;
            if (!ex && !ez) continue;
            int b = block_state(BlockId::IRON_BARS);
            b = state_with(state_with(b, P_NORTH, ex && z != -2), P_SOUTH, ex && z != 2);
            b = state_with(state_with(b, P_WEST, ez && x != -2), P_EAST, ez && x != 2);
            l.set({s.x + x, s.height + y, s.z + z}, b);
        }
        r.next_float();                     // where its crystal looks
        l.set({s.x, s.height, s.z}, block_state(BlockId::BEDROCK));
        l.set({s.x, s.height + 1, s.z}, block_state(BlockId::FIRE));
    }
    return true;
}

} // namespace mccuda
