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
    case SHAPE_FIRE: return stays(state_with(fire_state(l, p), P_AGE, state_get(s, P_AGE)));
    }
    return s;
}

} // namespace mccuda
