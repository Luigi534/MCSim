#pragma once
// Trees of Minecraft 26.4.1, living and fallen, and what grows like one: huge mushrooms, huge fungi. What each is made of comes from
// generated/feature_table.hpp; the trunks, the foliage and the draws are the game's, step by step.
#include "mccuda/shape_rules.hpp"

namespace mccuda {

enum TrunkKind { TRUNK_STRAIGHT, TRUNK_BENDING, TRUNK_CHERRY, TRUNK_DARK_OAK, TRUNK_FANCY, TRUNK_FORKING, TRUNK_GIANT, TRUNK_MEGA_JUNGLE, TRUNK_POPLAR, TRUNK_UPWARDS_BRANCHING };
enum FoliageKind { FOLIAGE_ACACIA, FOLIAGE_BLOB, FOLIAGE_BUSH, FOLIAGE_CHERRY, FOLIAGE_DARK_OAK, FOLIAGE_FANCY, FOLIAGE_JUNGLE, FOLIAGE_MEGA_PINE, FOLIAGE_PINE, FOLIAGE_POPLAR,
                   FOLIAGE_RANDOM_SPREAD, FOLIAGE_SPRUCE };

struct Trunk { int kind, base, more_a, more_b; int n[5]; float chance; int through; };     // n: the numbers its kind asks for; through: blocks it grows through, -1 none
struct Foliage { int kind, radius, offset, height, attempts; float chance[4]; };
struct TreeSize { int limit, upper_limit, lower, middle, upper, clipped; };                // clipped: how short it may be cut, -1: not at all
struct Roots { int offset, root, on_top; float on_top_chance; int through, muddy_in, muddy, width, length; float skew; };
struct TreeShape { int log, leaf, soil; Trunk trunk; Foliage foliage; TreeSize size; bool ignore_vines, has_roots; Roots roots; };

MCCUDA_HD bool tree_place(int s) { return state_is(s, IS_AIR) || block_in(TAG_REPLACEABLE_BY_TREES, state_block(s)); }
// From the bottom up, those of a layer in the order a java.util.HashSet has them
MCCUDA_HD_FN int by_height(const JavaPosSet<TREE>& set, Pos* out) {
    if (!set.count) return 0;
    int low = INT_MAX, high = INT_MIN, n = 0;
    set.each([&](Pos p) { low = imin(low, p.y); high = imax(high, p.y); });
    for (int y = low; y <= high; y++) set.each([&](Pos p) { if (p.y == y) out[n++] = p; });
    return n;
}

struct Tree {
    FeatureLevel& l;
    FeatureRandom& r;
    TreeWork& w;
    const TreeShape& c;

    // -------------------------------------------------------------------------------- trunk

    MCCUDA_HD bool valid(Pos p) const { int s = l.at(p); return tree_place(s) || (c.trunk.through >= 0 && block_in(c.trunk.through, state_block(s))); }
    MCCUDA_HD bool free(Pos p) const { return valid(p) || l.in(p, TAG_LOGS); }
    MCCUDA_HD void put(JavaPosSet<TREE>& set, Pos p, int s) { if (!set.add(p) && set.count >= TREE) l.work->overflows++; l.set(p, s); }
    MCCUDA_HD_FN bool log(Pos p, int axis = -1) {
        if (!valid(p)) return false;
        int s = provide(c.log, l, r, p);
        put(w.trunks, p, axis < 0 ? s : state_with(s, P_AXIS, axis));
        return true;
    }
    MCCUDA_HD_FN void soil(Pos p) { int s = maybe(c.soil, l, r, p); if (s != NO_STATE) put(w.trunks, p, s); }
    MCCUDA_HD void soil_wide(Pos p) { soil(p); soil(go(p, EAST)); soil(go(p, SOUTH)); soil(go(go(p, SOUTH), EAST)); }
    MCCUDA_HD void grow(Pos p, int wider, bool wide = false) { if (w.foliage_count < 256) w.foliage[w.foliage_count++] = {p, wider, wide}; else l.work->overflows++; }

    MCCUDA_HD_FN bool limb(Pos a, Pos b, bool place) {
        if (!place && a == b) return true;
        int x = b.x - a.x, y = b.y - a.y, z = b.z - a.z, steps = imax(iabs(x), imax(iabs(y), iabs(z)));
        float dx = steps ? static_cast<float>(x) / steps : 0.0f, dy = steps ? static_cast<float>(y) / steps : 0.0f, dz = steps ? static_cast<float>(z) / steps : 0.0f;
        for (int i = 0; i <= steps; i++) {
            Pos p = off(a, floor_i(0.5f + i * dx), floor_i(0.5f + i * dy), floor_i(0.5f + i * dz));
            if (!place) { if (!free(p)) return false; continue; }
            int ax = iabs(p.x - a.x), az = iabs(p.z - a.z);
            log(p, imax(ax, az) == 0 ? AXIS_Y : ax >= az ? AXIS_X : AXIS_Z);
        }
        return true;
    }
    MCCUDA_HD_FN void fancy_trunk(int tall, Pos o) {
        int height = tall + 2, trunk = floor_i(height * 0.618), top = o.y + trunk, n = 0, at = height - 5;
        struct { Pos p; int base; } branch[64];
        soil(below(o));
        branch[n++] = {off(o, 0, at, 0), top};
        for (; at >= 0; at--) {
            if (at < height * 0.3f) continue;
            float radius = height / 2.0f, side = radius - at, shape = side == 0.0f ? radius : sqrtf(radius * radius - side * side);
            shape = side != 0.0f && fabsf(side) >= radius ? 0.0f : shape * 0.5f;
            double far = 1.0 * shape * (r.next_float() + 0.328), angle = r.next_float() * 2.0f * 3.141592653589793;
            Pos a = off(o, floor_i(far * sin(angle) + 0.5), at - 1, floor_i(far * cos(angle) + 0.5));
            if (!limb(a, off(a, 0, 5, 0), false)) continue;
            int dx = o.x - a.x, dz = o.z - a.z;
            double h = a.y - sqrt(static_cast<double>(dx * dx + dz * dz)) * 0.381;
            Pos base{o.x, h > top ? top : static_cast<int>(h), o.z};
            if (limb(base, a, false)) { if (n < 64) branch[n++] = {a, base.y}; else l.work->overflows++; }
        }
        limb(o, off(o, 0, trunk, 0), true);
        for (int i = 0; i < n; i++) {
            Pos base{o.x, branch[i].base, o.z};
            if (!(base == branch[i].p) && base.y - o.y >= height * 0.2) limb(base, branch[i].p, true);
        }
        for (int i = 0; i < n; i++) if (branch[i].base - o.y >= height * 0.2) grow(branch[i].p, 0);
    }
    MCCUDA_HD_FN void forking_trunk(int tall, Pos o) {
        soil(below(o));
        int lean = r.side(), from = tall - r.next_int(4) - 1, steps = 3 - r.next_int(3), top = INT_MIN;
        Pos p = o;
        for (int y = 0; y < tall; y++) {
            if (y >= from && steps > 0) { p = go(p, lean); steps--; }
            if (log({p.x, o.y + y, p.z})) top = o.y + y + 1;
        }
        if (top != INT_MIN) grow({p.x, top, p.z}, 1);
        int side = r.side();
        if (side == lean) return;
        p = o; top = INT_MIN;
        int y = from - r.next_int(2) - 1;
        for (int left = 1 + r.next_int(3); y < tall && left > 0; left--, y++) {
            if (y < 1) continue;
            p = go(p, side);
            if (log({p.x, o.y + y, p.z})) top = o.y + y + 1;
        }
        if (top != INT_MIN) grow({p.x, top, p.z}, 0);
    }
    MCCUDA_HD_FN void dark_oak_trunk(int tall, Pos o) {
        soil_wide(below(o));
        int lean = r.side(), from = tall - r.next_int(4), steps = 2 - r.next_int(3), end = o.y + tall - 1;
        Pos p = o;
        for (int y = 0; y < tall; y++) {
            if (y >= from && steps > 0) { p = go(p, lean); steps--; }
            Pos q{p.x, o.y + y, p.z};
            if (!l.air(q) && !l.in(q, TAG_LEAVES)) continue;
            log(q); log(go(q, EAST)); log(go(q, SOUTH)); log(go(go(q, EAST), SOUTH));
        }
        grow({p.x, end, p.z}, 0, true);
        for (int x = -1; x <= 2; x++) for (int z = -1; z <= 2; z++) {
            if ((x >= 0 && x <= 1 && z >= 0 && z <= 1) || r.next_int(3) > 0) continue;
            int length = r.next_int(3) + 2;
            for (int i = 0; i < length; i++) log({o.x + x, end - i - 1, o.z + z});
            grow({o.x + x, end, o.z + z}, 0);
        }
    }
    MCCUDA_HD_FN void giant_trunk(int tall, Pos o) {
        soil_wide(below(o));
        for (int y = 0; y < tall; y++) {
            log(off(o, 0, y, 0));
            if (y < tall - 1) { log(off(o, 1, y, 0)); log(off(o, 1, y, 1)); log(off(o, 0, y, 1)); }
        }
        grow(off(o, 0, tall, 0), 0, true);
    }
    MCCUDA_HD_FN void cherry_branch(int tall, Pos o, int d, int from, bool goes_on) {
        Pos p = off(o, 0, from, 0);
        int end = tall - 1 + number(c.trunk.n[4], r);
        bool away = goes_on || end < from;
        int far = number(c.trunk.n[1], r) + (away ? 1 : 0), axis = axis_of(d);
        Pos to = off(go(o, d, far), 0, end, 0);
        for (int i = 0; i < (away ? 2 : 1); i++) { p = go(p, d); log(p, axis); }
        int up = to.y > p.y ? UP : DOWN;
        for (int left; (left = distance_manhattan(p, to)) != 0;) {
            bool climbs = r.next_float() < static_cast<float>(iabs(to.y - p.y)) / static_cast<float>(left);
            p = go(p, climbs ? up : d);
            log(p, climbs ? -1 : axis);
        }
        grow(above(to), 0);
    }
    MCCUDA_HD_FN void cherry_trunk(int tall, Pos o) {
        soil(below(o));
        int first = imax(0, tall - 1 + number(c.trunk.n[2], r)), second = imax(0, tall - 1 + number(c.trunk.n[3], r));
        if (second >= first) second++;
        int branches = number(c.trunk.n[0], r), trunk = branches == 3 ? tall : branches >= 2 ? imax(first, second) + 1 : first + 1;
        for (int y = 0; y < trunk; y++) log(off(o, 0, y, 0));
        if (branches == 3) grow(off(o, 0, trunk, 0), 0);
        int d = r.side();
        cherry_branch(tall, o, d, first, first < trunk - 1);
        if (branches >= 2) cherry_branch(tall, o, opposite(d), second, second < trunk - 1);
    }
    MCCUDA_HD_FN void branching_trunk(int tall, Pos o) {
        for (int h = 0; h < tall; h++) {
            int y = o.y + h;
            if (log({o.x, y, o.z}) && h < tall - 1 && r.next_float() < c.trunk.chance) {
                int d = r.side(), length = number(c.trunk.n[1], r), i = imax(0, length - number(c.trunk.n[1], r) - 1), steps = number(c.trunk.n[0], r), end = y + i;
                Pos p{o.x, y, o.z};
                for (; i < tall && steps > 0; i++, steps--) {
                    if (i < 1) continue;
                    p = go(p, d); p.y = y + i;
                    end = p.y;
                    if (log(p)) end++;
                    grow(p, 0);
                }
                if (end - y > 1) { grow({p.x, end, p.z}, 0); grow({p.x, end - 2, p.z}, 0); }
            }
            if (h == tall - 1) grow({o.x, y + 1, o.z}, 0);
        }
    }
    MCCUDA_HD_FN void trunk(int tall, Pos o) {
        switch (c.trunk.kind) {
        case TRUNK_STRAIGHT: {
            int wide = number(c.trunk.n[0], r), a = (wide - 1) / 2, b = wide / 2;
            for (int z = -a; z <= b; z++) for (int x = -a; x <= b; x++) soil(off(o, x, -1, z));
            for (int y = 0; y < tall; y++) for (int z = -a; z <= b; z++) for (int x = -a; x <= b; x++) log(off(o, x, y, z));
            grow(off(o, -a, tall, -a), 0, wide == 2);
            break;
        }
        case TRUNK_BENDING: {
            int d = r.side();
            soil(below(o));
            Pos p = o;
            for (int i = 0; i <= tall - 1; i++) {
                if (i + 1 >= tall - 1 + r.next_int(2)) p = go(p, d);
                log(p);
                if (i >= c.trunk.n[0]) grow(p, 0);
                p = above(p);
            }
            for (int i = 0, n = number(c.trunk.n[1], r); i <= n; i++) { log(p); grow(p, 0); p = go(p, d); }
            break;
        }
        case TRUNK_CHERRY: cherry_trunk(tall, o); break;
        case TRUNK_DARK_OAK: dark_oak_trunk(tall, o); break;
        case TRUNK_FANCY: fancy_trunk(tall, o); break;
        case TRUNK_FORKING: forking_trunk(tall, o); break;
        case TRUNK_GIANT: giant_trunk(tall, o); break;
        case TRUNK_MEGA_JUNGLE:
            giant_trunk(tall, o);
            for (int h = tall - 2 - r.next_int(4); h > tall / 2; h -= 2 + r.next_int(4)) {
                float angle = r.next_float() * 6.2831855f;
                int x = 0, z = 0;
                for (int i = 0; i < 5; i++) {
                    x = static_cast<int>(1.5f + game_cos(angle) * i); z = static_cast<int>(1.5f + game_sin(angle) * i);
                    log(off(o, x, h - 3 + i / 2, z));
                }
                grow(off(o, x, h, z), -2);
            }
            break;
        case TRUNK_POPLAR: {
            soil(below(o));
            int to = tall - number(c.trunk.n[0], r);
            for (int y = 0; y < tall; y++) {
                log(off(o, 0, y, 0));
                int d[6] = {0, 1, 2, 3, 4, 5};
                r.shuffle(d, 6);
                if (to - 1 != y) continue;
                int branches = number(c.trunk.n[1], r);
                for (int i = 0; i < 6 && branches > 0; i++) if (d[i] > UP) { log(go(off(o, 0, y, 0), d[i]), axis_of(d[i])); branches--; }
            }
            grow(off(o, 0, to, 0), 0);
            break;
        }
        case TRUNK_UPWARDS_BRANCHING: branching_trunk(tall, o); break;
        }
    }

    // -------------------------------------------------------------------------------- foliage

    MCCUDA_HD_FN bool leaf(Pos p) {
        int s = l.at(p);
        if (state_get(s, P_PERSISTENT) == 1 || !tree_place(s)) return false;
        int put_there = provide(c.leaf, l, r, p);
        put(w.leaves, p, state_with(put_there, P_WATERLOGGED, state_is(s, IS_WATER)));
        return true;
    }
    MCCUDA_HD_FN bool skips(int x, int y, int z, int radius, bool wide) {
        if (c.foliage.kind == FOLIAGE_DARK_OAK && y == 0 && wide && (x == -radius || x >= radius) && (z == -radius || z >= radius)) return true;
        x = wide ? imin(iabs(x), iabs(x - 1)) : iabs(x);
        z = wide ? imin(iabs(z), iabs(z - 1)) : iabs(z);
        bool corner = x == radius && z == radius;
        switch (c.foliage.kind) {
        case FOLIAGE_ACACIA: return y == 0 ? (x > 1 || z > 1) && x != 0 && z != 0 : corner && radius > 0;
        case FOLIAGE_BLOB: return corner && (r.next_int(2) == 0 || y == 0);
        case FOLIAGE_BUSH: return corner && r.next_int(2) == 0;
        case FOLIAGE_CHERRY:
            if (y == -1 && (x == radius || z == radius) && r.next_float() < c.foliage.chance[0]) return true;
            return radius > 2 ? corner || (x + z > radius * 2 - 2 && r.next_float() < c.foliage.chance[1]) : corner && r.next_float() < c.foliage.chance[1];
        case FOLIAGE_DARK_OAK: return y == -1 && !wide ? corner : y == 1 && x + z > radius * 2 - 2;
        case FOLIAGE_FANCY: return (x + 0.5f) * (x + 0.5f) + (z + 0.5f) * (z + 0.5f) > static_cast<float>(radius * radius);
        case FOLIAGE_JUNGLE: case FOLIAGE_MEGA_PINE: return x + z >= 7 || x * x + z * z > radius * radius;
        case FOLIAGE_PINE: case FOLIAGE_SPRUCE: return corner && radius > 0;
        }
        return false;
    }
    MCCUDA_HD_FN void row(Pos o, int radius, int y, bool wide) {
        for (int x = -radius; x <= radius + wide; x++) for (int z = -radius; z <= radius + wide; z++) if (!skips(x, y, z, radius, wide)) leaf(off(o, x, y, z));
    }
    MCCUDA_HD bool hang(float chance, Pos trunk_top, Pos p) { return distance_manhattan(p, trunk_top) < 7 && !(r.next_float() > chance) && leaf(p); }
    MCCUDA_HD_FN void hanging_row(Pos o, int radius, int y, bool wide) {
        row(o, radius, y, wide);
        for (int i = 0; i < 4; i++) {
            int along = side_of(i), out = clockwise(along);
            Pos p = go(go(off(o, 0, y - 1, 0), out, out == SOUTH || out == EAST ? radius + wide : radius), along, -radius);
            for (int k = -radius; k < radius + wide; k++, p = go(p, along))
                if (w.leaves.has(above(p)) && hang(c.foliage.chance[2], below(o), p)) hang(c.foliage.chance[3], below(o), below(p));
        }
    }
    // Poplars: a rhombus, two of its corners cut deeper
    MCCUDA_HD static bool rhombus(int x, int z, int radius, bool part, bool flip, int less) {
        bool small = flip ? (x > 0 && z > 0) || (z < 0 && x < 0) : (x > 0 && z < 0) || (z > 0 && x < 0);
        return iabs(x) + iabs(z) <= radius * 2 - ((small ? radius - 1 : part ? radius + 1 : radius) + less);
    }
    MCCUDA_HD_FN void poplar_row(Pos o, int radius, int y, bool wide, int height, bool flip) {
        bool part = height - 1 == y || height - 2 == y;
        for (int x = -radius; x <= radius + wide; x++) for (int z = -radius; z <= radius + wide; z++) {
            if (part && (iabs(x) == radius || iabs(z) == radius)) continue;
            int less = r.next_float() <= c.foliage.chance[0] ? 1 : 0;
            if (rhombus(x, z, radius, part, flip, less)) leaf(off(o, x, y, z));
        }
    }
    MCCUDA_HD_FN void poplar_foliage(Pos o, int radius, int height, bool wide) {
        bool flip = r.next_boolean();
        poplar_row(o, radius - 2, height - 1, wide, height, flip);
        poplar_row(o, radius - 1, height - 2, wide, height, flip);
        poplar_row(o, radius - 1, height - 3, wide, height, flip);
        for (int y = height - 4; y >= 1; y--) poplar_row(o, radius, y, wide, height, flip);
        for (int x = -radius; x <= radius + wide; x++) for (int z = -radius; z <= radius + wide; z++) {
            int ax = iabs(x), az = iabs(z);
            if (!rhombus(x, z, radius, false, flip, 2) || !((az == 0 && radius - ax >= 4) || (ax == 0 && radius - az >= 4))) continue;
            Pos p = off(o, x, height - 4, z);
            if (l.at(p) == provide(c.leaf, l, r, p)) put(w.leaves, p, state_with(provide(c.log, l, r, p), P_AXIS, az == 0 ? AXIS_X : AXIS_Z));
        }
        poplar_row(o, radius - 1, 0, wide, height, flip);
        poplar_row(o, clamp_i(radius - 2, 1, 2), -1, wide, height, flip);
    }
    MCCUDA_HD_FN void foliage(FoliageSpot f, int height, int radius) {
        int offset = number(c.foliage.offset, r), wider = radius + f.wider;
        Pos o = f.p, up = off(o, 0, offset, 0);
        bool wide = f.wide;
        switch (c.foliage.kind) {
        case FOLIAGE_ACACIA: row(up, wider, -1 - height, wide); row(up, radius - 1, -height, wide); row(up, wider - 1, 0, wide); break;
        case FOLIAGE_BLOB: for (int y = offset; y >= offset - height; y--) row(o, imax(wider - 1 - y / 2, 0), y, wide); break;
        case FOLIAGE_BUSH: for (int y = offset; y >= offset - height; y--) row(o, wider - 1 - y, y, wide); break;
        case FOLIAGE_CHERRY:
            row(up, wider - 3, height - 3, wide); row(up, wider - 2, height - 4, wide);
            for (int y = height - 5; y >= 0; y--) row(up, wider - 1, y, wide);
            hanging_row(up, wider - 1, -1, wide); hanging_row(up, wider - 2, -2, wide);
            break;
        case FOLIAGE_DARK_OAK:
            row(up, radius + 2, -1, wide);
            if (!wide) { row(up, radius + 1, 0, wide); break; }
            row(up, radius + 3, 0, wide); row(up, radius + 2, 1, wide);
            if (r.next_boolean()) row(up, radius, 2, wide);
            break;
        case FOLIAGE_FANCY: for (int y = offset; y >= offset - height; y--) row(o, radius + (y != offset && y != offset - height ? 1 : 0), y, wide); break;
        case FOLIAGE_JUNGLE: { int h = wide ? height : 1 + r.next_int(2); for (int y = offset; y >= offset - h; y--) row(o, wider + 1 - y, y, wide); break; }
        case FOLIAGE_MEGA_PINE: {
            int before = 0;
            for (int y = o.y - height + offset; y <= o.y + offset; y++) {
                int down = o.y - y, smooth = wider + floor_i(static_cast<float>(down) / height * 3.5f);
                row({o.x, y, o.z}, down > 0 && smooth == before && (y & 1) == 0 ? smooth + 1 : smooth, 0, wide);
                before = smooth;
            }
            break;
        }
        case FOLIAGE_PINE: {
            int now = 0;
            for (int y = offset; y >= offset - height; y--) {
                row(o, now, y, wide);
                if (now >= 1 && y == offset - height + 1) now--;
                else if (now < wider) now++;
            }
            break;
        }
        case FOLIAGE_POPLAR: poplar_foliage(up, wider - 1, height, wide); break;
        case FOLIAGE_RANDOM_SPREAD:
            for (int i = 0; i < c.foliage.attempts; i++) { int x = minus(r, radius), y = minus(r, height), z = minus(r, radius); leaf(off(o, x, y, z)); }
            break;
        case FOLIAGE_SPRUCE: {
            int now = r.next_int(2), most = 1, least = 0;
            for (int y = offset; y >= -height; y--) {
                row(o, now, y, wide);
                if (now >= most) { now = least; least = 1; most = imin(most + 1, wider); } else now++;
            }
            break;
        }
        }
    }

    // -------------------------------------------------------------------------------- roots of mangroves

    MCCUDA_HD bool root_place(Pos p) const { int s = l.at(p); return tree_place(s) || block_in(c.roots.through, state_block(s)); }
    struct RootStep { Pos next[2]; int8_t n, i; };
    MCCUDA_HD_FN RootStep root_step(Pos p, int d, Pos o) {
        Pos down = below(p), on = go(p, d);
        int far = distance_manhattan(p, o), most = c.roots.width;
        if (far > most - 3 && far <= most) return r.next_float() < c.roots.skew ? RootStep{{down, below(on)}, 2, 0} : RootStep{{down, down}, 1, 0};
        if (far > most || r.next_float() < c.roots.skew) return {{down, down}, 1, 0};
        if (r.next_boolean()) return {{on, on}, 1, 0};
        return {{down, down}, 1, 0};
    }
    MCCUDA_HD_FN bool grow_roots(Pos o, Pos trunk_at) {
        Pos all[1 + 4 * 24];
        int n = 0, most = c.roots.length;
        for (Pos p = o; p.y < trunk_at.y; p = above(p)) if (!root_place(p)) return false;
        all[n++] = below(trunk_at);
        for (int i = 0; i < 4; i++) {
            int d = side_of(i), from = n, depth = 1;
            RootStep step[24];
            step[0] = root_step(go(trunk_at, d), d, trunk_at);
            while (depth > 0) {
                RootStep& s = step[depth - 1];
                if (s.i == s.n) { depth--; continue; }
                Pos p = s.next[s.i++];
                if (!root_place(p)) continue;
                all[n++] = p;
                if (depth == most || n - from > most) return false;
                step[depth++] = root_step(p, d, trunk_at);
            }
            all[n++] = go(trunk_at, d);
        }
        for (int i = 0; i < n; i++) {
            Pos p = all[i];
            if (l.in(p, c.roots.muddy_in)) { put(w.roots, p, wetted(l, p, provide(c.roots.muddy, l, r, p))); continue; }
            if (!root_place(p)) continue;
            put(w.roots, p, wetted(l, p, provide(c.roots.root, l, r, p)));
            if (c.roots.on_top != NO_STATE && r.next_float() < c.roots.on_top_chance && l.air(above(p))) put(w.roots, above(p), wetted(l, above(p), provide(c.roots.on_top, l, r, above(p))));
        }
        return true;
    }

    // -------------------------------------------------------------------------------- the whole

    MCCUDA_HD int width_at(int tall, int y) const { return y < c.size.limit ? c.size.lower : y >= tall - c.size.upper_limit ? c.size.upper : c.size.middle; }
    MCCUDA_HD_FN int room(int tall, Pos o) {
        for (int y = 0; y <= tall + 1; y++) {
            int m = width_at(tall, y);
            for (int x = -m; x <= m; x++) for (int z = -m; z <= m; z++) {
                Pos p = off(o, x, y, z);
                if (!free(p) || (!c.ignore_vines && l.block(p) == BlockId::VINE)) return y - 2;
            }
        }
        return tall;
    }
    MCCUDA_HD_FN bool build(Pos o) {
        const Foliage& f = c.foliage;
        int tall = c.trunk.base + r.next_int(c.trunk.more_a + 1);
        tall += r.next_int(c.trunk.more_b + 1);
        int height = f.kind == FOLIAGE_SPRUCE ? imax(4, tall - number(f.height, r)) : number(f.height, r);
        int radius = number(f.radius, r);
        if (f.kind == FOLIAGE_PINE) radius += r.next_int(imax(tall - height + 1, 1));
        Pos at = c.has_roots ? off(o, 0, number(c.roots.offset, r), 0) : o;
        if (imin(o.y, at.y) < l.low + 1 || imax(o.y, at.y) + tall + 1 > l.top_y() + 1) return false;
        int may = room(tall, at);
        if (may < tall && (c.size.clipped < 0 || may < c.size.clipped)) return false;
        if (c.has_roots && !grow_roots(o, at)) return false;
        trunk(may, at);
        for (int i = 0; i < w.foliage_count; i++) foliage(w.foliage[i], height, radius);
        return true;
    }

    MCCUDA_HD_FN void settle();
};

// ---------------------------------------------------------------------------------------------------- what comes on it

struct TreeDecorator {
    FeatureLevel& l;
    FeatureRandom& r;
    TreeWork& w;

    MCCUDA_HD void put(Pos p, int s) { if (w.added_count < TREE * 2) w.added[w.added_count++] = p; else l.work->overflows++; l.set(p, s); }
    MCCUDA_HD int shuffled(const Pos* list, int n) { for (int i = 0; i < n; i++) w.shuffled[i] = list[i]; r.shuffle(w.shuffled, n); return n; }

    MCCUDA_HD_FN void beehive(float chance) {
        if (!w.log_count || r.next_float() >= chance) return;
        int first = w.log_list[0].y;
        int y = w.leaf_count ? imax(w.leaf_list[0].y - 1, first + 1) : imin(first + 1 + r.next_int(3), w.log_list[w.log_count - 1].y), n = 0;
        for (int i = 0; i < w.log_count; i++) {
            if (w.log_list[i].y != y) continue;
            if (n + 3 > TREE) { l.work->overflows++; break; }
            w.shuffled[n++] = go(w.log_list[i], EAST); w.shuffled[n++] = go(w.log_list[i], SOUTH); w.shuffled[n++] = go(w.log_list[i], WEST);
        }
        if (!n) return;
        r.shuffle(w.shuffled, n);
        for (int i = 0; i < n; i++) {
            if (!l.air(w.shuffled[i]) || !l.air(go(w.shuffled[i], SOUTH))) continue;
            put(w.shuffled[i], state_with(block_state(BlockId::BEE_NEST), P_FACING, SOUTH));
            for (int bees = 2 + r.next_int(2); bees > 0; bees--) r.next_int(599);
            return;
        }
    }
    MCCUDA_HD_FN void cocoa(float chance) {
        if (r.next_float() >= chance || !w.log_count) return;
        for (int i = 0; i < w.log_count && w.log_list[i].y - w.log_list[0].y <= 2; i++) for (int k = 0; k < 4; k++) {
            if (!(r.next_float() <= 0.25f)) continue;
            int d = side_of(k);
            Pos p = go(w.log_list[i], opposite(d));
            if (l.air(p)) put(p, state_with(state_with(block_state(BlockId::COCOA), P_AGE, r.next_int(3)), P_FACING, d));
        }
    }
    MCCUDA_HD_FN void creaking_heart(float chance) {
        if (!w.log_count || r.next_float() >= chance) return;
        int n = shuffled(w.log_list, w.log_count);
        for (int i = 0; i < n; i++) {
            bool inside = true;
            for (int d = 0; d < 6 && inside; d++) inside = l.in(go(w.shuffled[i], d), TAG_LOGS);
            if (!inside) continue;
            put(w.shuffled[i], state_with(state_with(block_state(BlockId::CREAKING_HEART), P_CREAKING_HEART_STATE, PropValue::CREAKING_HEART_STATE_DORMANT), P_NATURAL, 1));
            return;
        }
    }
    MCCUDA_HD static int vine(int d) { return state_with(block_state(BlockId::VINE), side_prop(d), 1); }
    MCCUDA_HD_FN void leave_vine(float chance) {
        constexpr int out[] = {WEST, EAST, NORTH, SOUTH};
        for (int i = 0; i < w.leaf_count; i++) for (int k = 0; k < 4; k++) {
            if (!(r.next_float() < chance)) continue;
            Pos p = go(w.leaf_list[i], out[k]);
            if (!l.air(p)) continue;
            int s = vine(opposite(out[k]));
            put(p, s);
            p = below(p);
            for (int left = 4; l.air(p) && left > 0; left--, p = below(p)) put(p, s);
        }
    }
    MCCUDA_HD_FN void trunk_vine() {
        constexpr int out[] = {WEST, EAST, NORTH, SOUTH};
        for (int i = 0; i < w.log_count; i++) for (int k = 0; k < 4; k++) {
            if (r.next_int(3) == 0) continue;
            Pos p = go(w.log_list[i], out[k]);
            if (l.air(p)) put(p, vine(opposite(out[k])));
        }
    }
    MCCUDA_HD void moss_hanger(Pos p) {
        int s = block_state(BlockId::PALE_HANGING_MOSS);
        while (l.air(below(p)) && !(r.next_float() < 0.5)) { put(p, state_with(s, P_TIP, 0)); p = below(p); }
        put(p, state_with(s, P_TIP, 1));
    }
    template <typename F> MCCUDA_HD_FN void pale_moss(float leaves, float trunk, float ground, F&& patch) {
        int n = shuffled(w.log_list, w.log_count);
        if (!n) return;
        Pos o = w.shuffled[0];
        for (int i = 1; i < n; i++) if (w.shuffled[i].y < o.y) o = w.shuffled[i];
        if (r.next_float() < ground) patch(above(o));
        for (int i = 0; i < w.log_count; i++) if (r.next_float() < trunk && l.air(below(w.log_list[i]))) moss_hanger(below(w.log_list[i]));
        for (int i = 0; i < w.leaf_count; i++) if (r.next_float() < leaves && l.air(below(w.leaf_list[i]))) moss_hanger(below(w.leaf_list[i]));
    }
    // The lowest trunk blocks, or roots if they go deeper; f gets each of the whole list
    MCCUDA_HD bool lowest_is_logs() const { return !w.root_count || (w.log_count && w.root_list[0].y == w.log_list[0].y); }
    template <typename F> MCCUDA_HD bool each_lowest(F&& f) {
        bool logs = lowest_is_logs();
        if (!(logs ? w.log_count : w.root_count)) return false;
        int y = logs ? w.log_list[0].y : w.root_list[0].y;
        if (logs) for (int i = 0; i < w.log_count && w.log_list[i].y == y; i++) f(w.log_list[i]);
        for (int i = 0; i < w.root_count && w.root_list[i].y == y; i++) f(w.root_list[i]);
        return true;
    }
    MCCUDA_HD_FN void ground_circle(Pos o, int what) {
        for (int x = -2; x <= 2; x++) for (int z = -2; z <= 2; z++) {
            if (iabs(x) == 2 && iabs(z) == 2) continue;
            for (int y = 2; y >= -3; y--) {
                Pos p = off(o, x, y, z);
                int s = maybe(what, l, r, p);
                if (s != NO_STATE) { put(p, s); break; }
                if (!l.air(p) && y < 0) break;
            }
        }
    }
    MCCUDA_HD_FN void alter_ground(int what) {
        each_lowest([&](Pos p) {
            ground_circle(off(p, -1, 0, -1), what); ground_circle(off(p, 2, 0, -1), what); ground_circle(off(p, -1, 0, 2), what); ground_circle(off(p, 2, 0, 2), what);
            for (int i = 0; i < 5; i++) {
                int at = r.next_int(64), x = at % 8, z = at / 8;
                if (x == 0 || x == 7 || z == 0 || z == 7) ground_circle(off(p, -3 + x, 0, -3 + z), what);
            }
        });
    }
    MCCUDA_HD_FN void place_on_ground(int tries, int radius, int height, int what) {
        int x0 = INT_MAX, x1 = INT_MIN, z0 = INT_MAX, z1 = INT_MIN, y = 0;
        if (!each_lowest([&](Pos p) { x0 = imin(x0, p.x); x1 = imax(x1, p.x); z0 = imin(z0, p.z); z1 = imax(z1, p.z); y = p.y; })) return;
        for (int i = 0; i < tries; i++) {
            Pos p;
            p.x = r.between(x0 - radius, x1 + radius); p.y = r.between(y - height, y + height); p.z = r.between(z0 - radius, z1 + radius);
            Pos up = above(p);
            if ((l.air(up) || l.block(up) == BlockId::VINE) && l.is(p, IS_SOLID_RENDER) && l.top(MOTION_BLOCKING_NO_LEAVES, p.x, p.z) <= up.y) put(up, provide(what, l, r, up));
        }
    }
    MCCUDA_HD_FN void attached_to_leaves(float chance, int radius, int height, int what, int empty, const int* dirs, int count) {
        int n = shuffled(w.leaf_list, w.leaf_count), kept = 0;
        Pos centre[256];
        for (int i = 0; i < n; i++) {
            Pos at = w.shuffled[i];
            int d = dirs[r.next_int(count)];
            Pos p = go(at, d);
            bool near = false;
            for (int k = 0; k < kept && !near; k++) near = iabs(p.x - centre[k].x) <= radius && iabs(p.z - centre[k].z) <= radius && iabs(p.y - centre[k].y) <= height;
            if (near || !(r.next_float() < chance)) continue;
            bool open = true;
            for (int k = 1; k <= empty && open; k++) open = l.air(go(at, d, k));
            if (!open) continue;
            if (kept < 256) centre[kept++] = p; else l.work->overflows++;
            put(p, provide(what, l, r, p));
        }
    }
    MCCUDA_HD_FN void attached_to_logs(float chance, int what, const int* dirs, int count) {
        int n = shuffled(w.log_list, w.log_count);
        for (int i = 0; i < n; i++) {
            Pos p = go(w.shuffled[i], dirs[r.next_int(count)]);
            if (r.next_float() <= chance && l.air(p)) put(p, provide(what, l, r, p));
        }
    }
    MCCUDA_HD bool shelf_place(Pos p) const {
        if (!l.is(p, IS_REPLACEABLE) || l.block(p) == BlockId::WATER) return false;
        for (int i = 0; i < 4; i++) if (l.block(go(p, side_of(i))) == BlockId::WATER) return false;
        return true;
    }
    MCCUDA_HD bool shelf_beside(Pos p) const { for (int i = 0; i < 4; i++) if (l.block(go(p, side_of(i))) == BlockId::SHELF_MUSHROOM) return true; return false; }
    MCCUDA_HD void shelf(Pos p, int d) { put(p, state_with(state_with(block_state(BlockId::SHELF_MUSHROOM), P_AGE, r.next_int(2)), P_FACING, d)); }
    MCCUDA_HD_FN void shelf_mushroom(float chance) {
        if (r.next_float() >= chance || !w.log_count) return;
        Pos first = w.log_list[0], last = w.log_list[w.log_count - 1];
        if (first.y == last.y) {
            int d[2] = {first.x != last.x ? NORTH : EAST, first.x != last.x ? SOUTH : WEST};
            for (int i = 0; i < w.log_count; i++) for (int k = 0; k < 2; k++) {
                if (r.next_float() > 0.25f) continue;
                Pos p = go(w.log_list[i], d[k]);
                if (shelf_place(p) && !shelf_beside(p) && !shelf_beside(w.log_list[i])) shelf(p, d[k]);
            }
            return;
        }
        int a = r.side(), d[2] = {a, clockwise(a)};
        for (int i = 0; i < w.log_count; i++) {
            int up = w.log_list[i].y - first.y;
            if (up < 1 || up > 4) continue;
            for (int k = 0; k < 2; k++) {
                if (r.next_float() > 0.25f) continue;
                Pos p = go(w.log_list[i], d[k]);
                if (!shelf_place(p) || l.block(below(p)) == BlockId::SHELF_MUSHROOM) continue;
                shelf(p, d[k]);
                break;
            }
        }
    }
};

// ---------------------------------------------------------------------------------------------------- once it stands

struct TreeBox {
    uint64_t* bits;
    Pos low, high;
    int nx, ny, nz;
    MCCUDA_HD int index(Pos p) const { return ((p.y - low.y) * nz + p.z - low.z) * nx + p.x - low.x; }
    MCCUDA_HD bool inside(Pos p) const { return p.x >= low.x && p.x <= high.x && p.y >= low.y && p.y <= high.y && p.z >= low.z && p.z <= high.z; }
    MCCUDA_HD bool full(Pos p) const { if (!inside(p)) return false; int i = index(p); return bits[i >> 6] >> (i & 63) & 1; }
    MCCUDA_HD void fill(Pos p) { int i = index(p); bits[i >> 6] |= 1ull << (i & 63); }
};

// Every face of a set of blocks that looks out of it: the block, then its neighbour, take the shape the other asks for
MCCUDA_HD_FN void shape_face(FeatureLevel& l, Pos p, int d) {
    Pos q = go(p, d);
    int s = l.at(p), n = l.at(q), now = update_shape(l, s, p, d, n);
    if (now != s) l.set(p, now);
    int next = update_shape(l, n, q, opposite(d), now);
    if (next != n) l.set(q, next);
}
MCCUDA_HD_FN void shape_edges(FeatureLevel& l, const TreeBox& b) {
    auto line = [&](Pos p, int back, int n) {
        bool last = false;
        for (int i = 0; i <= n; i++, p = go(p, opposite(back))) {
            bool full = i < n && b.full(p);
            if (full && !last) shape_face(l, p, back);
            if (last && !full) shape_face(l, go(p, back), opposite(back));
            last = full;
        }
    };
    for (int x = 0; x < b.nx; x++) for (int y = 0; y < b.ny; y++) line(off(b.low, x, y, 0), NORTH, b.nz);
    for (int z = 0; z < b.nz; z++) for (int x = 0; x < b.nx; x++) line(off(b.low, x, 0, z), DOWN, b.ny);
    for (int y = 0; y < b.ny; y++) for (int z = 0; z < b.nz; z++) line(off(b.low, 0, y, z), WEST, b.nx);
}

MCCUDA_HD_FN void Tree::settle() {
    TreeBox b{w.box, {INT_MAX, INT_MAX, INT_MAX}, {INT_MIN, INT_MIN, INT_MIN}, 0, 0, 0};
    auto reach = [&](Pos p) {
        b.low = {imin(b.low.x, p.x), imin(b.low.y, p.y), imin(b.low.z, p.z)};
        b.high = {imax(b.high.x, p.x), imax(b.high.y, p.y), imax(b.high.z, p.z)};
    };
    w.roots.each(reach); w.trunks.each(reach); w.leaves.each(reach);
    for (int i = 0; i < w.added_count; i++) reach(w.added[i]);
    b.nx = b.high.x - b.low.x + 1; b.ny = b.high.y - b.low.y + 1; b.nz = b.high.z - b.low.z + 1;
    if (b.nx * b.ny * b.nz > TREE_BOX) { l.work->overflows++; return; }
    for (int i = 0; i < (b.nx * b.ny * b.nz + 63) / 64; i++) w.box[i] = 0;
    auto fill = [&](Pos p) { b.fill(p); };
    int n = 0;
    w.trunks.each([&](Pos p) { b.fill(p); w.queue[0][n++] = p; });
    w.roots.each(fill);
    for (int i = 0; i < w.added_count; i++) b.fill(w.added[i]);
    // Leaves learn how far the nearest log is
    for (int far = 1; n > 0; far++) {
        Pos* from = w.queue[(far - 1) & 1], *to = w.queue[far & 1];
        int m = 0;
        for (int i = 0; i < n; i++) for (int d = 0; d < 6; d++) {
            Pos p = go(from[i], d);
            if (!b.inside(p) || b.full(p)) continue;
            int s = l.at(p), was = block_in(TAG_PREVENTS_NEARBY_LEAF_DECAY, state_block(s)) ? 0 : state_get(s, P_DISTANCE);
            if (was < far) continue;
            l.set(p, state_with(s, P_DISTANCE, far));
            b.fill(p);
            if (far + 1 < 7) { if (m < TREE) to[m++] = p; else l.work->overflows++; }
        }
        n = m;
    }
    w.leaves.each(fill);
    shape_edges(l, b);
}

// dress: what comes on the tree, a function of a TreeDecorator
template <typename F> MCCUDA_HD_FN bool place_tree(FeatureLevel& l, FeatureRandom& r, Pos o, const TreeShape& c, F&& dress) {
    TreeWork& w = l.work->tree;
    w.roots.clear(); w.trunks.clear(); w.leaves.clear();
    w.foliage_count = w.added_count = 0;
    Tree tree{l, r, w, c};
    if (!tree.build(o) || (!w.trunks.count && !w.leaves.count)) return false;
    w.root_count = by_height(w.roots, w.root_list); w.log_count = by_height(w.trunks, w.log_list); w.leaf_count = by_height(w.leaves, w.leaf_list);
    TreeDecorator d{l, r, w};
    dress(d);
    tree.settle();
    return true;
}

// ---------------------------------------------------------------------------------------------------- fallen trees

template <typename S, typename F> MCCUDA_HD_FN bool place_fallen_tree(FeatureLevel& l, FeatureRandom& r, Pos o, int log, int length_id, S&& on_stump, F&& on_log) {
    TreeWork& w = l.work->tree;
    TreeDecorator dress{l, r, w};
    w.root_count = w.leaf_count = w.added_count = 0;
    l.set(o, provide(log, l, r, o));
    w.log_list[0] = o; w.log_count = 1;
    on_stump(dress);
    int d = r.side(), length = number(length_id, r) - 2;
    Pos p = above(go(o, d, 2 + r.next_int(2)));
    auto on_ground = [&](Pos q) { return sturdy(l, below(q), UP); };
    for (int i = 0; i < 6 && !(tree_place(l.at(p)) && on_ground(p)); i++) p = below(p);
    for (int i = 0, gap = 0; i < length; i++) {
        Pos q = go(p, d, i);
        if (!tree_place(l.at(q))) return true;
        gap = on_ground(q) ? 0 : gap + 1;
        if (gap > 2) return true;
    }
    w.trunks.clear();
    for (int i = 0; i < length; i++) { Pos q = go(p, d, i); l.set(q, state_with(provide(log, l, r, q), P_AXIS, axis_of(d))); w.trunks.add(q); }
    w.log_count = by_height(w.trunks, w.log_list);
    on_log(dress);
    return true;
}

// ---------------------------------------------------------------------------------------------------- mushrooms and fungi

MCCUDA_HD void put_mushroom(FeatureLevel& l, Pos p, int s) { if (l.air(p) || l.in(p, TAG_REPLACEABLE_BY_MUSHROOMS)) l.set(p, s); }
MCCUDA_HD_FN bool place_huge_mushroom(FeatureLevel& l, FeatureRandom& r, Pos o, int cap, int stem, int far, int on, bool red) {
    int tall = r.next_int(3) + 4;
    if (r.next_int(12) == 0) tall *= 2;
    if (o.y < l.low + 1 || o.y + tall + 1 > l.top_y() || !test(on, l, below(o))) return false;
    for (int y = 0; y <= tall; y++) {
        int m = red || y <= 3 ? 0 : far;            // the red one is asked about with a height of -1, so its cap is not looked at
        for (int x = -m; x <= m; x++) for (int z = -m; z <= m; z++) { Pos p = off(o, x, y, z); if (!l.air(p) && !l.in(p, TAG_LEAVES)) return false; }
    }
    auto capped = [&](int w, int e, int n, int s) {
        return state_with(state_with(state_with(state_with(provide(cap, l, r, o), P_WEST, w), P_EAST, e), P_NORTH, n), P_SOUTH, s);
    };
    for (int y = red ? tall - 3 : tall; y <= tall; y++) {
        int m = red && y == tall ? far - 1 : far, middle = far - 2;
        for (int x = -m; x <= m; x++) for (int z = -m; z <= m; z++) {
            bool ex = x == -m || x == m, ez = z == -m || z == m;
            if (red) {
                if (y < tall && ex == ez) continue;
                put_mushroom(l, off(o, x, y, z), state_with(capped(x < -middle, x > middle, z < -middle, z > middle), P_UP, y >= tall - 1));
            } else if (!ex || !ez) {
                put_mushroom(l, off(o, x, y, z), capped(x == -m || (ez && x == 1 - m), x == m || (ez && x == m - 1), z == -m || (ex && z == 1 - m), z == m || (ex && z == m - 1)));
            }
        }
    }
    for (int y = 0; y < tall; y++) put_mushroom(l, off(o, 0, y, 0), provide(stem, l, r, o));
    return true;
}

MCCUDA_HD_FN void hang_weeping_vines(FeatureLevel& l, FeatureRandom& r, Pos hat) {
    Pos p = below(hat);
    if (!l.air(p)) return;
    int tall = r.between(1, 5);
    if (r.next_int(7) == 0) tall *= 2;
    for (int i = 0; i <= tall; i++, p = below(p)) {
        if (!l.air(p)) continue;
        if (i == tall || !l.air(below(p))) { l.set(p, state_with(block_state(BlockId::WEEPING_VINES), P_AGE, r.between(23, 25))); return; }
        l.set(p, block_state(BlockId::WEEPING_VINES_PLANT));
    }
}
MCCUDA_HD_FN bool place_huge_fungus(FeatureLevel& l, FeatureRandom& r, Pos o, int base, int stem, int hat, int decor, int through, int depth) {
    if (l.block(below(o)) != base) return false;
    int tall = r.between(4, 13);
    if (r.next_int(12) == 0) tall *= 2;
    if (o.y + tall + 1 >= depth) return false;
    int huge = r.next_float() < 0.06f ? 1 : 0;
    bool vines = state_block(hat) == BlockId::NETHER_WART_BLOCK;
    l.set(o, AIR_STATE);
    for (int x = -huge; x <= huge; x++) for (int z = -huge; z <= huge; z++) for (int y = 0; y < tall; y++) {
        Pos p = off(o, x, y, z);
        if ((l.is(p, IS_REPLACEABLE) || test(through, l, p)) && (!(huge && x != 0 && z != 0) || r.next_float() < 0.1f)) l.set(p, stem);
    }
    int hat_tall = imin(r.next_int(1 + tall / 3) + 5, tall), from = tall - hat_tall;
    auto put = [&](Pos p, float decors, float hats, float hangs) {
        if (r.next_float() < decors) l.set(p, decor);
        else if (r.next_float() < hats) { l.set(p, hat); if (r.next_float() < hangs) hang_weeping_vines(l, r, p); }
    };
    for (int y = from; y <= tall; y++) {
        int m = y < tall - r.next_int(3) ? 2 : 1;
        if (hat_tall > 8 && y < from + 4) m = 3;
        m += huge;
        for (int x = -m; x <= m; x++) for (int z = -m; z <= m; z++) {
            Pos p = off(o, x, y, z);
            bool ex = x == -m || x == m, ez = z == -m || z == m, inside = !ex && !ez && y != tall;
            if (!l.is(p, IS_REPLACEABLE)) continue;
            if (y < from + 3) {
                if (inside) continue;
                if (l.block(below(p)) == state_block(hat)) l.set(p, hat);
                else if (r.next_float() < 0.15) { l.set(p, hat); if (vines && r.next_int(11) == 0) hang_weeping_vines(l, r, p); }
            } else if (inside) put(p, 0.1f, 0.2f, vines ? 0.1f : 0.0f);
            else if (ex && ez) put(p, 0.01f, 0.7f, vines ? 0.083f : 0.0f);
            else put(p, 5.0e-4f, 0.98f, vines ? 0.07f : 0.0f);
        }
    }
    return true;
}

// ---------------------------------------------------------------------------------------------------- crevasses

struct Crevasse { int width, length, footprint, search, column_search; float twist, taper, turn; int carve, fill, surface, filling, carvable, barrier; };
MCCUDA_HD_FN bool place_crevasse(FeatureLevel& l, FeatureRandom& r, Pos o, const Crevasse& c) {
    constexpr int SIDE = 48, HALF = SIDE / 2;       // decorations read one chunk around theirs at the most, and this one is seldom long
    struct Column { int16_t y, depth; uint16_t state; uint8_t on, kept; } grid[SIDE * SIDE];
    for (int i = 0; i < SIDE * SIDE; i++) grid[i].on = grid[i].kept = 0;
    auto at = [&](int x, int z) -> Column* { int a = x - o.x + HALF, b = z - o.z + HALF; return a >= 0 && b >= 0 && a < SIDE && b < SIDE ? &grid[a * SIDE + b] : nullptr; };
    int carve = number(c.carve, r);
    if (o.y <= l.low + carve) return false;
    int length = c.length / 2;
    float way = r.next_float() * 6.2831855f;
    int fill = number(c.fill, r);
    auto surface = [&](Pos& p, int range) {
        p.y += range / 2;
        bool open = l.air(above(p));
        for (int low = imax(l.low, p.y - range); p.y >= low; p.y--) {
            if (test(c.carvable, l, p) && open) return true;
            open = l.air(p);
        }
        return false;
    };
    for (int side = 0; side < 2; side++) {
        double x = o.x, z = o.z;
        float yaw = way + side * 3.1415927f, faster = 0.0f;
        int y = o.y;
        for (int step = 0; step < length; step++) {
            x += cos(static_cast<double>(yaw)); z += sin(static_cast<double>(yaw));
            float turn = static_cast<float>(r.next_gaussian()), much = r.next_float();
            faster = faster * 0.5f + turn * much * c.twist;
            yaw += faster * c.turn;
            Pos p{floor_i(x), y, floor_i(z)};
            if (!surface(p, c.search)) continue;
            float slim = 1.0f - static_cast<float>(step) / length * c.taper, radius = c.width * 0.5f * slim;
            if (radius < 0.5f) radius = 0.5f;
            int most = imax(static_cast<int>(carve * slim), 1), m = ceil_i(radius);
            for (int dx = -m; dx <= m; dx++) for (int dz = -m; dz <= m; dz++) {
                if (static_cast<double>(dx * dx + dz * dz) > radius * radius) continue;
                Column* k = at(p.x + dx, p.z + dz);
                if (!k) { l.work->overflows++; continue; }
                Pos q{p.x + dx, p.y, p.z + dz};
                if (k->on || !surface(q, c.column_search)) continue;
                int depth = 1;
                for (Pos u = below(q); depth < most && test(c.carvable, l, u); depth++) u = below(u);
                *k = {static_cast<int16_t>(q.y), static_cast<int16_t>(depth - 1), static_cast<uint16_t>(l.at(q)), 1, 0};
            }
            y = p.y;
        }
    }
    // Only what hangs together from the middle, with no steep step in it
    auto steep = [&](int x, int z) {
        for (int i = 0; i < 4; i++) { Column* n = at(x + step_x(side_of(i)), z + step_z(side_of(i))); if (n && n->on && iabs(n->y - at(x, z)->y) > 1) return true; }
        return false;
    };
    int16_t queue[SIDE * SIDE];
    int n = 0;
    if (at(o.x, o.z)->on && !steep(o.x, o.z)) { at(o.x, o.z)->kept = 1; queue[n++] = HALF * SIDE + HALF; }
    int lowest = INT_MAX;
    for (int i = 0; i < n; i++) {
        int x = queue[i] / SIDE - HALF + o.x, z = queue[i] % SIDE - HALF + o.z;
        lowest = imin(lowest, at(x, z)->y);
        for (int k = 0; k < 4; k++) {
            int nx = x + step_x(side_of(k)), nz = z + step_z(side_of(k));
            Column* m = at(nx, nz);
            if (!m || !m->on || m->kept || steep(nx, nz)) continue;
            m->kept = 1;
            queue[n++] = static_cast<int16_t>((nx - o.x + HALF) * SIDE + nz - o.z + HALF);
        }
    }
    if (n < c.footprint) return false;
    int level = imin(o.y - fill, lowest - 1);
    for (int i = 0; i < SIDE * SIDE; i++) {
        Column& k = grid[i];
        if (!k.kept) continue;
        Pos top{i / SIDE - HALF + o.x, k.y, i % SIDE - HALF + o.z};
        int bottom = k.y - k.depth;
        bool any = false;
        for (Pos p = top; p.y >= bottom; p = below(p)) {
            int with = maybe(c.filling, l, r, p);
            bool fills = with != NO_STATE && p.y <= level;
            if (!fills) {
                bool wet = false;
                for (int d = 2; d < 6 && !wet; d++) wet = fluid_of(l.at(go(p, d))) != 0;
                if (wet) break;
                with = AIR_STATE;
            }
            for (int d = 0; d < 4; d++) {
                Pos q = go(p, side_of(d));
                if (test(c.barrier, l, q)) continue;
                Column* m = at(q.x, q.z);
                if ((!m || !m->kept || p.y < m->y - m->depth || p.y > m->y) && l.block(q) != state_block(with)) l.set(q, k.state);
            }
            l.set(p, with);
            if (fills && p.y == bottom && !test(c.barrier, l, below(p)) && l.block(below(p)) != state_block(with)) l.set(below(p), k.state);
            any = true;
        }
        int s = any ? maybe(c.surface, l, r, top) : NO_STATE;
        if (s != NO_STATE) l.set(top, s);
    }
    return true;
}

} // namespace mccuda
