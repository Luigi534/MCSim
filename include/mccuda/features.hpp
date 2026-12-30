#pragma once
// What Minecraft 26.4.1 adds to the ground of a chunk once its neighbours have theirs: ores, trees, plants... Each decoration has its own
// random numbers, drawn in the game's order; the places and the lists come from the game's data (generated/feature_table.hpp).
#include "mccuda/terrain.hpp"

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
};

struct Pos { int x, y, z; };

enum HeightKind { OCEAN_FLOOR_WG, WORLD_SURFACE_WG, OCEAN_FLOOR, WORLD_SURFACE, MOTION_BLOCKING, MOTION_BLOCKING_NO_LEAVES, HEIGHT_KINDS };

// A rectangle of chunks being decorated. Heights: the first free y above the column; the two WG ones stay as the ground left them.
struct FeatureLevel {
    const TerrainState* t;
    int dim, x0, z0, nx, nz;                    // in chunks
    int low, height, sea;
    uint16_t* blocks;                           // chunk after chunk (x first), [y][z][x] in each
    uint8_t* metas;
    int16_t* heights;                           // [chunk][kind][z][x]
    ChunkBiomes* biomes;
    int cx, cz;                                 // the chunk whose turn it is: it writes there and in the eight around

    MCCUDA_HD int chunk(int x, int z) const { return ((z >> 4) - z0) * nx + (x >> 4) - x0; }
    MCCUDA_HD size_t index(int x, int y, int z) const { return (static_cast<size_t>(chunk(x, z)) * height + (y - low)) * 256 + (z & 15) * 16 + (x & 15); }
    MCCUDA_HD bool outside(int y) const { return y < low || y >= low + height; }
    MCCUDA_HD uint16_t block(int x, int y, int z) const { return outside(y) ? static_cast<uint16_t>(BlockId::AIR) : blocks[index(x, y, z)]; }
    MCCUDA_HD bool may_write(int x, int z) const { int a = (x >> 4) - cx, b = (z >> 4) - cz; return a >= -1 && a <= 1 && b >= -1 && b <= 1; }
    MCCUDA_HD int top(HeightKind k, int x, int z) const { return heights[(chunk(x, z) * HEIGHT_KINDS + k) * 256 + (z & 15) * 16 + (x & 15)]; }
    MCCUDA_HD int biome(Pos p) const {
        int y = p.y < low ? low : p.y >= low + height ? low + height - 1 : p.y;     // above the sky: as the last block
        return block_biome(*t, biomes[chunk(p.x, p.z)], p.x, y, p.z);
    }
};

MCCUDA_HD double lerp_d(double a, double from, double to) { return from + a * (to - from); }
MCCUDA_HD int floor_i(double v) { return static_cast<int>(floor(v)); }
MCCUDA_HD int ceil_i(double v) { return static_cast<int>(ceil(v)); }

MCCUDA_HD bool is_air_block(uint16_t b) { return b == BlockId::AIR || b == BlockId::CAVE_AIR || b == BlockId::VOID_AIR; }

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

constexpr int NO_BLOCK = 0xFFFF;
MCCUDA_HD_FN int ore_target(int list, uint16_t block, int y);     // what an ore puts in the place of a block, NO_BLOCK: nothing

MCCUDA_HD bool ore_in_the_open(const FeatureLevel& l, FeatureRandom& r, float discard, int x, int y, int z) {
    if (discard <= 0.0f || (discard < 1.0f && r.next_float() >= discard)) return false;
    return is_air_block(l.block(x, y - 1, z)) || is_air_block(l.block(x, y + 1, z)) || is_air_block(l.block(x, y, z - 1))
        || is_air_block(l.block(x, y, z + 1)) || is_air_block(l.block(x - 1, y, z)) || is_air_block(l.block(x + 1, y, z));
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
            int put = ore_target(list, l.blocks[at], y);
            if (put == NO_BLOCK || ore_in_the_open(l, r, discard, x, y, z)) continue;
            l.blocks[at] = static_cast<uint16_t>(put);
            l.metas[at] = 0;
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
        int put = ore_target(list, l.block(x, y, z), y);
        if (put == NO_BLOCK || ore_in_the_open(l, r, discard, x, y, z) || l.outside(y) || !l.may_write(x, z)) continue;
        size_t at = l.index(x, y, z);
        l.blocks[at] = static_cast<uint16_t>(put);
        l.metas[at] = 0;
    }
    return true;
}

} // namespace mccuda

#include "mccuda/generated/feature_table.hpp"

namespace mccuda {

// Heights of a chunk as its ground is; called before anything is added
MCCUDA_HD_FN void feature_heights(FeatureLevel& l, int chunk) {
    for (int c = 0; c < 256; c++) {
        int found = 0;
        int16_t* h = l.heights + chunk * HEIGHT_KINDS * 256 + c;
        for (int k = 0; k < HEIGHT_KINDS; k++) h[k * 256] = static_cast<int16_t>(l.low);
        for (int y = l.height - 1; y >= 0 && found != (1 << HEIGHT_KINDS) - 1; y--) {
            int kinds = height_kinds(l.blocks[(static_cast<size_t>(chunk) * l.height + y) * 256 + c]) & ~found;
            for (int k = 0; k < HEIGHT_KINDS; k++) if (kinds >> k & 1) h[k * 256] = static_cast<int16_t>(l.low + y + 1);
            found |= kinds;
        }
    }
}

// only: a bit for each decoration that may run (all of them: 0)
MCCUDA_HD_FN void decorate_chunk(FeatureLevel& l, int cx, int cz, const uint64_t* only) {
    l.cx = cx; l.cz = cz;
    uint64_t near[2] = {0, 0};
    for (int z = cz - 1; z <= cz + 1; z++) for (int x = cx - 1; x <= cx + 1; x++) {
        const ChunkBiomes& b = l.biomes[(z - l.z0) * l.nx + x - l.x0];
        for (int i = 1; i < 5; i++) for (int k = 1; k < 5; k++) for (int y = 1; y <= l.height / 4; y++) {
            int v = b.biomes[(i * 6 + k) * 98 + y];
            near[v >> 6] |= 1ull << (v & 63);
        }
    }
    FeatureRandom r;
    uint64_t seed = r.decoration_seed(static_cast<uint64_t>(l.t->seed), cx * 16, cz * 16);
    for (int f = feature_first(l.dim); f < feature_first(l.dim + 1); f++) {
        PlacedFeature p = placed_feature(f);
        if ((only && !(only[f >> 6] >> (f & 63) & 1)) || !((near[0] & p.biomes[0]) | (near[1] & p.biomes[1]))) continue;
        r.set_seed(seed + p.index + 10000 * p.step);
        run_feature(l, r, f, {cx * 16, l.low, cz * 16});
    }
}

} // namespace mccuda
