#pragma once
// Block states by the game's own numbers: what they are, their properties, what world generation asks of them
#include "mccuda/generated/ids.hpp"
#include "mccuda/math_utils.hpp"
#include "mccuda/generated/block_states.hpp"

namespace mccuda {

constexpr int NO_STATE = -1;

MCCUDA_HD uint64_t state_flags(int s) { return state_flag_rows(state_flag_row(s)); }
MCCUDA_HD bool state_is(int s, int flag) { return state_flags(s) >> flag & 1; }
MCCUDA_HD int state_light(int s) { return static_cast<int>(state_flags(s) >> 52 & 15); }

// A property's value: true 1, false 0, a number itself, a Facing, an Axis, a PropValue. -1: the block has none
MCCUDA_HD_FN int state_get(int s, BlockProp p) {
    int b = state_block(s);
    for (int i = block_prop_at(b); i < block_prop_at(b + 1); i++) {
        BlockPropRow r = block_prop_row(i);
        if (r.prop == p) return block_prop_value(r.kind * PROP_VALUES + (s - block_first_state(b)) / r.step % r.values);
    }
    return -1;
}
// The same state if the block has no such property or value
MCCUDA_HD_FN int state_with(int s, BlockProp p, int v) {
    int b = state_block(s);
    for (int i = block_prop_at(b); i < block_prop_at(b + 1); i++) {
        BlockPropRow r = block_prop_row(i);
        if (r.prop != p) continue;
        for (int k = 0; k < r.values; k++)
            if (block_prop_value(r.kind * PROP_VALUES + k) == v) return s + (k - (s - block_first_state(b)) / r.step % r.values) * r.step;
    }
    return s;
}
MCCUDA_HD bool state_joins(int s, int how) { return state_join_rows(state_join_row(s)) >> how & 1; }
MCCUDA_HD int state_note(int s) { return static_cast<int>(state_join_rows(state_join_row(s)) >> NOTE); }

// A building's rotation counts quarters clockwise; its mirror comes first
enum Mirror : int { MIRROR_NONE, MIRROR_LEFT_RIGHT, MIRROR_FRONT_BACK };
MCCUDA_HD int state_turned(int s, int mirror, int quarters) {
    if (mirror == MIRROR_LEFT_RIGHT) s += state_left_right_step(state_left_right_row(s));
    if (mirror == MIRROR_FRONT_BACK) s += state_front_back_step(state_front_back_row(s));
    for (int i = 0; i < quarters; i++) s += state_clockwise_step(state_clockwise_row(s));
    return s;
}
MCCUDA_HD bool state_has(int s, BlockProp p) { return state_get(s, p) >= 0; }

} // namespace mccuda
