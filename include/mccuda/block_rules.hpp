#pragma once
// Which blocks stay where they are: Block.canSurvive of Minecraft 26.4.1. L is anything with at(Pos) giving a block state.
// Which rule a block follows comes from its class (generated/block_sets.hpp).
#include "mccuda/block_states.hpp"
#include "mccuda/features.hpp"

namespace mccuda {

MCCUDA_HD Pos below(Pos p) { return {p.x, p.y - 1, p.z}; }
MCCUDA_HD Pos above(Pos p) { return {p.x, p.y + 1, p.z}; }
template <typename L> MCCUDA_HD bool block_is(const L& l, Pos p, int block) { return state_block(l.at(p)) == block; }
template <typename L> MCCUDA_HD bool block_is_in(const L& l, Pos p, int set) { return block_in(set, state_block(l.at(p))); }
// The face of the block on side d of p that looks at p
template <typename L> MCCUDA_HD bool attaches(const L& l, Pos p, int d) { return state_is(l.at(go(p, d)), FACE_ATTACH + opposite(d)); }
template <typename L> MCCUDA_HD bool sturdy(const L& l, Pos p, int d) { return state_is(l.at(p), FACE_STURDY + d); }

// A vine as its neighbours let it be
template <typename L> MCCUDA_HD bool vine_holds(const L& l, Pos p, int d) {
    if (d == DOWN) return false;
    if (attaches(l, p, d)) return true;
    if (d == UP) return false;
    int up = l.at(above(p));
    return state_block(up) == BlockId::VINE && state_get(up, side_prop(d)) == 1;
}
template <typename L> MCCUDA_HD_FN int vine_state(const L& l, int s, Pos p) {
    int up = l.at(above(p));
    if (state_get(s, P_UP) == 1) s = state_with(s, P_UP, state_is(up, FACE_ATTACH + UP));
    for (int i = 0; i < 4; i++) {
        int d = side_of(i);
        BlockProp q = side_prop(d);
        if (state_get(s, q) == 1) s = state_with(s, q, vine_holds(l, p, d) || (state_block(up) == BlockId::VINE && state_get(up, q) == 1));
    }
    return s;
}
MCCUDA_HD bool has_any_face(int s) {
    for (int d = 0; d < 6; d++) if (state_get(s, side_prop(d)) == 1) return true;
    return false;
}

template <typename L> MCCUDA_HD bool on_plant_half(const L& l, int s, Pos p) {
    int b = l.at(below(p));
    return state_block(b) == state_block(s) && state_get(b, P_HALF) == PropValue::HALF_LOWER;
}

// Where what a lever, a button or a bell hangs from is
MCCUDA_HD int held_on_side(int s) {
    int face = state_get(s, P_FACE);
    return face == PropValue::FACE_CEILING ? UP : face == PropValue::FACE_FLOOR ? DOWN : opposite(state_get(s, P_FACING));
}
MCCUDA_HD int bell_side(int s) {
    int how = state_get(s, P_ATTACHMENT);
    return how == PropValue::ATTACHMENT_FLOOR ? DOWN : how == PropValue::ATTACHMENT_CEILING ? UP : state_get(s, P_FACING);
}
MCCUDA_HD bool holds_wire(int s) { return state_is(s, FACE_STURDY + UP) || state_block(s) == BlockId::HOPPER; }

template <typename L> MCCUDA_HD_FN bool can_survive(const L& l, int s, Pos p) {
    int block = state_block(s), set = survive_set(block), b = l.at(below(p));
    switch (survive_kind(block)) {
    case SURVIVE_ANYWHERE: return true;
    case SURVIVE_ON_SET: return block_in(set, state_block(b));
    case SURVIVE_ON_CENTER: return state_is(b, FACE_CENTER + UP);
    case SURVIVE_ON_STURDY: return state_is(b, FACE_STURDY + UP);
    case SURVIVE_ON_ANYTHING: return !state_is(b, IS_AIR);
    case SURVIVE_DOUBLE_PLANT: return state_get(s, P_HALF) == PropValue::HALF_UPPER ? on_plant_half(l, s, p) : block_in(set, state_block(b));
    case SURVIVE_TALL_SEAGRASS: {
        if (state_get(s, P_HALF) == PropValue::HALF_UPPER) return on_plant_half(l, s, p);
        int here = l.at(p);
        return state_is(b, FACE_STURDY + UP) && !block_in(set, state_block(b)) && state_is(here, IS_WET) && state_is(here, IS_FULL_FLUID);
    }
    case SURVIVE_SEAGRASS: return state_is(b, FACE_STURDY + UP) && !block_in(set, state_block(b));
    case SURVIVE_CACTUS:
        for (int i = 0; i < 4; i++) { int n = l.at(go(p, side_of(i))); if (state_is(n, IS_SOLID) || state_is(n, IS_MOLTEN)) return false; }
        return (state_block(b) == block || block_in(set, state_block(b))) && !state_is(l.at(above(p)), IS_LIQUID);
    case SURVIVE_CACTUS_FLOWER: return block_in(set, state_block(b)) || state_is(b, FACE_CENTER + UP);
    case SURVIVE_SUGAR_CANE:
        if (state_block(b) == block) return true;
        if (!block_in(set, state_block(b))) return false;
        for (int i = 0; i < 4; i++) { int n = l.at(go(below(p), side_of(i))); if (state_is(n, IS_WET) || block_in(TAG_SUPPORTS_SUGAR_CANE_ADJACENTLY, state_block(n))) return true; }
        return false;
    case SURVIVE_LILY_PAD: {
        int here = l.at(p);
        return (state_is(b, IS_WATER) || block_in(set, state_block(b))) && !state_is(here, IS_WET) && !state_is(here, IS_MOLTEN);
    }
    case SURVIVE_GROWS_UP: return !(block == BlockId::KELP || block == BlockId::KELP_PLANT ? block_in(TAG_CANNOT_SUPPORT_KELP, state_block(b)) : false)
                               && (same_plant(block, state_block(b)) || state_is(b, FACE_STURDY + UP));
    case SURVIVE_HANGS_DOWN: { int a = l.at(above(p)); return same_plant(block, state_block(a)) || state_is(a, FACE_STURDY + DOWN); }
    case SURVIVE_FIRE:
        if (state_is(b, FACE_STURDY + UP)) return true;
        for (int d = 0; d < 6; d++) if (block_burns(state_block(l.at(go(p, d))))) return true;
        return false;
    case SURVIVE_FROM_WALL: { int d = state_get(s, P_FACING); return sturdy(l, go(p, opposite(d)), d); }
    case SURVIVE_SEA_PICKLE: return state_is(b, IS_FLOOR_TO_HIT) || state_is(b, FACE_STURDY + UP);
    case SURVIVE_SPORE_BLOSSOM: return state_is(l.at(above(p)), FACE_CENTER + DOWN) && !state_is(l.at(p), IS_WET);
    case SURVIVE_MOSS_CARPET: return state_get(s, P_BOTTOM) == 1 ? !state_is(b, IS_AIR) : state_block(b) == block && state_get(b, P_BOTTOM) == 1;
    case SURVIVE_BIG_DRIPLEAF: return state_block(b) == block || state_block(b) == BlockId::BIG_DRIPLEAF_STEM || block_in(set, state_block(b));
    case SURVIVE_DRIPLEAF_STEM: {
        int a = state_block(l.at(above(p)));
        return (state_block(b) == block || block_in(set, state_block(b))) && (a == block || a == BlockId::BIG_DRIPLEAF);
    }
    case SURVIVE_SMALL_DRIPLEAF: {
        if (state_get(s, P_HALF) == PropValue::HALF_UPPER) return on_plant_half(l, s, p);
        int here = l.at(p);
        return block_in(set, state_block(b)) || (state_is(here, IS_WATER) && block_in(TAG_SUPPORTS_VEGETATION, state_block(b)));
    }
    case SURVIVE_UNDER_STURDY: return sturdy(l, above(p), DOWN);
    case SURVIVE_PROPAGULE:
        return state_get(s, P_HANGING) == 1 ? block_is_in(l, above(p), TAG_SUPPORTS_HANGING_MANGROVE_PROPAGULE) : block_in(set, state_block(b));
    case SURVIVE_HANGING_MOSS: { int a = l.at(above(p)); return state_is(a, FACE_ATTACH + DOWN) || state_block(a) == block; }
    case SURVIVE_MULTIFACE: {
        bool any = false;
        for (int d = 0; d < 6; d++) if (state_get(s, side_prop(d)) == 1) { if (!attaches(l, p, d)) return false; any = true; }
        return any;
    }
    case SURVIVE_VINE: return has_any_face(vine_state(l, s, p));
    case SURVIVE_SNOW:
        if (block_in(TAG_CANNOT_SUPPORT_SNOW_LAYER, state_block(b))) return false;
        return block_in(TAG_SUPPORT_OVERRIDE_SNOW_LAYER, state_block(b)) || state_is(b, FACE_HIT + UP) || (state_block(b) == block && state_get(b, P_LAYERS) == 8);
    case SURVIVE_SPELEOTHEM: {
        int d = state_get(s, P_VERTICAL_DIRECTION), n = l.at(go(p, opposite(d)));
        return state_is(n, FACE_STURDY + d) || (state_block(n) == block && state_get(n, P_VERTICAL_DIRECTION) == d);
    }
    case SURVIVE_COCOA: return block_is_in(l, go(p, state_get(s, P_FACING)), set);
    case SURVIVE_CHORUS_PLANT: {
        bool squeezed = !state_is(l.at(above(p)), IS_AIR) && !state_is(b, IS_AIR);
        for (int i = 0; i < 4; i++) {
            Pos q = go(p, side_of(i));
            if (!block_is(l, q, block)) continue;
            if (squeezed) return false;
            int under = state_block(l.at(below(q)));
            if (under == block || block_in(set, under)) return true;
        }
        return state_block(b) == block || block_in(set, state_block(b));
    }
    case SURVIVE_CHORUS_FLOWER: {
        if (state_block(b) == BlockId::CHORUS_PLANT || block_in(set, state_block(b))) return true;
        if (!state_is(b, IS_AIR)) return false;
        bool one = false;
        for (int i = 0; i < 4; i++) {
            int n = l.at(go(p, side_of(i)));
            if (state_block(n) == BlockId::CHORUS_PLANT) { if (one) return false; one = true; }
            else if (!state_is(n, IS_AIR)) return false;
        }
        return one;
    }
    case SURVIVE_DOOR: return state_get(s, P_HALF) == PropValue::HALF_LOWER ? state_is(b, FACE_STURDY + UP) : state_block(b) == block;
    case SURVIVE_BELL: { int d = bell_side(s); return d == UP ? state_is(l.at(above(p)), FACE_CENTER + DOWN) : sturdy(l, go(p, d), opposite(d)); }
    case SURVIVE_ATTACHED: { int d = held_on_side(s); return sturdy(l, go(p, d), opposite(d)); }
    case SURVIVE_OVER_SOLID: return state_is(b, IS_SOLID);
    case SURVIVE_BESIDE_SOLID: return state_is(l.at(go(p, opposite(state_get(s, P_FACING)))), IS_SOLID);
    case SURVIVE_UNDER_CENTER: return state_is(l.at(above(p)), FACE_CENTER + DOWN);
    case SURVIVE_PLATE: return state_is(b, HOLDS_RIGID) || state_is(b, FACE_CENTER + UP);
    case SURVIVE_ON_RIGID: return state_is(b, HOLDS_RIGID);
    case SURVIVE_WIRE: return holds_wire(b);
    case SURVIVE_PISTON_HEAD: {
        int base = l.at(go(p, opposite(state_get(s, P_FACING)))), kind = state_block(base);
        if (state_get(base, P_FACING) != state_get(s, P_FACING)) return false;
        return kind == BlockId::MOVING_PISTON || (kind == (state_get(s, P_TYPE) == PropValue::TYPE_NORMAL ? BlockId::PISTON : BlockId::STICKY_PISTON) && state_get(base, P_EXTENDED) == 1);
    }
    case SURVIVE_LANTERN: { int d = state_get(s, P_HANGING) == 1 ? UP : DOWN; return state_is(l.at(go(p, d)), FACE_CENTER + opposite(d)); }
    }
    return true;
}

} // namespace mccuda
