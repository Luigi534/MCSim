#pragma once
// The ground of a chunk as Minecraft 26.4.1 makes it from a seed: densities, aquifers, caves and canyons, materials, icebergs and
// badlands pillars, biomes. Every float is worked out in the game's order: compile without fast math and without fused multiply-adds.
#include "mccuda/generated/terrain_rules.hpp"

namespace mccuda {

struct Dimension { int low, height, sea; };
MCCUDA_HD Dimension dimension(int dim) { return dim == 0 ? Dimension{-64, 384, 63} : dim == 1 ? Dimension{0, 128, 32} : Dimension{0, 128, 0}; }

constexpr int GRID_VALUES = 5 * 49 * 5;         // corners of the finest cells (4x8x4) of a chunk
constexpr int WAY_BELOW = -32512;
enum Ground : uint8_t { AIR_ = 0, SOLID_ = 1, WATER_ = 2, LAVA_ = 3, FLOWS = 0x80 };

struct ChunkBiomes {
    int dim, cx, cz;                            // which chunk
    int16_t biomes[6 * 98 * 6];                 // one a 4x4x4, a margin of one around the chunk: [x][z][y]
    uint64_t present[2];                        // a bit for each biome the chunk says it has (find_present): what may decorate around it
};

// What buildings add to the density around them, so that the ground comes up to them or leaves them room
struct Beard {
    struct Rigid { int x0, y0, z0, x1, y1, z1, ground; uint8_t kind; };     // kind: Adaptation, structure_kinds.hpp
    struct Junction { int x, y, z; };
    static constexpr int RIGIDS = 512, JUNCTIONS = 1024;
    const float* kernel;                        // beard_kernel
    int rigids, junctions, low[3], high[3];     // nothing changes out of low..high
    bool any, full;
    Rigid rigid[RIGIDS];
    Junction junction[JUNCTIONS];

    MCCUDA_HD static float bury(float x, float y, float z) {
        float d = x * x + y * y + z * z;
        return d >= 36.0f ? 0.0f : 1.0f - sqrtf(d) / 6.0f;
    }
    MCCUDA_HD float beard(int dx, int dy, int dz, int to_ground) const {
        int x = dx + 12, y = dy + 12, z = dz + 12;
        if (x < 0 || x >= 24 || y < 0 || y >= 24 || z < 0 || z >= 24) return 0.0f;
        float up = static_cast<float>(to_ground) + 0.5f, fx = static_cast<float>(dx), fz = static_cast<float>(dz), d = fx * fx + up * up + fz * fz;
        double q = d / 2.0f, half = 0.5 * q;
        union { double d; int64_t i; } u;
        u.d = q;
        u.i = 6910469410427058090LL - (u.i >> 1);
        double inverse = u.d * (1.5 - half * u.d * u.d);
        return -up * static_cast<float>(inverse) / 2.0f * kernel[(z * 24 + x) * 24 + y];
    }
    MCCUDA_HD_FN float at(int x, int y, int z) const {
        if (!any || x < low[0] || x > high[0] || y < low[1] || y > high[1] || z < low[2] || z > high[2]) return 0.0f;
        auto gap = [](int a, int v, int b) -> int { int g = a - v > v - b ? a - v : v - b; return g > 0 ? g : 0; };
        float sum = 0.0f;
        for (int i = 0; i < rigids; i++) {
            const Rigid& r = rigid[i];
            int dx = gap(r.x0, x, r.x1), dz = gap(r.z0, z, r.z1), ground = r.y0 + r.ground, up = y - ground;
            switch (r.kind) {
            case 1: sum += bury(static_cast<float>(dx), static_cast<float>(up) / 2.0f, static_cast<float>(dz)); break;
            case 2: sum += beard(dx, up, dz, up) * 0.8f; break;
            case 3: sum += beard(dx, gap(ground, y, r.y1), dz, up) * 0.8f; break;
            case 4: sum += bury(static_cast<float>(dx) / 2.0f, static_cast<float>(gap(r.y0, y, r.y1)) / 2.0f, static_cast<float>(dz) / 2.0f) * 0.8f; break;
            default: break;
            }
        }
        for (int i = 0; i < junctions; i++) {
            int up = y - junction[i].y;
            sum += beard(x - junction[i].x, up, z - junction[i].z, up) * 0.4f;
        }
        return sum;
    }
};
inline void beard_kernel(float* k) {        // 24 * 24 * 24
    for (int z = 0; z < 24; z++) for (int x = 0; x < 24; x++) for (int y = 0; y < 24; y++) {
        double dx = x - 12, dy = y - 12 + 0.5, dz = z - 12;
        k[(z * 24 + x) * 24 + y] = static_cast<float>(pow(2.718281828459045, -(dx * dx + dy * dy + dz * dz) / 16.0));
    }
}

// Scratch space for one chunk
struct TerrainWork : ChunkBiomes {
    const Beard* beard = nullptr;
    CellCache cells;
    float corners[NR_NUM_CELL_GRIDS][GRID_VALUES];
    uint8_t ground[384 * 256];                  // what the densities say: [y][z][x]
    int16_t top[256];                           // highest index that is not air, -1: none
    uint32_t carved[256][12];
    // aquifers: one random centre in each 16x12x16
    int aq_level[3 * 35 * 3];
    int8_t aq_x[3 * 35 * 3], aq_y[3 * 35 * 3], aq_z[3 * 35 * 3];
    uint8_t aq_fluid[3 * 35 * 3], aq_known[3 * 35 * 3];   // bit 0: place, bit 1: level
    int aq_skip_above;
    int16_t aq_surface[31 * 31];
};

// ---------------------------------------------------------------------------------------------------- biomes

MCCUDA_HD int64_t biome_distance(const BiomeNode& n, const int64_t target[7]) {
    int64_t d = 0;
    for (int k = 0; k < 7; k++) {
        int64_t above = target[k] - n.low_high[2 * k + 1] + 1, below = n.low_high[2 * k] - target[k];
        int64_t v = above > 0 ? above : below > 0 ? below : 0;
        d += v * v;
    }
    return d;
}

// The first leaf of the tree at the smallest distance; tie: another one is as close
MCCUDA_HD_FN int nearest_leaf(const BiomeNode* tree, int nodes, const int64_t target[7], bool& tie) {
    int64_t best = INT64_MAX;
    int found = 0;
    tie = false;
    for (int i = 0; i < nodes;) {
        const BiomeNode& n = tree[i];
        int64_t d = biome_distance(n, target);
        if (best < d) { i = n.next; continue; }
        if (n.biome >= 0) {
            if (d < best) { best = d; found = i; tie = false; } else tie = true;
        }
        i++;
    }
    return found;
}

MCCUDA_HD int64_t quantize(float v) { return static_cast<int64_t>(v * 10000.0f); }

MCCUDA_HD int end_biome(const TerrainState& t, int bx, int by, int bz) {
    int64_t cx = bx >> 4, cz = bz >> 4;
    if (cx * cx + cz * cz <= 4096) return Biome::THE_END;
    CellCache none;
    double h = nr_en_erosion(t.nr, none, static_cast<int>(cx * 2 + 1) * 8, by, static_cast<int>(cz * 2 + 1) * 8);
    return h > 0.25 ? Biome::END_HIGHLANDS : h >= -0.0625 ? Biome::END_MIDLANDS : h < -0.21875 ? Biome::SMALL_END_ISLANDS : Biome::END_BARRENS;
}

// The six climate values of a 4x4x4, those that do not change with the height apart
struct Climate {
    int64_t v[7];
    float offset;
    MCCUDA_HD void column(const TerrainState& t, int dim, int bx, int bz) {
        CellCache none;
        for (int i = 0; i < 7; i++) v[i] = 0;
        offset = 0.0f;
        if (dim == 1) { v[0] = quantize(nr_ne_temperature(t.nr, none, bx, 0, bz)); v[1] = quantize(nr_ne_vegetation(t.nr, none, bx, 0, bz)); return; }
        v[0] = quantize(nr_ow_temperature(t.nr, none, bx, 0, bz)); v[1] = quantize(nr_ow_vegetation(t.nr, none, bx, 0, bz));
        v[2] = quantize(nr_ow_continents(t.nr, none, bx, 0, bz)); v[3] = quantize(nr_ow_erosion(t.nr, none, bx, 0, bz));
        v[5] = quantize(nr_ow_ridges(t.nr, none, bx, 0, bz));
        offset = _df_ow_overworld_offset(t.nr, none, bx, 0, bz);
    }
    MCCUDA_HD void height(int dim, int y) { if (dim == 0) v[4] = quantize(nr_ow_depth_from(y, offset)); }
};

// Two biomes as close as each other: the game keeps the last one it found, if that is one of them. It goes through a section along z, then
// y, then x, and up from section to section; so back to the last 4x4x4 without a tie, and forward again.
MCCUDA_HD_FN int tied_leaf(const TerrainState& t, int dim, int qx, int qy, int qz) {
    const BiomeNode* tree = t.tree[dim];
    int nodes = dim == 0 ? OVERWORLD_BIOME_NODES : NETHER_BIOME_NODES, low = dimension(dim).low >> 2;
    int cx = qx >> 2, cz = qz >> 2, last = (((qy - low) >> 2) * 4 + (qx & 3)) * 16 + (qy & 3) * 4 + (qz & 3), i = last;
    Climate c;
    bool tie;
    auto look = [&](int k) -> int {
        c.column(t, dim, (cx * 4 + (k >> 4 & 3)) * 4, (cz * 4 + (k & 3)) * 4);
        c.height(dim, (low + (k >> 6) * 4 + (k >> 2 & 3)) * 4);
        return nearest_leaf(tree, nodes, c.v, tie);
    };
    int leaf = look(i);
    while (tie && i > 0) leaf = look(--i);
    while (i < last) {
        int before = leaf;
        leaf = look(++i);
        if (tie && biome_distance(tree[before], c.v) == biome_distance(tree[leaf], c.v)) leaf = before;
    }
    return leaf;
}

// The biomes of one 4x4 column, y counted from the bottom of the dimension
MCCUDA_HD_FN void biome_column(const TerrainState& t, int dim, int bx, int bz, int low, int count, int16_t* out) {
    if (dim == 2) {
        int b = end_biome(t, bx, 0, bz);
        for (int i = 0; i < count; i++) out[i] = static_cast<int16_t>(b);
        return;
    }
    Climate c;
    c.column(t, dim, bx, bz);
    for (int i = 0; i < count; i++) {
        int64_t before = c.v[4];
        c.height(dim, low + 4 * i);
        bool tie = false;
        if (i && before == c.v[4]) { out[i] = out[i - 1]; continue; }
        int leaf = nearest_leaf(t.tree[dim], dim == 0 ? OVERWORLD_BIOME_NODES : NETHER_BIOME_NODES, c.v, tie);
        if (tie) leaf = tied_leaf(t, dim, bx >> 2, (low >> 2) + i, bz >> 2);
        out[i] = t.tree[dim][leaf].biome;
    }
}

MCCUDA_HD uint64_t next_fiddle(uint64_t r, int64_t c) { return r * (r * 6364136223846793005ull + 1442695040888963407ull) + static_cast<uint64_t>(c); }
MCCUDA_HD double fiddle(uint64_t r) {
    int64_t m = (static_cast<int64_t>(r) >> 24) & 1023;
    return (static_cast<double>(m) / 1024.0 - 0.5) * 0.9;
}

MCCUDA_HD int quart_biome(const ChunkBiomes& w, int qx, int qy, int qz) {
    Dimension d = dimension(w.dim);
    int x = qx - (w.cx * 4 - 1), z = qz - (w.cz * 4 - 1), y = qy - (d.low >> 2) + 1;
    int count = d.height / 4 + 2;
    y = y < 0 ? 0 : y >= count ? count - 1 : y;
    return w.biomes[(x * 6 + z) * 98 + y];
}

// The biome of a block: of the nearest of the eight 4x4x4 around it, each pushed about at random
MCCUDA_HD_FN int block_biome(const TerrainState& t, const ChunkBiomes& w, int x, int y, int z) {
    int ax = x - 2, ay = y - 2, az = z - 2, px = ax >> 2, py = ay >> 2, pz = az >> 2;
    int first = quart_biome(w, px, py, pz);
    bool same = true;
    for (int i = 1; i < 8 && same; i++) same = quart_biome(w, px + (i >> 2 & 1), py + (i >> 1 & 1), pz + (i & 1)) == first;
    if (same) return first;
    double fx = (ax & 3) / 4.0, fy = (ay & 3) / 4.0, fz = (az & 3) / 4.0, best = 1e300;
    int m = 0;
    for (int i = 0; i < 8; i++) {
        int qx = px + (i >> 2 & 1), qy = py + (i >> 1 & 1), qz = pz + (i & 1);
        uint64_t r = t.zoom_seed;
        r = next_fiddle(r, qx); r = next_fiddle(r, qy); r = next_fiddle(r, qz);
        r = next_fiddle(r, qx); r = next_fiddle(r, qy); r = next_fiddle(r, qz);
        double dx = (i & 4 ? fx - 1.0 : fx) + fiddle(r); r = next_fiddle(r, static_cast<int64_t>(t.zoom_seed));
        double dy = (i & 2 ? fy - 1.0 : fy) + fiddle(r); r = next_fiddle(r, static_cast<int64_t>(t.zoom_seed));
        double dz = (i & 1 ? fz - 1.0 : fz) + fiddle(r);
        double d = dx * dx + dy * dy + dz * dz;
        if (best > d) { best = d; m = i; }
    }
    return quart_biome(w, px + (m >> 2 & 1), py + (m >> 1 & 1), pz + (m & 1));
}

// The game lists the biomes of each 16 blocks of a chunk: those of its blocks, and that of the first 4x4x4 even if no block kept it
MCCUDA_HD_FN void find_present(const TerrainState& t, ChunkBiomes& w) {
    Dimension d = dimension(w.dim);
    w.present[0] = w.present[1] = 0;
    auto has = [&](int b) { return w.present[b >> 6] >> (b & 63) & 1; };
    auto add = [&](int b) { w.present[b >> 6] |= 1ull << (b & 63); };
    for (int section = 0; section < d.height / 16; section++) {
        const int16_t* b = w.biomes + section * 4;      // from the 4x4x4 below the section
        add(b[(1 * 6 + 1) * 98 + 1]);
        for (int x = 0; x < 5; x++) for (int z = 0; z < 5; z++) for (int y = 0; y < 5; y++) {
            int first = b[(x * 6 + z) * 98 + y];
            bool same = true, known = has(first);
            for (int i = 1; i < 8; i++) {
                int v = b[((x + (i >> 2 & 1)) * 6 + z + (i & 1)) * 98 + y + (i >> 1 & 1)];
                same &= v == first; known &= has(v) != 0;
            }
            if (known) continue;
            if (same) { add(first); continue; }
            auto from = [](int q) { return q == 0 ? 0 : q * 4 - 2; };
            auto to = [](int q) { return q == 4 ? 16 : q * 4 + 2; };
            for (int i = from(x); i < to(x); i++) for (int k = from(z); k < to(z); k++) for (int j = from(y); j < to(y); j++)
                add(block_biome(t, w, w.cx * 16 + i, d.low + section * 16 + j, w.cz * 16 + k));
        }
    }
}

MCCUDA_HD int block_biome(const TerrainState& t, const TerrainWork& w, int x, int y, int z) { return block_biome(t, static_cast<const ChunkBiomes&>(w), x, y, z); }
MCCUDA_HD_FN float chunk_surface(const TerrainState& t, const TerrainWork& w, int x, int z) { return w.dim == 0 ? nr_ow_chunk_surface_level(t.nr, w.cells, x, 0, z) : 0.0f; }

// ---------------------------------------------------------------------------------------------------- aquifers

struct Fluid { int level; uint8_t kind; };
MCCUDA_HD uint8_t fluid_at(const Fluid& f, int y) { return y < f.level ? f.kind : AIR_; }
MCCUDA_HD Fluid sea_fluid(int dim, int y) {
    if (dim == 0) return y < -54 ? Fluid{-54, LAVA_} : Fluid{63, WATER_};
    return dim == 1 ? (y < -54 ? Fluid{-54, LAVA_} : Fluid{32, LAVA_}) : (y < -54 ? Fluid{-54, LAVA_} : Fluid{0, AIR_});
}

struct Aquifer {
    const TerrainState& t;
    TerrainWork& w;
    bool flows = false;

    MCCUDA_HD static int index(const TerrainWork& w, int gx, int gy, int gz) { return ((gy + 7) * 3 + (gz - (w.cz - 1))) * 3 + (gx - (w.cx - 1)); }

    MCCUDA_HD int surface(int x, int z) {
        int qx = x >> 2, qz = z >> 2, i = qx - (w.cx - 4) * 4, k = qz - (w.cz - 4) * 4;
        // farthest asked: three chunks before the first centre, one after the last
        bool kept = i >= 0 && i < 31 && k >= 0 && k < 31;
        if (kept && w.aq_surface[k * 31 + i] != INT16_MIN) return w.aq_surface[k * 31 + i];
        int v = static_cast<int>(floorf(nr_ow_aquifer_surface_level(t.nr, w.cells, qx * 4, 0, qz * 4)));
        if (kept) w.aq_surface[k * 31 + i] = static_cast<int16_t>(v);
        return v;
    }

    MCCUDA_HD void forget() {
        for (int i = 0; i < 3 * 35 * 3; i++) w.aq_known[i] = 0;
        for (int i = 0; i < 31 * 31; i++) w.aq_surface[i] = INT16_MIN;
    }

    MCCUDA_HD void start() { forget(); ceiling(); }

    // Above this height the aquifers say nothing
    MCCUDA_HD void ceiling() {
        int most = INT_MIN;
        for (int qx = ((w.cx - 1) * 16) >> 2; qx <= ((w.cx + 1) * 16 + 9) >> 2; qx++)
            for (int qz = ((w.cz - 1) * 16) >> 2; qz <= ((w.cz + 1) * 16 + 9) >> 2; qz++) {
                int v = surface(qx * 4, qz * 4);
                if (v > most) most = v;
            }
        int grid = floor_div(most + 8 + 12, 12) + 1;
        w.aq_skip_above = grid * 12 + 11 - 1;
    }

    MCCUDA_HD void place(int i, int gx, int gy, int gz) {
        if (w.aq_known[i] & 1) return;
        Xoroshiro128PP r = random_at(t.ow_random[0], gx, gy, gz);
        w.aq_x[i] = static_cast<int8_t>(r.next_int(10)); w.aq_y[i] = static_cast<int8_t>(r.next_int(9)); w.aq_z[i] = static_cast<int8_t>(r.next_int(10));
        w.aq_known[i] |= 1;
    }

    MCCUDA_HD_FN Fluid work_out(int x, int y, int z) {
        Fluid sea = sea_fluid(0, y);
        constexpr int8_t around[13][2] = {{0, 0}, {-2, -1}, {-1, -1}, {0, -1}, {1, -1}, {-3, 0}, {-2, 0}, {-1, 0}, {1, 0}, {-2, 1}, {-1, 1}, {0, 1}, {1, 1}};
        int lowest = INT_MAX;
        bool under_sea = false;
        for (int i = 0; i < 13; i++) {
            int sx = x + around[i][0] * 16, sz = z + around[i][1] * 16, level = surface(sx, sz), raised = level + 8;
            if (i == 0 && y - 12 > raised) return sea;
            bool pokes = y + 12 > raised;
            if (pokes || i == 0) {
                Fluid there = sea_fluid(0, raised);
                if (fluid_at(there, raised) != AIR_) {
                    if (i == 0) under_sea = true;
                    if (pokes) return there;
                }
            }
            if (level < lowest) lowest = level;
        }
        double partly, fully;
        if (nr_ow_aquifer_exclusion(t.nr, w.cells, x, y, z) > 0.0f) partly = fully = -1.0;
        else {
            double factor = 0.0;
            if (under_sea) {
                double a = (static_cast<double>(lowest + 8 - y) - 0.0) / (64.0 - 0.0);
                factor = a < 0.0 ? 1.0 : a > 1.0 ? 0.0 : 1.0 + a * (0.0 - 1.0);
            }
            double noise = nr_ow_aquifer_fluid_level_floodedness(t.nr, w.cells, x, y, z);
            noise = noise < -1.0 ? -1.0 : noise > 1.0 ? 1.0 : noise;
            double a = (factor - 1.0) / (0.0 - 1.0);
            fully = noise - (-0.3 + a * (0.8 - -0.3));
            partly = noise - (-0.8 + a * (0.4 - -0.8));
        }
        int level = WAY_BELOW;
        if (fully > 0.0) level = sea.level;
        else if (partly > 0.0) {
            int cy = floor_div(y, 40);
            double spread = nr_ow_aquifer_fluid_level_spread(t.nr, w.cells, floor_div(x, 16), cy, floor_div(z, 16)) * 10.0f;
            level = cy * 40 + 20 + static_cast<int>(floor(spread / 3)) * 3;
            if (lowest < level) level = lowest;
        }
        uint8_t kind = sea.kind;
        if (level <= -10 && level != WAY_BELOW && kind != LAVA_) {
            double lava = nr_ow_aquifer_lava(t.nr, w.cells, floor_div(x, 64), floor_div(y, 40), floor_div(z, 64));
            if (fabs(lava) > 0.3) kind = LAVA_;
        }
        return {level, kind};
    }

    MCCUDA_HD Fluid status(int i) {
        if (!(w.aq_known[i] & 2)) {
            int gx = i % 3 + w.cx - 1, gz = i / 3 % 3 + w.cz - 1, gy = i / 9 - 7;
            Fluid f = work_out(gx * 16 + w.aq_x[i], gy * 12 + w.aq_y[i], gz * 16 + w.aq_z[i]);
            w.aq_level[i] = f.level; w.aq_fluid[i] = f.kind; w.aq_known[i] |= 2;
        }
        return {w.aq_level[i], w.aq_fluid[i]};
    }

    MCCUDA_HD double pressure(int x, int y, int z, float& barrier, bool& asked, const Fluid& a, const Fluid& b) {
        uint8_t ka = fluid_at(a, y), kb = fluid_at(b, y);
        if ((ka == LAVA_ && kb == WATER_) || (ka == WATER_ && kb == LAVA_)) return 2.0;
        int apart = a.level > b.level ? a.level - b.level : b.level - a.level;
        if (apart == 0) return 0.0;
        double above = y + 0.5 - 0.5 * (a.level + b.level), in = apart / 2.0 - fabs(above), gradient;
        if (above > 0.0) { double c = 0.0 + in; gradient = c > 0.0 ? c / 1.5 : c / 2.5; }
        else             { double c = 3.0 + in; gradient = c > 0.0 ? c / 3.0 : c / 10.0; }
        double noise = 0.0;
        if (!(gradient < -2.0) && !(gradient > 2.0)) {
            if (!asked) { barrier = nr_ow_aquifer_barrier(t.nr, w.cells, x, y, z); asked = true; }
            noise = barrier;
        }
        return 2.0 * (noise + gradient);
    }

    MCCUDA_HD static double alike(int d1, int d2) { return 1.0 - (d2 - d1) / 25.0; }
    MCCUDA_HD static bool same(const Fluid& a, const Fluid& b) { return a.level == b.level && a.kind == b.kind; }

    // What is there where the density says air: air, water, lava, or the wall between two bodies of water
    MCCUDA_HD_FN uint8_t substance(int x, int y, int z, float density) {
        flows = false;
        if (density > 0.0f) return SOLID_;
        Fluid sea = sea_fluid(w.dim, y);
        if (w.dim != 0 || y > w.aq_skip_above) return fluid_at(sea, y);
        if (fluid_at(sea, y) == LAVA_) return LAVA_;
        constexpr double FLOWING = 1.0 - (144 - 100) / 25.0;
        int gx = (x - 5) >> 4, gy = floor_div(y + 1, 12), gz = (z - 5) >> 4;
        int d1 = INT_MAX, d2 = INT_MAX, d3 = INT_MAX, d4 = INT_MAX, i1 = 0, i2 = 0, i3 = 0, i4 = 0;
        for (int a = 0; a <= 1; a++) for (int b = -1; b <= 1; b++) for (int c = 0; c <= 1; c++) {
            int i = index(w, gx + a, gy + b, gz + c);
            place(i, gx + a, gy + b, gz + c);
            int dx = (gx + a) * 16 + w.aq_x[i] - x, dy = (gy + b) * 12 + w.aq_y[i] - y, dz = (gz + c) * 16 + w.aq_z[i] - z, d = dx * dx + dy * dy + dz * dz;
            if (d1 >= d)      { i4 = i3; i3 = i2; i2 = i1; i1 = i; d4 = d3; d3 = d2; d2 = d1; d1 = d; }
            else if (d2 >= d) { i4 = i3; i3 = i2; i2 = i; d4 = d3; d3 = d2; d2 = d; }
            else if (d3 >= d) { i4 = i3; i3 = i; d4 = d3; d3 = d; }
            else if (d4 >= d) { i4 = i; d4 = d; }
        }
        Fluid s1 = status(i1);
        double a12 = alike(d1, d2);
        uint8_t here = fluid_at(s1, y);
        if (a12 <= 0.0) {
            if (a12 >= FLOWING) flows = !same(s1, status(i2));
            return here;
        }
        if (here == WATER_ && fluid_at(sea_fluid(0, y - 1), y - 1) == LAVA_) { flows = true; return here; }
        float barrier = 0.0f;
        bool asked = false;
        Fluid s2 = status(i2);
        if (density + a12 * pressure(x, y, z, barrier, asked, s1, s2) > 0.0) return SOLID_;
        Fluid s3 = status(i3);
        double a13 = alike(d1, d3);
        if (a13 > 0.0 && density + a12 * a13 * pressure(x, y, z, barrier, asked, s1, s3) > 0.0) return SOLID_;
        double a23 = alike(d2, d3);
        if (a23 > 0.0 && density + a12 * a23 * pressure(x, y, z, barrier, asked, s2, s3) > 0.0) return SOLID_;
        flows = !same(s1, s2) || (a23 >= FLOWING && !same(s2, s3)) || (a13 >= FLOWING && !same(s1, s3))
             || (a13 >= FLOWING && alike(d1, d4) >= FLOWING && !same(s1, status(i4)));
        return here;
    }
};

// ---------------------------------------------------------------------------------------------------- caves and canyons

// Several carvers may cut the same column at once on the card
MCCUDA_HD void carve_bit(uint32_t& word, uint32_t bit) {
#if defined(__CUDA_ARCH__)
    atomicOr(&word, bit);
#else
    word |= bit;
#endif
}

struct Carver {
    TerrainWork& w;
    int low, high;      // the blocks that may go

    using R = LegacyRandomSource;
    MCCUDA_HD static float f(R& r) { return next_float(r); }
    MCCUDA_HD static float uniform(R& r, float a, float b) { return f(r) * (b - a) + a; }
    MCCUDA_HD static float trapezoid(R& r, float a, float b, float plateau) {
        float range = b - a, start = (range - plateau) / 2.0f, end = range - start;
        float one = f(r) * end;
        return a + one + f(r) * start;
    }

    template <typename Skip>
    MCCUDA_HD void ellipsoid(double x, double y, double z, double h, double v, Skip&& skip) {
        int bx = w.cx * 16, bz = w.cz * 16;
        double most = 16.0 + h * 2.0;
        if (fabs(x - (bx + 8)) > most || fabs(z - (bz + 8)) > most) return;
        auto fl = [](double d) -> int { return static_cast<int>(floor(d)); };
        int x0 = fl(x - h) - bx - 1, x1 = fl(x + h) - bx, z0 = fl(z - h) - bz - 1, z1 = fl(z + h) - bz, y0 = fl(y - v) - 1, y1 = fl(y + v) + 1;
        x0 = x0 < 0 ? 0 : x0; z0 = z0 < 0 ? 0 : z0; x1 = x1 > 15 ? 15 : x1; z1 = z1 > 15 ? 15 : z1; y0 = y0 < low ? low : y0; y1 = y1 > high ? high : y1;
        for (int i = x0; i <= x1; i++) {
            double xd = (bx + i + 0.5 - x) / h;
            for (int k = z0; k <= z1; k++) {
                double zd = (bz + k + 0.5 - z) / h;
                if (xd * xd + zd * zd >= 1.0) continue;
                for (int yy = y1; yy > y0; yy--) {
                    double yd = (yy - 0.5 - y) / v;
                    if (!skip(xd, yd, zd, yy)) { int j = yy - (low - 1); carve_bit(w.carved[k * 16 + i][j >> 5], 1u << (j & 31)); }
                }
            }
        }
    }
    MCCUDA_HD bool reaches(double x, double z, int step, int steps, float thickness) const {
        double xd = x - (w.cx * 16 + 8), zd = z - (w.cz * 16 + 8), left = steps - step, rr = thickness + 2.0f + 16.0f;
        return xd * xd + zd * zd - left * left <= rr * rr;
    }
    MCCUDA_HD static bool below_floor(double xd, double yd, double zd, double floor_level) { return yd <= floor_level || xd * xd + yd * yd + zd * zd >= 1.0; }

    template <bool SPLITS>
    MCCUDA_HD_FN void tunnel(int64_t seed, double x, double y, double z, double hm, double vm, float thickness, float yaw, float pitch, int step, int steps, double y_scale, double floor_level) {
        R r = R::from_seed(seed);
        int split = r.next_int(steps / 2) + steps / 4;
        bool steep = r.next_int(6) == 0;
        float dyaw = 0.0f, dpitch = 0.0f;
        for (int i = step; i < steps; i++) {
            double h = 1.5 + game_sin(3.1415927f * static_cast<float>(i) / static_cast<float>(steps)) * thickness, v = h * y_scale;
            float c = game_cos(pitch);
            x += game_cos(yaw) * c;
            y += game_sin(pitch);
            z += game_sin(yaw) * c;
            pitch *= steep ? 0.92f : 0.7f;
            pitch += dpitch * 0.1f;
            yaw += dyaw * 0.1f;
            dpitch *= 0.9f;
            dyaw *= 0.75f;
            { float a = f(r), b = f(r), d = f(r); dpitch += (a - b) * d * 2.0f; }
            { float a = f(r), b = f(r), d = f(r); dyaw += (a - b) * d * 4.0f; }
            if (i == split && thickness > 1.0f) {
                if constexpr (SPLITS) {     // the branches are never thick enough to split again
                    int64_t s1 = r.next_long(); float t1 = f(r) * 0.5f + 0.5f;
                    tunnel<false>(s1, x, y, z, hm, vm, t1, yaw - 1.5707964f, pitch / 3.0f, i, steps, 1.0, floor_level);
                    int64_t s2 = r.next_long(); float t2 = f(r) * 0.5f + 0.5f;
                    tunnel<false>(s2, x, y, z, hm, vm, t2, yaw + 1.5707964f, pitch / 3.0f, i, steps, 1.0, floor_level);
                }
                return;
            }
            if (r.next_int(4) != 0) {
                if (!reaches(x, z, i, steps, thickness)) return;
                ellipsoid(x, y, z, h * hm, v * vm, [&](double xd, double yd, double zd, int) { return below_floor(xd, yd, zd, floor_level); });
            }
        }
    }

    struct Cave { float chance; int most, y0, y1; bool nether; };

    MCCUDA_HD void caves(R& r, int sx, int sz, const Cave& k) {
        int a = r.next_int(k.most + 1), b = r.next_int(a + 1), count = r.next_int(b + 1);
        for (int i = 0; i < count; i++) {
            double x = sx * 16 + r.next_int(16), y = r.next_int(k.y1 - k.y0 + 1) + k.y0, z = sz * 16 + r.next_int(16);
            double hm = k.nether ? 1.0f : uniform(r, 0.7f, 1.4f), vm = k.nether ? 1.0f : uniform(r, 0.8f, 1.3f), start = k.nether ? 5.0f : 1.0f;
            double floor_level = k.nether ? -0.7f : uniform(r, -1.0f, -0.4f);
            int tunnels = 1;
            if (r.next_int(4) == 0) {
                double ys = k.nether ? 0.5f : uniform(r, 0.1f, 0.9f);
                float thickness = 1.0f + f(r) * 6.0f;
                double h = 1.5 + game_sin(1.5707964f) * thickness;
                ellipsoid(x + 1.0, y, z, h, h * ys, [&](double xd, double yd, double zd, int) { return below_floor(xd, yd, zd, floor_level); });
                tunnels += r.next_int(4);
            }
            for (int j = 0; j < tunnels; j++) {
                float yaw = f(r) * 6.2831855f, pitch = (f(r) - 0.5f) / 4.0f;
                float thickness = k.nether ? trapezoid(r, 0.0f, 6.0f, 2.0f) : trapezoid(r, 0.0f, 3.0f, 1.0f);
                if (!k.nether && r.next_int(10) == 0) { float p = f(r), q = f(r); thickness *= p * q * 3.0f + 1.0f; }
                int steps = 112 - r.next_int(28);
                tunnel<true>(r.next_long(), x, y, z, hm, vm, thickness, yaw, pitch, 0, steps, start, floor_level);
            }
        }
    }

    MCCUDA_HD_FN void canyon(R& r, int sx, int sz) {
        double x = sx * 16 + r.next_int(16), y = r.next_int(67 - 10 + 1) + 10, z = sz * 16 + r.next_int(16);
        float yaw = f(r) * 6.2831855f, pitch = uniform(r, -0.125f, 0.125f);
        double y_scale = 3.0f;
        float thickness = trapezoid(r, 0.0f, 6.0f, 2.0f);
        int steps = static_cast<int>(112.0f * uniform(r, 0.75f, 1.0f));
        R q = R::from_seed(r.next_long());
        float width[384], wide = 1.0f;
        for (int i = 0; i < 384; i++) {
            if (i == 0 || q.next_int(3) == 0) { float a = f(q), b = f(q); wide = 1.0f + a * b; }
            width[i] = wide * wide;
        }
        float dyaw = 0.0f, dpitch = 0.0f;
        for (int i = 0; i < steps; i++) {
            double h = 1.5 + game_sin(static_cast<float>(i) * 3.1415927f / static_cast<float>(steps)) * thickness, v = h * y_scale;
            h *= uniform(q, 0.75f, 1.0f);
            v = 1.0f * v * uniform(q, 0.75f, 1.0f);
            float c = game_cos(pitch), s = game_sin(pitch);
            x += game_cos(yaw) * c;
            y += s;
            z += game_sin(yaw) * c;
            pitch *= 0.7f;
            pitch += dpitch * 0.05f;
            yaw += dyaw * 0.05f;
            dpitch *= 0.8f;
            dyaw *= 0.5f;
            { float a = f(q), b = f(q), d = f(q); dpitch += (a - b) * d * 2.0f; }
            { float a = f(q), b = f(q), d = f(q); dyaw += (a - b) * d * 4.0f; }
            if (q.next_int(4) != 0) {
                if (!reaches(x, z, i, steps, thickness)) return;
                ellipsoid(x, y, z, h, v, [&](double xd, double yd, double zd, int yy) { return (xd * xd + zd * zd) * width[yy + 64 - 1] + yd * yd / 6.0 >= 1.0; });
            }
        }
    }

    // Everything that starts in chunk (sx, sz) and may come as far as this one
    MCCUDA_HD void from(int64_t world_seed, int sx, int sz) {
        int kinds = w.dim == 0 ? 3 : 1;
        for (int k = 0; k < kinds; k++) {
            int64_t seed = static_cast<int64_t>(static_cast<uint64_t>(world_seed) + k);
            R r = R::from_seed(seed);
            uint64_t a = static_cast<uint64_t>(r.next_long()), b = static_cast<uint64_t>(r.next_long());
            r = R::from_seed(static_cast<int64_t>((static_cast<uint64_t>(static_cast<int64_t>(sx)) * a) ^ (static_cast<uint64_t>(static_cast<int64_t>(sz)) * b) ^ static_cast<uint64_t>(seed)));
            if (w.dim == 1) { if (f(r) <= 0.2f) caves(r, sx, sz, {0.2f, 9, 0, 126, true}); }
            else if (k == 0) { if (f(r) <= 0.15f) caves(r, sx, sz, {0.15f, 14, -56, 180, false}); }
            else if (k == 1) { if (f(r) <= 0.07f) caves(r, sx, sz, {0.07f, 14, -56, 47, false}); }
            else if (f(r) <= 0.01f) canyon(r, sx, sz);
        }
    }
    MCCUDA_HD bool is_carved(int column, int y) const {
        int j = y - (low - 1);
        return y >= low && y <= high && (w.carved[column][j >> 5] >> (j & 31) & 1);
    }
};

// ---------------------------------------------------------------------------------------------------- a chunk

MCCUDA_HD uint16_t ground_block(uint8_t g) { return (g & 3) == WATER_ ? BlockId::WATER : (g & 3) == LAVA_ ? BlockId::LAVA : BlockId::AIR; }

// First: which corners the interpolated densities need
MCCUDA_HD void terrain_grids(TerrainWork& w, int dim, int cx, int cz) {
    w.dim = dim; w.cx = cx; w.cz = cz;
    Dimension d = dimension(dim);
    for (int i = 0; i < NR_NUM_CELL_GRIDS; i++) {
        NrCell c = nr_cell(i);
        CellGrid& g = w.cells.grid[i];
        g = CellGrid{};
        if (c.dim != dim) continue;
        g.x0 = cx * 16 / c.x; g.z0 = cz * 16 / c.z;
        g.nx = 16 / c.x + 1; g.nz = 16 / c.z + 1;
        if (c.y > 1) { g.y0 = d.low / c.y; g.ny = d.height / c.y + 1; } else g.ny = 1;
    }
}
MCCUDA_HD int grid_size(const CellGrid& g) { return g.nx * g.ny * g.nz; }
MCCUDA_HD void terrain_corner(const TerrainState& t, TerrainWork& w, int i, int k) {
    const CellGrid& g = w.cells.grid[i];
    NrCell c = nr_cell(i);
    CellCache none;
    w.corners[i][k] = nr_corner(t.nr, none, i, (g.x0 + k % g.nx) * c.x, (g.y0 + k / (g.nx * g.nz)) * c.y, (g.z0 + k / g.nx % g.nz) * c.z);
}
MCCUDA_HD void terrain_biomes(const TerrainState& t, TerrainWork& w, int i) {     // i below 36
    Dimension d = dimension(w.dim);
    int count = d.height / 4;
    int16_t* c = &w.biomes[i * 98];
    biome_column(t, w.dim, (w.cx * 4 - 1 + i / 6) * 4, (w.cz * 4 - 1 + i % 6) * 4, d.low, count, c + 1);
    c[0] = c[1];
    c[count + 1] = c[count];
}
// The aquifers' surfaces (i below 31 * 31) then centres (i below 3 * 35 * 3), for columns that are made side by side
constexpr int AQUIFER_SURFACES = 31 * 31, AQUIFER_CENTRES = 3 * 35 * 3;
MCCUDA_HD void terrain_forget(const TerrainState& t, TerrainWork& w) { Aquifer q{t, w}; q.forget(); }
MCCUDA_HD void terrain_surface(const TerrainState& t, TerrainWork& w, int i) {
    Aquifer q{t, w};
    q.surface((w.cx - 4) * 16 + i % 31 * 4, (w.cz - 4) * 16 + i / 31 * 4);
}
MCCUDA_HD void terrain_ceiling(const TerrainState& t, TerrainWork& w) { Aquifer q{t, w}; q.ceiling(); }
MCCUDA_HD void terrain_centre(const TerrainState& t, TerrainWork& w, int i) {
    Aquifer q{t, w};
    q.place(i, i % 3 + w.cx - 1, i / 9 - 7, i / 3 % 3 + w.cz - 1);
    q.status(i);
}

// What the densities say in one column, the aquifers being ready
MCCUDA_HD void terrain_ground_column(const TerrainState& t, TerrainWork& w, int x, int z) {
    Dimension d = dimension(w.dim);
    Aquifer q{t, w};
        int top = -1, bx = w.cx * 16 + x, bz = w.cz * 16 + z;
        for (int i = d.height - 1; i >= 0; i--) {
            int y = d.low + i;
            float v = w.dim == 0 ? nr_ow_final_density(t.nr, w.cells, bx, y, bz) : w.dim == 1 ? nr_ne_final_density(t.nr, w.cells, bx, y, bz) : nr_en_final_density(t.nr, w.cells, bx, y, bz);
            if (w.beard) v += w.beard->at(bx, y, bz);
            uint8_t g = q.substance(bx, y, bz, v);
            if (g != AIR_ && top < 0) top = i;
            w.ground[(i * 16 + z) * 16 + x] = g | (g > SOLID_ && q.flows ? FLOWS : 0);
        }
        w.top[z * 16 + x] = static_cast<int16_t>(top);
}

MCCUDA_HD void terrain_ground(const TerrainState& t, TerrainWork& w) {
    if (w.dim == 0) { Aquifer q{t, w}; q.start(); }
    for (int z = 0; z < 16; z++) for (int x = 0; x < 16; x++) terrain_ground_column(t, w, x, z);
}

MCCUDA_HD void eroded_badlands(const TerrainState& t, uint8_t* column, int step, int& top, int low, int height, int x, int z) {
    double surface = fabs(t.nr.ow_noises[OW_BADLANDS_SURFACE].get(x, 0.0, z) * 8.25), pillar = t.nr.ow_noises[OW_BADLANDS_PILLAR].get(x * 0.2, 0.0, z * 0.2) * 15.0f;
    double buffer = surface < pillar ? surface : pillar;
    if (buffer <= 0.0) return;
    double floor_ = fabs(t.nr.ow_noises[OW_BADLANDS_PILLAR_ROOF].get(x * 0.75, 0.0, z * 0.75) * 1.5), a = buffer * buffer * 2.5, b = ceil(floor_ * 50.0) + 24.0;
    int start = static_cast<int>(floor(64.0 + (a < b ? a : b))) - low;
    if (start > height - 1) start = height - 1;
    if (top + 1 > start) return;
    for (int i = start; i >= 0; i--) {
        uint8_t g = column[i * step] & 3;
        if (g == SOLID_) break;
        if (g == WATER_) return;
    }
    for (int i = start; i >= 0 && (column[i * step] & 3) == AIR_; i--) { column[i * step] = SOLID_; if (i > top) top = i; }
}

MCCUDA_HD_FN void frozen_ocean(const TerrainState& t, Column& c, const Carver& carver, uint16_t* out, int column, int biome, int height) {
    int x = c.x, z = c.z, low = c.low, sea = c.sea;
    double surface = fabs(t.nr.ow_noises[OW_ICEBERG_SURFACE].get(x, 0.0, z) * 8.25), pillar = t.nr.ow_noises[OW_ICEBERG_PILLAR].get(x * 1.28, 0.0, z * 1.28) * 15.0f;
    double iceberg = surface < pillar ? surface : pillar;
    if (iceberg <= 1.8) return;
    double roof = fabs(t.nr.ow_noises[OW_ICEBERG_PILLAR_ROOF].get(x * 1.17, 0.0, z * 1.17) * 1.5), a = iceberg * iceberg * 1.2, b = ceil(roof * 40.0) + 14.0;
    double top = a < b ? a : b;
    if (biome_temperature(t, biome, x, sea, z, sea) > 0.1f) top -= 2.0;
    if (top <= 2.0) return;
    double bottom = sea - top - 7.0;
    top += sea;
    Xoroshiro128PP r = random_at(t.ow_root, x, 0, z);
    int most_snow = 2 + r.next_int(4), snow_from = sea + 18 + r.next_int(10), snow = 0, least = c.min_surface();
    for (int y = height > static_cast<int>(top) + 1 ? height : static_cast<int>(top) + 1; y >= least; y--) {
        bool inside = y >= low && y <= 319;
        uint16_t* at = inside ? out + (y - low) * 256 + column : nullptr;
        uint16_t block = inside ? *at : static_cast<uint16_t>(BlockId::AIR);
        if ((block == BlockId::AIR && y < static_cast<int>(top) && r.next_double() > 0.01)
            || (block == BlockId::WATER && y > static_cast<int>(bottom) && y < sea && r.next_double() > 0.15)) {
            bool white = snow <= most_snow && y > snow_from;
            if (white) snow++;
            if (inside && !carver.is_carved(column, y)) *at = static_cast<uint16_t>(white ? BlockId::SNOW_BLOCK : BlockId::PACKED_ICE);
        }
    }
}

// The caves and canyons that start in one chunk around (dx, dz from -8 to 8) cut into this one
MCCUDA_HD_FN void terrain_carve_from(const TerrainState& t, TerrainWork& w, int dx, int dz) {
    Dimension d = dimension(w.dim);
    Carver carver{w, d.low + 1, d.low + d.height - 1 - 7};
    carver.from(t.seed, w.cx + dx, w.cz + dz);
}

// Then each column chooses its materials, carved[] and the aquifers being ready
MCCUDA_HD_FN void terrain_column(const TerrainState& t, TerrainWork& w, uint16_t* out, int x, int z) {
    Dimension d = dimension(w.dim);
    Carver carver{w, d.low + 1, d.low + d.height - 1 - 7};
    Aquifer q{t, w};
    Column c(t, w, w.cells, w.dim, d.low, d.low + d.height - 1, d.sea);
    int column = z * 16 + x, top = w.top[column], bx = w.cx * 16 + x, bz = w.cz * 16 + z;
    int sx = w.top[z * 16 + (x < 15 ? x + 1 : 15)] - w.top[z * 16 + (x ? x - 1 : 0)], sz = w.top[(z < 15 ? z + 1 : 15) * 16 + x] - w.top[(z ? z - 1 : 0) * 16 + x];
    uint8_t* g = w.ground + column;
    int height = d.low + top + 1;
    int biome = block_biome(t, w, bx, w.dim == 0 && height > 319 ? 319 : height, bz);
    if (biome == Biome::ERODED_BADLANDS) eroded_badlands(t, g, 256, top, d.low, d.height, bx, bz);
    for (int i = 0; i < d.height; i++) out[i * 256 + column] = BlockId::AIR;
    c.start(bx, bz, sx, sz);
    int above = 0, water = NO_WATER, ceiling = INT_MAX;
    bool open_top = false;
    for (int i = top; i >= 0; i--) {
        int y = d.low + i;
        uint8_t here = g[i * 256] & 3;
        bool carved = carver.is_carved(column, y);
        uint16_t& to = out[i * 256 + column];
        if (here == AIR_) { above = 0; water = NO_WATER; open_top = open_top && carved; continue; }
        if (here != SOLID_) {
            if (water == NO_WATER) water = y + 1;
            to = ground_block(here);
            open_top = open_top && carved;
            continue;
        }
        if (i <= ceiling) {
            ceiling = WAY_BELOW;
            for (int k = i - 1; k >= 0; k--) if ((g[k * 256] & 3) != SOLID_) { ceiling = k + 1; break; }
        }
        above++;
        int below = i - ceiling + 1;
        c.at(above, below, water, y);
        int block = material(w.dim, c);
        if (carved && block != BlockId::BEDROCK) {
            uint8_t fill = q.substance(bx, y, bz, 0.0f);
            if (fill != SOLID_) {
                open_top = open_top || above == 1;
                to = ground_block(fill);
                continue;
            }
        }
        if (open_top) {
            if (block == BlockId::DIRT) { c.at(1, below, water, y); block = material(w.dim, c); }
            open_top = false;
        }
        if (block >= 0) to = static_cast<uint16_t>(block);
    }
    if (biome == Biome::FROZEN_OCEAN || biome == Biome::DEEP_FROZEN_OCEAN) frozen_ocean(t, c, carver, out, column, biome, height);
}

// Last: carve and choose the materials. out: [y][z][x] from the bottom of the dimension
MCCUDA_HD_FN void terrain_columns(const TerrainState& t, TerrainWork& w, uint16_t* out) {
    for (int i = 0; i < 256; i++) for (int k = 0; k < 12; k++) w.carved[i][k] = 0;
    if (w.dim != 2)
        for (int dx = -8; dx <= 8; dx++) for (int dz = -8; dz <= 8; dz++) terrain_carve_from(t, w, dx, dz);
    for (int x = 0; x < 16; x++) for (int z = 0; z < 16; z++) terrain_column(t, w, out, x, z);
}

// One column alone, as the game asks before it makes the chunk: neither caves nor buildings. Gives the highest index that is not air, -1: none;
// ground: all of it when not null
MCCUDA_HD_FN int lone_column(const TerrainState& t, TerrainWork& w, int dim, int x, int z, bool solid, uint8_t* ground) {
    Dimension d = dimension(dim);
    w.dim = dim; w.cx = x >> 4; w.cz = z >> 4;
    for (int i = 0; i < NR_NUM_CELL_GRIDS; i++) {
        NrCell c = nr_cell(i);
        CellGrid& g = w.cells.grid[i];
        g = CellGrid{};
        if (c.dim != dim) continue;
        g.x0 = floor_div(x, c.x); g.z0 = floor_div(z, c.z);
        g.nx = g.nz = 2;
        if (c.y > 1) { g.y0 = d.low / c.y; g.ny = d.height / c.y + 1; } else g.ny = 1;
        for (int k = 0; k < g.nx * g.ny * g.nz; k++) terrain_corner(t, w, i, k);
    }
    for (int i = 0; i < NR_NUM_CELL_GRIDS; i++) if (w.cells.grid[i].ny) w.cells.grid[i].values = w.corners[i];
    Aquifer q{t, w};
    if (dim == 0) q.start();
    int top = -1;
    for (int i = d.height - 1; i >= 0; i--) {
        int y = d.low + i;
        float v = dim == 0 ? nr_ow_final_density(t.nr, w.cells, x, y, z) : dim == 1 ? nr_ne_final_density(t.nr, w.cells, x, y, z) : nr_en_final_density(t.nr, w.cells, x, y, z);
        uint8_t g = q.substance(x, y, z, v);
        if (ground) ground[i] = g;
        if (top < 0 && (solid ? g == SOLID_ : g != AIR_)) { top = i; if (!ground) break; }
    }
    return top;
}

// The whole of it, on one thread
inline void make_terrain(const TerrainState& t, TerrainWork& w, int dim, int cx, int cz, uint16_t* blocks) {
    terrain_grids(w, dim, cx, cz);
    for (int i = 0; i < NR_NUM_CELL_GRIDS; i++) {
        int n = grid_size(w.cells.grid[i]);
        for (int k = 0; k < n; k++) terrain_corner(t, w, i, k);
    }
    for (int i = 0; i < NR_NUM_CELL_GRIDS; i++) if (grid_size(w.cells.grid[i])) w.cells.grid[i].values = w.corners[i];
    for (int i = 0; i < 36; i++) terrain_biomes(t, w, i);
    terrain_ground(t, w);
    terrain_columns(t, w, blocks);
}

// ---------------------------------------------------------------------------------------------------- a seed

namespace detail {
// First eight bytes, lowest first, of the SHA-256 of a long written lowest byte first
inline uint64_t sha256_long(uint64_t v) {
    static const uint32_t K[64] = {
        0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5,0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5,0xd807aa98,0x12835b01,0x243185be,0x550c7dc3,0x72be5d74,0x80deb1fe,0x9bdc06a7,0xc19bf174,
        0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc,0x2de92c6f,0x4a7484aa,0x5cb0a9dc,0x76f988da,0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7,0xc6e00bf3,0xd5a79147,0x06ca6351,0x14292967,
        0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13,0x650a7354,0x766a0abb,0x81c2c92e,0x92722c85,0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3,0xd192e819,0xd6990624,0xf40e3585,0x106aa070,
        0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5,0x391c0cb3,0x4ed8aa4a,0x5b9cca4f,0x682e6ff3,0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208,0x90befffa,0xa4506ceb,0xbef9a3f7,0xc67178f2};
    uint32_t h[8] = {0x6a09e667,0xbb67ae85,0x3c6ef372,0xa54ff53a,0x510e527f,0x9b05688c,0x1f83d9ab,0x5be0cd19}, w[64] = {};
    auto flip = [](uint32_t x) { return x << 24 | (x & 0xff00) << 8 | (x >> 8 & 0xff00) | x >> 24; };
    auto rot = [](uint32_t x, int n) { return x >> n | x << (32 - n); };
    w[0] = flip(static_cast<uint32_t>(v)); w[1] = flip(static_cast<uint32_t>(v >> 32)); w[2] = 0x80000000u; w[15] = 64;
    for (int i = 16; i < 64; i++) w[i] = w[i - 16] + (rot(w[i - 15], 7) ^ rot(w[i - 15], 18) ^ w[i - 15] >> 3) + w[i - 7] + (rot(w[i - 2], 17) ^ rot(w[i - 2], 19) ^ w[i - 2] >> 10);
    uint32_t a = h[0], b = h[1], c = h[2], d = h[3], e = h[4], f = h[5], g = h[6], q = h[7];
    for (int i = 0; i < 64; i++) {
        uint32_t t1 = q + (rot(e, 6) ^ rot(e, 11) ^ rot(e, 25)) + ((e & f) ^ (~e & g)) + K[i] + w[i], t2 = (rot(a, 2) ^ rot(a, 13) ^ rot(a, 22)) + ((a & b) ^ (a & c) ^ (b & c));
        q = g; g = f; f = e; e = d + t1; d = c; c = b; b = a; a = t1 + t2;
    }
    return static_cast<uint64_t>(flip(h[1] + b)) << 32 | flip(h[0] + a);
}
} // namespace detail

inline void terrain_init(TerrainState& t, int64_t seed) {
    t.seed = seed;
    nr_init(t.nr, seed);
    Xoroshiro128PP ow = Xoroshiro128PP::from_seed(static_cast<uint64_t>(seed));
    t.ow_root = XoroshiroPositional::fork(ow);
    for (int i = 0; i < OW_NUM_RANDOM; i++) { auto r = t.ow_root.from_hash(ow_random_name(i)); t.ow_random[i] = XoroshiroPositional::fork(r); }
    LegacyRandomSource ne = LegacyRandomSource::from_seed(seed);
    t.ne_root = LegacyPositional::fork(ne);
    for (int i = 0; i < NE_NUM_RANDOM; i++) { auto r = t.ne_root.from_hash(ne_random_name(i)); t.ne_random[i] = LegacyPositional::fork(r); }
    for (int i = 0; i < EN_NUM_RANDOM; i++) { auto r = t.ne_root.from_hash(en_random_name(i)); t.en_random[i] = LegacyPositional::fork(r); }

    Xoroshiro128PP r = t.ow_root.from_hash("minecraft:clay_bands");
    for (int i = 0; i < 192; i++) t.bands[i] = BlockId::TERRACOTTA;
    for (int i = 0; i < 192; i++) { i += r.next_int(5) + 1; if (i < 192) t.bands[i] = BlockId::ORANGE_TERRACOTTA; }
    auto bands = [&](int width, uint16_t block) {
        int n = r.next_int(15 - 6 + 1) + 6;
        for (int i = 0; i < n; i++) {
            int wide = width + r.next_int(3), start = r.next_int(192);
            for (int p = 0; start + p < 192 && p < wide; p++) t.bands[start + p] = block;
        }
    };
    bands(1, BlockId::YELLOW_TERRACOTTA); bands(2, BlockId::BROWN_TERRACOTTA); bands(1, BlockId::RED_TERRACOTTA);
    int white = r.next_int(15 - 9 + 1) + 9;
    auto coin = [&]() { return (r.next_u64() & 1) != 0; };
    for (int i = 0, start = 0; i < white && start < 192; start += r.next_int(16) + 4) {
        t.bands[start] = BlockId::WHITE_TERRACOTTA;
        if (start - 1 > 0 && coin()) t.bands[start - 1] = BlockId::LIGHT_GRAY_TERRACOTTA;
        if (start + 1 < 192 && coin()) t.bands[start + 1] = BlockId::LIGHT_GRAY_TERRACOTTA;
        i++;
    }
    LegacyRandomSource cold = LegacyRandomSource::from_seed(1234), icy = LegacyRandomSource::from_seed(3456), info = LegacyRandomSource::from_seed(2345);
    t.cold.shuffle(cold);
    for (int i = 0; i < 3; i++) t.icy[i].shuffle(icy);
    t.patches.shuffle(info);
    t.zoom_seed = detail::sha256_long(static_cast<uint64_t>(seed));
    t.tree[0] = overworld_biome_nodes();
    t.tree[1] = nether_biome_nodes();
}

} // namespace mccuda
