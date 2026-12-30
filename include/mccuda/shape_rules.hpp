#pragma once
// What a block becomes when the one on its side d changes: Block.updateShape of Minecraft 26.4.1 (the ticks it asks for are not here).
// Which rule a block follows comes from its class (shape_kind in generated/block_sets.hpp).
#include "mccuda/feature_kinds.hpp"

namespace mccuda {

MCCUDA_HD int other_part(int plant) {
    switch (plant) {
    case BlockId::KELP: return BlockId::KELP_PLANT;                     case BlockId::KELP_PLANT: return BlockId::KELP;
    case BlockId::TWISTING_VINES: return BlockId::TWISTING_VINES_PLANT; case BlockId::TWISTING_VINES_PLANT: return BlockId::TWISTING_VINES;
    case BlockId::WEEPING_VINES: return BlockId::WEEPING_VINES_PLANT;   case BlockId::WEEPING_VINES_PLANT: return BlockId::WEEPING_VINES;
    case BlockId::CAVE_VINES: return BlockId::CAVE_VINES_PLANT;         default: return BlockId::CAVE_VINES;
    }
}
MCCUDA_HD int grows_towards(int plant) { return plant == BlockId::KELP || plant == BlockId::KELP_PLANT || plant == BlockId::TWISTING_VINES || plant == BlockId::TWISTING_VINES_PLANT ? UP : DOWN; }

MCCUDA_HD bool speleothem_towards(int s, int d) { return block_in(TAG_SPELEOTHEMS, state_block(s)) && state_get(s, P_VERTICAL_DIRECTION) == d; }
MCCUDA_HD_FN int speleothem_thickness(const FeatureLevel& l, int block, Pos p, int tip, bool merge) {
    int front = l.at(go(p, tip)), thick = state_get(front, P_THICKNESS);
    if (speleothem_towards(front, opposite(tip)) && state_block(front) == block)
        return !merge && thick != PropValue::THICKNESS_TIP_MERGE ? PropValue::THICKNESS_TIP : PropValue::THICKNESS_TIP_MERGE;
    if (!speleothem_towards(front, tip)) return PropValue::THICKNESS_TIP;
    if (thick == PropValue::THICKNESS_TIP || thick == PropValue::THICKNESS_TIP_MERGE) return PropValue::THICKNESS_FRUSTUM;
    return speleothem_towards(l.at(go(p, opposite(tip))), tip) ? PropValue::THICKNESS_MIDDLE : PropValue::THICKNESS_BASE;
}

MCCUDA_HD_FN int fire_state(const FeatureLevel& l, Pos p) {
    int s = block_state(BlockId::FIRE), under = l.at(below(p));
    if (block_burns(state_block(under)) || state_is(under, FACE_STURDY + UP)) return s;
    for (int d = UP; d < 6; d++) s = state_with(s, side_prop(d), block_burns(l.block(go(p, d))));
    return s;
}

// Fences, panes and walls beside a block they never join, whatever its face
MCCUDA_HD bool never_joined(int block) {
    return block_is_leaves(block) || block == BlockId::BARRIER || block == BlockId::CARVED_PUMPKIN || block == BlockId::JACK_O_LANTERN || block == BlockId::MELON || block == BlockId::PUMPKIN
        || block_in(TAG_SHULKER_BOXES, block);
}
// n: the block on side d
MCCUDA_HD bool joins_face(int n, int d) { return state_is(n, FACE_STURDY + opposite(d)) && !never_joined(state_block(n)); }
MCCUDA_HD bool gate_across(int n, int d) { return block_is_fence_gate(state_block(n)) && axis_of(state_get(n, P_FACING)) != axis_of(d); }
MCCUDA_HD bool fence_joins(int fence, int n, int d) {
    int b = state_block(n);
    return joins_face(n, d) || gate_across(n, d) || (block_in(TAG_FENCES, b) && block_in(TAG_WOODEN_FENCES, b) == block_in(TAG_WOODEN_FENCES, fence));
}
MCCUDA_HD bool bars_join(int n, int d) { return joins_face(n, d) || block_is_bars(state_block(n)) || block_in(TAG_WALLS, state_block(n)); }
MCCUDA_HD bool wall_joins(int n, int d) { return bars_join(n, d) || gate_across(n, d); }

// up: the state above; joined: a bit for each side
MCCUDA_HD_FN int wall_state(int s, int up, int joined) {
    int v[6];
    for (int d = NORTH; d <= EAST; d++) {
        v[d] = !(joined >> d & 1) ? PropValue::EAST_NONE : state_joins(up, WALL_UNDER + d - 2) ? PropValue::EAST_TALL : PropValue::EAST_LOW;
        s = state_with(s, side_prop(d), v[d]);
    }
    bool n = v[NORTH] == PropValue::EAST_NONE, o = v[SOUTH] == PropValue::EAST_NONE, w = v[WEST] == PropValue::EAST_NONE, e = v[EAST] == PropValue::EAST_NONE, post;
    if (block_is_wall(state_block(up)) && state_get(up, P_UP) == 1) post = true;
    else if ((n && o && w && e) || n != o || w != e) post = true;
    else if ((v[NORTH] == PropValue::EAST_TALL && v[SOUTH] == PropValue::EAST_TALL) || (v[EAST] == PropValue::EAST_TALL && v[WEST] == PropValue::EAST_TALL)) post = false;
    else post = block_in(TAG_WALL_POST_OVERRIDE, state_block(up)) || state_joins(up, WALL_POST_UNDER);
    return state_with(s, P_UP, post);
}

MCCUDA_HD_FN int stairs_shape(const FeatureLevel& l, int s, Pos p) {
    int f = state_get(s, P_FACING), half = state_get(s, P_HALF);
    auto free = [&](int d) { int n = l.at(go(p, d)); return !block_is_stairs(state_block(n)) || state_get(n, P_FACING) != f || state_get(n, P_HALF) != half; };
    auto turned = [&](int n) { return block_is_stairs(state_block(n)) && state_get(n, P_HALF) == half && axis_of(state_get(n, P_FACING)) != axis_of(f); };
    int behind = l.at(go(p, f)), front = l.at(go(p, opposite(f)));
    if (turned(behind)) { int d = state_get(behind, P_FACING); if (free(opposite(d))) return d == counter_clockwise(f) ? PropValue::SHAPE_OUTER_LEFT : PropValue::SHAPE_OUTER_RIGHT; }
    if (turned(front)) { int d = state_get(front, P_FACING); if (free(d)) return d == counter_clockwise(f) ? PropValue::SHAPE_INNER_LEFT : PropValue::SHAPE_INNER_RIGHT; }
    return PropValue::SHAPE_STRAIGHT;
}

// Where the other half of a chest is
MCCUDA_HD int chest_side(int s) { int f = state_get(s, P_FACING); return state_get(s, P_TYPE) == PropValue::TYPE_LEFT ? clockwise(f) : counter_clockwise(f); }
MCCUDA_HD_FN int chest_shape(int s, int d, int n, bool same) {
    if (same && d >= NORTH) {
        int kind = state_get(n, P_TYPE);
        if (state_get(s, P_TYPE) == PropValue::TYPE_SINGLE && kind != PropValue::TYPE_SINGLE && state_get(s, P_FACING) == state_get(n, P_FACING) && chest_side(n) == opposite(d))
            return state_with(s, P_TYPE, kind == PropValue::TYPE_LEFT ? PropValue::TYPE_RIGHT : PropValue::TYPE_LEFT);
    } else if (chest_side(s) == d) return state_with(s, P_TYPE, PropValue::TYPE_SINGLE);
    return s;
}

// Redstone wire: how it goes towards side d
MCCUDA_HD_FN int wire_side(const FeatureLevel& l, Pos p, int d) {
    Pos q = go(p, d);
    int n = l.at(q);
    if (!state_joins(l.at(above(p)), IS_CONDUCTOR) && (block_is_trapdoor(state_block(n)) || holds_wire(n)) && state_joins(l.at(above(q)), WIRE_ABOVE_OR_BELOW))
        return state_is(n, FACE_STURDY + opposite(d)) ? PropValue::EAST_UP : PropValue::EAST_SIDE;
    return state_joins(n, WIRE_BESIDE + d) || (!state_joins(n, IS_CONDUCTOR) && state_joins(l.at(below(q)), WIRE_ABOVE_OR_BELOW)) ? PropValue::EAST_SIDE : PropValue::EAST_NONE;
}
MCCUDA_HD int wire_joined(int s) { int m = 0; for (int d = NORTH; d <= EAST; d++) if (state_get(s, side_prop(d)) != PropValue::EAST_NONE) m |= 1 << d; return m; }
MCCUDA_HD_FN int wire_state(const FeatureLevel& l, int s, Pos p) {
    bool dot = !wire_joined(s);
    s = state_with(block_state(BlockId::REDSTONE_WIRE), P_POWER, state_get(s, P_POWER));
    for (int i = 0; i < 4; i++) { int d = side_of(i); s = state_with(s, side_prop(d), wire_side(l, p, d)); }
    int m = wire_joined(s);
    if (dot && !m) return s;
    bool ns = !(m & (1 << NORTH | 1 << SOUTH)), we = !(m & (1 << WEST | 1 << EAST));
    for (int d = NORTH; d <= EAST; d++) if (!(m >> d & 1) && (d >= WEST ? ns : we)) s = state_with(s, side_prop(d), PropValue::EAST_SIDE);
    return s;
}

MCCUDA_HD_FN int potent_sulfur_state(const FeatureLevel& l, int s, Pos p) {
    if (!l.is(above(p), IS_WATER)) return state_with(s, P_POTENT_SULFUR_STATE, PropValue::POTENT_SULFUR_STATE_DRY);
    int b = l.at(below(p));
    bool still = !state_is(b, IS_LIQUID) || state_is(b, IS_SOURCE);
    if (still && block_in(TAG_CAUSES_CONTINUOUS_GEYSER_ERUPTIONS, state_block(b))) return state_with(s, P_POTENT_SULFUR_STATE, PropValue::POTENT_SULFUR_STATE_CONTINUOUS);
    if (still && block_in(TAG_CAUSES_PERIODIC_GEYSER_ERUPTIONS, state_block(b)))
        return state_get(s, P_POTENT_SULFUR_STATE) == PropValue::POTENT_SULFUR_STATE_ERUPTING ? s : state_with(s, P_POTENT_SULFUR_STATE, PropValue::POTENT_SULFUR_STATE_DORMANT);
    return state_with(s, P_POTENT_SULFUR_STATE, PropValue::POTENT_SULFUR_STATE_WET);
}

// n: the state on side d, as it is now
MCCUDA_HD_FN int update_shape(FeatureLevel& l, int s, Pos p, int d, int n) {
    int block = state_block(s), other = state_block(n), kind = shape_kind(block);
    auto stays = [&](int now) { return can_survive(l, s, p) ? now : AIR_STATE; };
    switch (kind) {
    case SHAPE_FIXED: return s;
    case SHAPE_ALIVE: return stays(s);
    case SHAPE_FROM_BELOW: return d == DOWN ? stays(s) : s;
    case SHAPE_FROM_ABOVE: return d == UP ? stays(s) : s;
    case SHAPE_FROM_BACK: return d == opposite(state_get(s, P_FACING)) ? stays(s) : s;
    case SHAPE_FROM_FRONT: return d == state_get(s, P_FACING) ? stays(s) : s;
    case SHAPE_DOUBLE_PLANT: {
        int half = state_get(s, P_HALF);
        if (d < 2 && (half == PropValue::HALF_LOWER) == (d == UP) && (other != block || state_get(n, P_HALF) == half)) return AIR_STATE;
        return stays(s);
    }
    case SHAPE_BAMBOO_SAPLING: return stays(d == UP && other == BlockId::BAMBOO ? static_cast<int>(block_state(BlockId::BAMBOO)) : s);
    case SHAPE_BAMBOO: return d == UP && other == block && state_get(n, P_AGE) > state_get(s, P_AGE) ? state_with(s, P_AGE, 1 - state_get(s, P_AGE)) : s;
    case SHAPE_BIG_DRIPLEAF:
        if (d == DOWN) return stays(s);
        return d == UP && other == block ? state_like(block_state(BlockId::BIG_DRIPLEAF_STEM), s) : s;
    case SHAPE_CHORUS_PLANT:
        if (!can_survive(l, s, p)) return s;
        return state_with(s, side_prop(d), other == block || other == BlockId::CHORUS_FLOWER || (d == DOWN && block_in(TAG_SUPPORTS_CHORUS_PLANT, other)));
    case SHAPE_GROWING_BODY: {
        int head = other_part(block);
        if (d != grows_towards(block) || other == block || other == head) return s;
        return state_with(state_with(block_state(head), P_AGE, l.own.next_int(25)), P_BERRIES, state_get(s, P_BERRIES));
    }
    case SHAPE_GROWING_HEAD: {
        int body = other_part(block), ahead = grows_towards(block);
        bool grown = d == ahead && (other == block || other == body);
        if (d == opposite(ahead) && can_survive(l, s, p)) { int f = l.block(go(p, ahead)); grown = f == block || f == body; }
        return grown ? state_with(block_state(body), P_BERRIES, state_get(s, P_BERRIES)) : s;
    }
    case SHAPE_HANGING_MOSS: return state_with(s, P_TIP, l.block(below(p)) != block);
    case SHAPE_HUGE_MUSHROOM: return other == block ? state_with(s, side_prop(d), 0) : s;
    case SHAPE_LANTERN: return d == (state_get(s, P_HANGING) == 1 ? UP : DOWN) ? stays(s) : s;
    case SHAPE_MOSS_CARPET: {
        if (!can_survive(l, s, p)) return AIR_STATE;
        s = moss_carpet_state(l, s, p, false);
        if (state_get(s, P_BOTTOM) == 1) return s;
        for (int i = 0; i < 4; i++) if (state_get(s, side_prop(side_of(i))) != PropValue::EAST_NONE) return s;
        return AIR_STATE;
    }
    case SHAPE_MULTIFACE:
        if (!has_any_face(s)) return AIR_STATE;
        if (state_get(s, side_prop(d)) != 1 || state_is(n, FACE_ATTACH + opposite(d))) return s;
        s = state_with(s, side_prop(d), 0);
        return has_any_face(s) ? s : AIR_STATE;
    case SHAPE_SNOWY: return d == UP ? state_with(s, P_SNOWY, block_in(TAG_SNOW, other)) : s;
    case SHAPE_SPELEOTHEM: {
        int tip = state_get(s, P_VERTICAL_DIRECTION);
        if (d > UP || (d == opposite(tip) && !can_survive(l, s, p))) return s;
        return state_with(s, P_THICKNESS, speleothem_thickness(l, block, p, tip, state_get(s, P_THICKNESS) == PropValue::THICKNESS_TIP_MERGE));
    }
    case SHAPE_VINE:
        if (d == DOWN) return s;
        s = vine_state(l, s, p);
        return has_any_face(s) ? s : AIR_STATE;
    case SHAPE_BED: {
        int f = state_get(s, P_FACING), part = state_get(s, P_PART);
        if (d != (part == PropValue::PART_FOOT ? f : opposite(f))) return s;
        return other == block && state_get(n, P_PART) != part ? state_with(s, P_OCCUPIED, state_get(n, P_OCCUPIED)) : AIR_STATE;
    }
    case SHAPE_ATTACHED_STEM: {
        bool melon = block == BlockId::ATTACHED_MELON_STEM;
        if (d == state_get(s, P_FACING) && other != (melon ? BlockId::MELON : BlockId::PUMPKIN)) return state_with(block_state(melon ? BlockId::MELON_STEM : BlockId::PUMPKIN_STEM), P_AGE, 7);
        return stays(s);
    }
    case SHAPE_BELL: {
        int how = state_get(s, P_ATTACHMENT), f = state_get(s, P_FACING), side = bell_side(s);
        if (d == side && how != PropValue::ATTACHMENT_DOUBLE_WALL && !can_survive(l, s, p)) return AIR_STATE;
        if (axis_of(d) != axis_of(f)) return s;
        if (how == PropValue::ATTACHMENT_DOUBLE_WALL && !state_is(n, FACE_STURDY + d)) return state_with(state_with(s, P_ATTACHMENT, PropValue::ATTACHMENT_SINGLE_WALL), P_FACING, opposite(d));
        if (how == PropValue::ATTACHMENT_SINGLE_WALL && d == opposite(side) && state_is(n, FACE_STURDY + f)) return state_with(s, P_ATTACHMENT, PropValue::ATTACHMENT_DOUBLE_WALL);
        return s;
    }
    case SHAPE_CAMPFIRE: return d == DOWN ? state_with(s, P_SIGNAL_FIRE, other == BlockId::HAY_BLOCK) : s;
    case SHAPE_CHEST: return chest_shape(s, d, n, other == block);
    case SHAPE_COPPER_CHEST: {
        bool same = block_in(TAG_COPPER_CHESTS, other);
        s = chest_shape(s, d, n, same);
        return same && state_get(s, P_TYPE) != PropValue::TYPE_SINGLE && chest_side(s) == d ? state_like(block_state(other), s) : s;
    }
    case SHAPE_DOOR: {
        int half = state_get(s, P_HALF);
        if (d < 2 && (half == PropValue::HALF_LOWER) == (d == UP)) return block_is_door(other) && state_get(n, P_HALF) != half ? state_with(n, P_HALF, half) : AIR_STATE;
        return half == PropValue::HALF_LOWER && d == DOWN ? stays(s) : s;
    }
    case SHAPE_FENCE: return d >= NORTH ? state_with(s, side_prop(d), fence_joins(block, n, d)) : s;
    case SHAPE_BARS: return d >= NORTH ? state_with(s, side_prop(d), bars_join(n, d)) : s;
    case SHAPE_WALL: {
        if (d == DOWN) return s;
        int joined = 0;
        for (int i = NORTH; i <= EAST; i++) if (i == d ? wall_joins(n, d) : state_get(s, side_prop(i)) != PropValue::EAST_NONE) joined |= 1 << i;
        return wall_state(s, d == UP ? n : l.at(above(p)), joined);
    }
    case SHAPE_GATE:
        if (axis_of(clockwise(state_get(s, P_FACING))) != axis_of(d)) return s;
        return state_with(s, P_IN_WALL, block_in(TAG_WALLS, other) || l.in(go(p, opposite(d)), TAG_WALLS));
    case SHAPE_STAIRS: return d >= NORTH ? state_with(s, P_SHAPE, stairs_shape(l, s, p)) : s;
    case SHAPE_NOTE: {
        if (d >= NORTH) return s;
        int up = l.at(above(p)), under = l.at(below(p));
        return state_with(s, P_INSTRUMENT, state_joins(up, NOTE_ABOVE) ? state_note(up) : state_joins(under, NOTE_ABOVE) ? static_cast<int>(PropValue::INSTRUMENT_HARP) : state_note(under));
    }
    case SHAPE_PITCHER_CROP: {
        if (state_get(s, P_AGE) < 3) return stays(s);
        int half = state_get(s, P_HALF);
        if (d < 2 && (half == PropValue::HALF_LOWER) == (d == UP) && (other != block || state_get(n, P_HALF) == half)) return AIR_STATE;
        return stays(s);
    }
    case SHAPE_POTENT_SULFUR: return potent_sulfur_state(l, s, p);
    case SHAPE_WIRE: {
        if (d == DOWN) return holds_wire(n) ? s : AIR_STATE;
        if (d == UP) return wire_state(l, s, p);
        int side = wire_side(l, p, d), was = state_get(s, side_prop(d));
        if ((side != PropValue::EAST_NONE) == (was != PropValue::EAST_NONE) && wire_joined(s) != 60) return state_with(s, side_prop(d), side);
        int cross = state_with(block_state(BlockId::REDSTONE_WIRE), P_POWER, state_get(s, P_POWER));
        for (int i = NORTH; i <= EAST; i++) cross = state_with(cross, side_prop(i), i == d ? side : static_cast<int>(PropValue::EAST_SIDE));
        return wire_state(l, cross, p);
    }
    case SHAPE_TRIPWIRE: return d >= NORTH ? state_with(s, side_prop(d), other == block || (other == BlockId::TRIPWIRE_HOOK && state_get(n, P_FACING) == opposite(d))) : s;
    case SHAPE_ATTACHED: return d == held_on_side(s) ? stays(s) : s;
    case SHAPE_CONCRETE_POWDER: {
        bool wet = false, look_down = state_is(l.at(p), IS_WET);
        for (int i = 0; i < 6; i++) { int q = l.at(go(p, i)); wet |= (i != DOWN || look_down) && state_is(q, IS_WET) && !state_is(q, FACE_STURDY + opposite(i)); }
        return wet ? static_cast<int>(block_state(hardened(block))) : s;
    }
    case SHAPE_FIRE: return stays(state_with(fire_state(l, p), P_AGE, state_get(s, P_AGE)));
    }
    return s;
}

} // namespace mccuda
