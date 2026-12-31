#pragma once
// What Minecraft 26.4.1 adds to the ground of a chunk once its neighbours have theirs: ores, trees, plants... Each decoration has its own
// random numbers, drawn in the game's order; the places and the lists come from the game's data (generated/feature_table.hpp).
#include "mccuda/terrain.hpp"
#include "mccuda/block_states.hpp"
#include "mccuda/java_hash_set.hpp"
#include "mccuda/generated/block_sets.hpp"

namespace mccuda {

// WorldgenRandom: java.util.Random's way of making numbers, over xoroshiro bits
struct FeatureRandom {
    Xoroshiro128PP x;
    MCCUDA_HD void set_seed(uint64_t seed) {
        uint64_t lo = seed ^ 0x6A09E667F3BCC909ULL;
        x = {Xoroshiro128PP::splitmix64(lo), Xoroshiro128PP::splitmix64(lo + 0x9E3779B97F4A7C15ULL)};
    }
    MCCUDA_HD int32_t next(int bits) { return static_cast<int32_t>(x.next_u64() >> (64 - bits)); }
    MCCUDA_HD int next_int(int bound) {
        if ((bound & (bound - 1)) == 0) return static_cast<int>((static_cast<int64_t>(bound) * next(31)) >> 31);
        int32_t sample, modulo;
        do { sample = next(31); modulo = sample % bound; } while (static_cast<int32_t>(static_cast<uint32_t>(sample - modulo) + static_cast<uint32_t>(bound - 1)) < 0);
        return modulo;
    }
    MCCUDA_HD int between(int low, int high) { return next_int(high - low + 1) + low; }
    MCCUDA_HD uint64_t next_long() { uint64_t hi = static_cast<uint64_t>(static_cast<int64_t>(next(32))) << 32; return hi + static_cast<uint64_t>(static_cast<int64_t>(next(32))); }
    MCCUDA_HD float next_float() { return static_cast<float>(next(24)) * 5.9604645e-8f; }
    MCCUDA_HD double next_double() { int64_t hi = static_cast<int64_t>(next(26)) << 27; return static_cast<double>(hi + next(27)) * 1.1102230246251565e-16; }
    MCCUDA_HD uint64_t decoration_seed(uint64_t seed, int x0, int z0) {
        set_seed(seed);
        uint64_t a = next_long() | 1u, b = next_long() | 1u;
        return (static_cast<uint64_t>(static_cast<int64_t>(x0)) * a + static_cast<uint64_t>(static_cast<int64_t>(z0)) * b) ^ seed;
    }
    MCCUDA_HD bool next_boolean() { return next(1) != 0; }
    MCCUDA_HD float between_f(float low, float high) { return next_float() * (high - low) + low; }
    MCCUDA_HD int direction() { return next_int(6); }
    MCCUDA_HD int side();
    // Two at a time, the second kept for the next call, even when a new seed comes in between
    double kept = 0.0;
    bool has_kept = false;
    MCCUDA_HD_FN double next_gaussian() {
        if (has_kept) { has_kept = false; return kept; }
        double a, b, d;
        do { a = 2.0 * next_double() - 1.0; b = 2.0 * next_double() - 1.0; d = a * a + b * b; } while (d >= 1.0 || d == 0.0);
        double m = sqrt(-2.0 * log(d) / d);
        kept = b * m; has_kept = true;
        return a * m;
    }
    template <typename T> MCCUDA_HD void shuffle(T* list, int n) {
        for (int i = n; i > 1; i--) { int k = next_int(i); T v = list[i - 1]; list[i - 1] = list[k]; list[k] = v; }
    }
};

// The four sides in the order the game goes round them, and one of them at random
MCCUDA_HD int side_of(int i) { constexpr int s[] = {NORTH, EAST, SOUTH, WEST}; return s[i]; }
MCCUDA_HD int FeatureRandom::side() { return side_of(next_int(4)); }
MCCUDA_HD int opposite(int d) { return d ^ 1; }
MCCUDA_HD int clockwise(int d) { constexpr int s[] = {DOWN, UP, EAST, WEST, NORTH, SOUTH}; return s[d]; }
MCCUDA_HD int counter_clockwise(int d) { return opposite(clockwise(d)); }
MCCUDA_HD int axis_of(int d) { return d < 2 ? AXIS_Y : d < 4 ? AXIS_Z : AXIS_X; }
MCCUDA_HD int step_x(int d) { return d == EAST ? 1 : d == WEST ? -1 : 0; }
MCCUDA_HD int step_z(int d) { return d == SOUTH ? 1 : d == NORTH ? -1 : 0; }
MCCUDA_HD int step_y(int d) { return d == UP ? 1 : d == DOWN ? -1 : 0; }
MCCUDA_HD Pos go(Pos p, int d, int n = 1) { return {p.x + step_x(d) * n, p.y + step_y(d) * n, p.z + step_z(d) * n}; }
MCCUDA_HD Pos off(Pos p, int x, int y, int z) { return {p.x + x, p.y + y, p.z + z}; }
MCCUDA_HD BlockProp side_prop(int d) { constexpr BlockProp s[] = {P_DOWN, P_UP, P_NORTH, P_SOUTH, P_WEST, P_EAST}; return s[d]; }

// The random numbers of the region itself, apart from the decorations': xoroshiro's in the Overworld, java.util.Random's in the others
struct RegionRandom {
    bool legacy;
    Xoroshiro128PP x;
    LegacyRandomSource old;
    MCCUDA_HD bool next_boolean() { return legacy ? old.next_bits(1) != 0 : (x.next_u64() & 1) != 0; }
    MCCUDA_HD float next_float() { return (legacy ? old.next_bits(24) : static_cast<int>(x.next_u64() >> 40)) * 5.9604645e-8f; }
    MCCUDA_HD int next_int(int bound) {
        if (legacy) return old.next_int(bound);
        uint32_t b = static_cast<uint32_t>(bound);
        uint64_t m = (x.next_u64() & 0xffffffffull) * b;
        if (static_cast<uint32_t>(m) < b) for (uint32_t least = (0u - b) % b; static_cast<uint32_t>(m) < least;) m = (x.next_u64() & 0xffffffffull) * b;
        return static_cast<int>(m >> 32);
    }
};

enum HeightKind { OCEAN_FLOOR_WG, WORLD_SURFACE_WG, OCEAN_FLOOR, WORLD_SURFACE, MOTION_BLOCKING, MOTION_BLOCKING_NO_LEAVES, HEIGHT_KINDS };

constexpr int AIR_STATE = 0;

struct FeatureWork;
struct StructureData;
struct PieceWork;

// A rectangle of chunks being decorated, in the game's own block states. Heights: the first free y above the column; the two WG ones stay as
// the ground left them.
struct FeatureLevel {
    const TerrainState* t;
    int dim, x0, z0, nx, nz;                    // in chunks
    int low, height, sea;
    uint16_t* states;                           // chunk after chunk (x first), [y][z][x] in each
    int16_t* heights;                           // [chunk][kind][z][x]
    ChunkBiomes* biomes;
    FeatureWork* work;
    int cx, cz;                                 // the chunk whose turn it is: it writes there and in the eight around
    RegionRandom own;
    const StructureData* made = nullptr;        // what buildings are made of
    PieceWork* pieces = nullptr;
    struct Buildings* buildings = nullptr;     // the starts that reach the chunks, none without structures

    MCCUDA_HD int chunk(int x, int z) const { return ((z >> 4) - z0) * nx + (x >> 4) - x0; }
    MCCUDA_HD bool known(int x, int z) const { int a = (x >> 4) - x0, b = (z >> 4) - z0; return a >= 0 && b >= 0 && a < nx && b < nz; }
    MCCUDA_HD size_t index(int x, int y, int z) const { return (static_cast<size_t>(chunk(x, z)) * height + (y - low)) * 256 + (z & 15) * 16 + (x & 15); }
    MCCUDA_HD bool outside(int y) const { return y < low || y >= low + height; }
    MCCUDA_HD int top_y() const { return low + height - 1; }
    MCCUDA_HD int at(Pos p) const { return outside(p.y) || !known(p.x, p.z) ? static_cast<int>(block_state(BlockId::VOID_AIR)) : states[index(p.x, p.y, p.z)]; }
    MCCUDA_HD int block(Pos p) const { return state_block(at(p)); }
    MCCUDA_HD bool is(Pos p, int flag) const { return state_is(at(p), flag); }
    MCCUDA_HD bool air(Pos p) const { return is(p, IS_AIR); }
    MCCUDA_HD bool in(Pos p, int set) const { return block_in(set, block(p)); }
    MCCUDA_HD bool may_write(int x, int z) const { int a = (x >> 4) - cx, b = (z >> 4) - cz; return a >= -1 && a <= 1 && b >= -1 && b <= 1; }
    MCCUDA_HD int top(HeightKind k, int x, int z) const { return known(x, z) ? heights[(chunk(x, z) * HEIGHT_KINDS + k) * 256 + (z & 15) * 16 + (x & 15)] : low; }
    MCCUDA_HD int biome(Pos p) const {
        int y = p.y < low ? low : p.y >= low + height ? low + height - 1 : p.y;     // above the sky: as the last block
        return block_biome(*t, biomes[chunk(p.x, p.z)], p.x, y, p.z);
    }
    // Whether it may: a decoration reaches one chunk away and no further
    MCCUDA_HD_FN bool set(Pos p, int state) {
        if (!may_write(p.x, p.z)) return false;
        if (outside(p.y)) return true;
        states[index(p.x, p.y, p.z)] = static_cast<uint16_t>(state);
        for (int k = 0; k < 4; k++) {
            int16_t& h = heights[(chunk(p.x, p.z) * HEIGHT_KINDS + OCEAN_FLOOR + k) * 256 + (p.z & 15) * 16 + (p.x & 15)];
            if (p.y <= h - 2) continue;
            if (state_is(state, IS_TOP_OCEAN_FLOOR + k)) { if (p.y >= h) h = static_cast<int16_t>(p.y + 1); }
            else if (h - 1 == p.y) {
                int y = p.y - 1;
                while (y >= low && !state_is(states[index(p.x, y, p.z)], IS_TOP_OCEAN_FLOOR + k)) y--;
                h = static_cast<int16_t>(y + 1);
            }
        }
        return true;
    }
};

MCCUDA_HD double lerp_d(double a, double from, double to) { return from + a * (to - from); }
MCCUDA_HD int floor_i(double v) { return static_cast<int>(floor(v)); }
MCCUDA_HD int ceil_i(double v) { return static_cast<int>(ceil(v)); }

MCCUDA_HD int clamp_i(int v, int low, int high) { return v < low ? low : v > high ? high : v; }
MCCUDA_HD int minus(FeatureRandom& r, int bound) { int a = r.next_int(bound); return a - r.next_int(bound); }
MCCUDA_HD int plus(FeatureRandom& r, int a, int b) { int v = r.between(0, a); return v + r.between(0, b); }
MCCUDA_HD int height_uniform(FeatureRandom& r, int low, int high) { return low > high ? low : r.between(low, high); }
MCCUDA_HD int height_trapezoid(FeatureRandom& r, int low, int high, int flat) {
    int range = high - low;
    if (range < 0) return low;
    if (flat >= range) return r.between(low, high);
    int first = (range - flat) / 2;
    return low + plus(r, range - first, first);
}
MCCUDA_HD int height_low(FeatureRandom& r, int low, int high, int inner) {
    if (high - low - inner + 1 <= 0) return low;
    int limit = r.next_int(high - low - inner + 1);
    return r.next_int(limit + inner) + low;
}
MCCUDA_HD int some_int(FeatureRandom& r, int low, int high) { return low >= high ? low : r.next_int(high - low + 1) + low; }
MCCUDA_HD int height_very_low(FeatureRandom& r, int low, int high, int inner) {
    if (high - low - inner + 1 <= 0) return low;
    int a = some_int(r, low + inner, high), b = some_int(r, low, a - 1);
    return some_int(r, low, b - 1 + inner);
}

MCCUDA_HD_FN int ore_target(int list, int block, int y);          // what an ore puts in the place of a block, NO_STATE: nothing

MCCUDA_HD bool ore_in_the_open(const FeatureLevel& l, FeatureRandom& r, float discard, int x, int y, int z) {
    if (discard <= 0.0f || (discard < 1.0f && r.next_float() >= discard)) return false;
    return l.air({x, y - 1, z}) || l.air({x, y + 1, z}) || l.air({x, y, z - 1}) || l.air({x, y, z + 1}) || l.air({x - 1, y, z}) || l.air({x + 1, y, z});
}

// Whether it put anything
MCCUDA_HD_FN bool place_ore(FeatureLevel& l, FeatureRandom& r, Pos o, int list, int size, float discard) {
    float dir = r.next_float() * 3.14159265358979323846f;
    float spread = static_cast<float>(size) / 8.0f;
    int radius = ceil_i((static_cast<float>(size) / 16.0f * 2.0f + 1.0f) / 2.0f), wide = ceil_i(spread);
    double s = sin(static_cast<double>(dir)) * spread, c = cos(static_cast<double>(dir)) * spread;
    double ax = o.x + s, bx = o.x - s, az = o.z + c, bz = o.z - c;
    double ay = o.y + r.next_int(3) - 2, by = o.y + r.next_int(3) - 2;
    int x0 = o.x - wide - radius, y0 = o.y - 2 - radius, z0 = o.z - wide - radius, n = 2 * (wide + radius);
    bool any = false;
    for (int x = x0; x < x0 + n && !any; x++) for (int z = z0; z < z0 + n && !any; z++) any = l.top(OCEAN_FLOOR_WG, x, z) >= y0;
    if (!any) return false;
    double data[64][4], most = 0.0;
    for (int i = 0; i < size; i++) {
        float step = static_cast<float>(i) / static_cast<float>(size);
        data[i][0] = lerp_d(step, ax, bx); data[i][1] = lerp_d(step, ay, by); data[i][2] = lerp_d(step, az, bz);
        double ss = r.next_double() * size / 16.0;
        data[i][3] = (static_cast<double>(game_sin(3.14159265358979323846f * step) + 1.0f) * ss + 1.0) / 2.0;
        if (data[i][3] > most) most = data[i][3];
    }
    double apart = sqrt((bx - ax) * (bx - ax) + (by - ay) * (by - ay) + (bz - az) * (bz - az)) / size;
    for (int i = 0; i < size - 1; i++) {
        double ri = data[i][3];
        if (ri <= 0.0) continue;
        for (int j = i + 1; j < size; j++) {
            double rj = data[j][3];
            if (rj <= 0.0) continue;
            double dist = (j - i) * apart, dr = ri - rj;
            if (dr * dr > dist * dist) {
                if (!(dr > 0.0)) { data[i][3] = -1.0; break; }
                data[j][3] = -1.0;
            }
            if (dist > most) break;
        }
    }
    constexpr int WIDEST = 2 * (8 + 5);
    int16_t from[WIDEST * WIDEST], to[WIDEST * WIDEST];
    for (int i = 0; i < n * n; i++) { from[i] = 32767; to[i] = -32768; }
    int low = l.low, high = l.low + l.height - 1;
    for (int i = 0; i < size; i++) {
        double rad = data[i][3], xx = data[i][0], yy = data[i][1], zz = data[i][2];
        if (rad < 0.0) continue;
        int xa = floor_i(xx - rad), za = floor_i(zz - rad), xb = floor_i(xx + rad), zb = floor_i(zz + rad);
        if (xa < x0) xa = x0;
        if (za < z0) za = z0;
        if (xb > x0 + n - 1) xb = x0 + n - 1;
        if (xb < xa) xb = xa;
        if (zb > z0 + n - 1) zb = z0 + n - 1;
        if (zb < za) zb = za;
        for (int x = xa; x <= xb; x++) {
            double dx = x + 0.5 - xx, left = rad * rad - dx * dx;
            if (left <= 0.0) continue;
            for (int z = za; z <= zb; z++) {
                double dz = z + 0.5 - zz, rest = left - dz * dz;
                if (rest <= 0.0) continue;
                double half = sqrt(rest);
                int ya = floor_i(yy - 0.5 - half) + 1, yb = ceil_i(yy - 0.5 + half) - 1;
                if (ya < low) ya = low;
                if (yb > high) yb = high;
                if (ya > yb) continue;
                int k = (x - x0) * n + z - z0;
                if (ya < from[k]) from[k] = static_cast<int16_t>(ya);
                if (yb > to[k]) to[k] = static_cast<int16_t>(yb);
            }
        }
    }
    any = false;
    for (int x = x0; x < x0 + n; x++) for (int z = z0; z < z0 + n; z++) {
        int k = (x - x0) * n + z - z0;
        if (from[k] == 32767 || !l.may_write(x, z)) continue;
        for (int y = from[k]; y <= to[k]; y++) {
            size_t at = l.index(x, y, z);
            int put = ore_target(list, state_block(l.states[at]), y);
            if (put == NO_STATE || ore_in_the_open(l, r, discard, x, y, z)) continue;
            l.states[at] = static_cast<uint16_t>(put);      // straight into the chunk: heights are not told
            any = true;
        }
    }
    return any;
}

MCCUDA_HD int java_round(float v) { return static_cast<int>(floor(static_cast<double>(v) + 0.5)); }

MCCUDA_HD_FN bool place_scattered_ore(FeatureLevel& l, FeatureRandom& r, Pos o, int list, int size, float discard) {
    int tries = r.next_int(size + 1);
    for (int i = 0; i < tries; i++) {
        float far = static_cast<float>(i < 7 ? i : 7);
        int d[3];
        for (int k = 0; k < 3; k++) { float a = r.next_float(); d[k] = java_round((a - r.next_float()) * far); }
        int x = o.x + d[0], y = o.y + d[1], z = o.z + d[2];
        int put = ore_target(list, l.block({x, y, z}), y);
        if (put == NO_STATE || ore_in_the_open(l, r, discard, x, y, z)) continue;
        l.set({x, y, z}, put);
    }
    return true;
}

} // namespace mccuda

#include "mccuda/block_rules.hpp"
#include "mccuda/feature_kinds.hpp"
#include "mccuda/shape_rules.hpp"
#include "mccuda/trees.hpp"
#include "mccuda/templates.hpp"
#include "mccuda/generated/feature_table.hpp"
#include "mccuda/generated/structure_rules.hpp"
#include "mccuda/building.hpp"

namespace mccuda {

MCCUDA_HD int height_kinds(int state) {
    int k = static_cast<int>(state_flags(state) >> IS_TOP_OCEAN_FLOOR & 15);
    return (k & 3) | k << 2;        // OCEAN_FLOOR_WG and WORLD_SURFACE_WG ask the same as their final ones
}

// Heights of a chunk as its ground is, and its biomes; called before anything is added
MCCUDA_HD_FN void feature_ready(FeatureLevel& l, int chunk) {
    find_present(*l.t, l.biomes[chunk]);
    for (int c = 0; c < 256; c++) {
        int found = 0;
        int16_t* h = l.heights + chunk * HEIGHT_KINDS * 256 + c;
        for (int k = 0; k < HEIGHT_KINDS; k++) h[k * 256] = static_cast<int16_t>(l.low);
        for (int y = l.height - 1; y >= 0 && found != (1 << HEIGHT_KINDS) - 1; y--) {
            int kinds = height_kinds(l.states[(static_cast<size_t>(chunk) * l.height + y) * 256 + c]) & ~found;
            for (int k = 0; k < HEIGHT_KINDS; k++) if (kinds >> k & 1) h[k * 256] = static_cast<int16_t>(l.low + y + 1);
            found |= kinds;
        }
    }
}

// A section (16 blocks high) holding nothing but air reads as plain air to the game, whatever kind of air was written there
MCCUDA_HD_FN void settle_air(uint16_t* states, int height) {
    for (int low = 0; low < height; low += 16) {
        uint16_t* s = states + static_cast<size_t>(low) * 256;
        int i = 0;
        while (i < 4096 && state_is(s[i], IS_AIR)) i++;
        if (i == 4096) for (i = 0; i < 4096; i++) s[i] = static_cast<uint16_t>(block_state(BlockId::AIR));
    }
}

MCCUDA_HD_FN void feature_work(FeatureWork& w, const TerrainState& t) {
    Xoroshiro128PP r = t.ow_root.from_hash("minecraft:worldgen_region_random");
    w.region = XoroshiroPositional::fork(r);
    LegacyRandomSource o = t.ne_root.from_hash("minecraft:worldgen_region_random");
    w.old_region = LegacyPositional::fork(o);
    feature_noises(w, static_cast<uint64_t>(t.seed));
    w.overflows = 0;
}

// only: a bit for each decoration that may run (all of them: 0)
MCCUDA_HD_FN void decorate_chunk(FeatureLevel& l, int cx, int cz, const uint64_t* only) {
    l.cx = cx; l.cz = cz;
    uint64_t near[2] = {0, 0};
    for (int z = cz - 1; z <= cz + 1; z++) for (int x = cx - 1; x <= cx + 1; x++) {
        const ChunkBiomes& b = l.biomes[(z - l.z0) * l.nx + x - l.x0];
        near[0] |= b.present[0]; near[1] |= b.present[1];
    }
    l.own = {l.dim != 0, random_at(l.work->region, cx * 16, 0, cz * 16), random_at(l.work->old_region, cx * 16, 0, cz * 16)};
    FeatureRandom r;
    uint64_t seed = r.decoration_seed(static_cast<uint64_t>(l.t->seed), cx * 16, cz * 16);
    int f = feature_first(l.dim);
    for (int step = 0; step < 11; step++) {
        if (l.buildings) place_step(l, r, seed, step);        // the buildings of a step, then its decorations
        for (; f < feature_first(l.dim + 1); f++) {
            PlacedFeature p = placed_feature(f);
            if (p.step != step) break;
            if ((only && !(only[f >> 6] >> (f & 63) & 1)) || !((near[0] & p.biomes[0]) | (near[1] & p.biomes[1]))) continue;
            r.set_seed(seed + p.index + 10000 * p.step);
            run_feature(l, r, f, {cx * 16, l.low, cz * 16});
        }
    }
}

} // namespace mccuda
