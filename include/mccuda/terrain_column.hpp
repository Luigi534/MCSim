#pragma once
// What the material rules of Minecraft 26.4.1 ask about one block of a column (MaterialRuleContext, MaterialSystem, Biome's
// temperature). Included by generated/terrain_rules.hpp, between the tables and the rules themselves.
#include <climits>

namespace mccuda {

// Mth.sin / Mth.cos of 26.4.1: a table of 65536 floats
MCCUDA_HD float table_sin(int64_t i) {
    i &= 65535;
    if ((i & 16383) == 0) return i == 16384 ? 1.0f : i == 49152 ? -1.0f : 0.0f;
    return static_cast<float>(sin(static_cast<double>(i) / 10430.378350470453));
}
MCCUDA_HD float game_sin(double r) {
    return r >= 0.0 ? table_sin(static_cast<int64_t>(r * 10430.378350470453 + 0.5)) : -table_sin(static_cast<int64_t>(-r * 10430.378350470453 + 0.5));
}
MCCUDA_HD float game_cos(double r) { return table_sin(static_cast<int64_t>((r >= 0.0 ? r : -r) * 10430.378350470453 + 16384.0 + 0.5)); }

// Mth.getSeed: the number every "random at this block" starts from
MCCUDA_HD int64_t position_seed(int x, int y, int z) {
    int64_t s = static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(x) * 3129871u));
    uint64_t u = static_cast<uint64_t>(s) ^ (static_cast<uint64_t>(static_cast<int64_t>(z)) * 116129781ull) ^ static_cast<uint64_t>(static_cast<int64_t>(y));
    u = u * u * 42317861ull + u * 11ull;
    return static_cast<int64_t>(u) >> 16;
}
MCCUDA_HD Xoroshiro128PP random_at(const XoroshiroPositional& p, int x, int y, int z) {
    uint64_t lo = static_cast<uint64_t>(position_seed(x, y, z)) ^ p.seed_lo, hi = p.seed_hi;
    if (lo == 0 && hi == 0) { lo = 0x9E3779B97F4A7C15ULL; hi = 0x6A09E667F3BCC909ULL; }
    return {lo, hi};
}
MCCUDA_HD LegacyRandomSource random_at(const LegacyPositional& p, int x, int y, int z) { return LegacyRandomSource::from_seed(position_seed(x, y, z) ^ p.seed); }
MCCUDA_HD float next_float(Xoroshiro128PP& r) { return r.next_float(); }
MCCUDA_HD float next_float(LegacyRandomSource& r) { return static_cast<float>(r.next_bits(24)) * 5.9604645e-8f; }

// Everything a seed decides about the ground of its three dimensions
struct TerrainState {
    NoiseRouterState nr;
    XoroshiroPositional ow_root, ow_random[OW_NUM_RANDOM];
    LegacyPositional ne_root, ne_random[NE_NUM_RANDOM], en_random[EN_NUM_RANDOM];
    uint16_t bands[192];
    EndIslandState cold, icy[3], patches;   // simplex noises with fixed seeds: temperature, frozen seas, "biome info"
    uint64_t zoom_seed;                     // of the wobbly borders between biomes
    int64_t seed;
    const BiomeNode* tree[2];               // Overworld, Nether; on the card a copy there
};

constexpr int NO_WATER = INT_MIN;

MCCUDA_HD bool between(float v, double low, double high) { return static_cast<double>(v) >= low && static_cast<double>(v) <= high; }

// Biome.getTemperature
MCCUDA_HD_FN float biome_temperature(const TerrainState& t, int biome, int x, int y, int z, int sea) {
    float base = Biome::temperature(biome);
    if (Biome::patchy_ice(biome)) {
        auto icy = [&](double a, double b) -> float {
            float v = 0.0f;
            v += 0.14285715f * t.icy[0].simplex2d(a, b);
            v += 0.2857143f * t.icy[1].simplex2d(a * 0.5, b * 0.5);
            v += 0.5714286f * t.icy[2].simplex2d(a * 0.25, b * 0.25);
            return v;
        };
        double large = icy(x * 0.05, z * 0.05) * 7.0f, edge = t.patches.simplex2d(x * 0.2, z * 0.2);
        if (large + edge < 0.3 && t.patches.simplex2d(x * 0.09, z * 0.09) < 0.8) base = 0.2f;
    }
    int snow = sea + 17;
    if (y <= snow) return base;
    float v = t.cold.simplex2d(static_cast<float>(x) / 8.0f, static_cast<float>(z) / 8.0f) * 8.0f;
    return base - (v + static_cast<float>(y) - static_cast<float>(snow)) * 0.05f / 40.0f;
}

struct TerrainWork;
MCCUDA_HD_FN int block_biome(const TerrainState& t, const TerrainWork& w, int x, int y, int z);
MCCUDA_HD_FN float chunk_surface(const TerrainState& t, const TerrainWork& w, int x, int z);

struct Column {
    const TerrainState& t;
    const TerrainWork& w;
    const CellCache& cc;
    int dim, low, high, sea;
    int x = 0, y = 0, z = 0, slope_x = 0, slope_z = 0, surface_depth = 0;
    int above = 0, below = 0, water = NO_WATER;
    int biome_ = -1, surface_ = INT_MIN;
    bool has_secondary = false;
    float secondary_ = 0.0f;
    uint32_t known = 0;
    float flat[MAX_FLAT_NOISES];

    MCCUDA_HD Column(const TerrainState& t, const TerrainWork& w, const CellCache& cc, int dim, int low, int high, int sea)
        : t(t), w(w), cc(cc), dim(dim), low(low), high(high), sea(sea) {}

    MCCUDA_HD void start(int bx, int bz, int sx, int sz) {
        x = bx; z = bz; slope_x = sx; slope_z = sz;
        known = 0; surface_ = INT_MIN; has_secondary = false; biome_ = -1;
        if (dim == 2) { surface_depth = 0; return; }    // the End's rule is one block
        double noise, more;
        if (dim == 0) { auto r = random_at(t.ow_root, x, 0, z); more = r.next_double(); noise = t.nr.ow_noises[OW_SURFACE].get(x, 0.0, z); }
        else          { auto r = random_at(t.ne_root, x, 0, z); more = r.next_double(); noise = t.nr.ne_noises[NE_SURFACE].get(x, 0.0, z); }
        surface_depth = static_cast<int>(noise * 2.75 + 3.0 + more * 0.25);
    }
    MCCUDA_HD void at(int stone_above, int stone_below, int water_top, int by) { above = stone_above; below = stone_below; water = water_top; y = by; biome_ = -1; }

    MCCUDA_HD int biome() { if (biome_ < 0) biome_ = block_biome(t, w, x, y, z); return biome_; }
    MCCUDA_HD bool biome_in(uint64_t a, uint64_t b) { int i = biome(); return ((i < 64 ? a >> i : b >> (i - 64)) & 1) != 0; }
    MCCUDA_HD bool cold() { return !(biome_temperature(t, biome(), x, y, z, sea) >= 0.15f); }
    MCCUDA_HD float noise2(int k, const NormalNoiseState& n) {
        if (!(known >> k & 1)) { flat[k] = n.get(x, 0.0, z); known |= 1u << k; }
        return flat[k];
    }
    MCCUDA_HD float noise3(const NormalNoiseState& n) const { return n.get(x, y, z); }
    MCCUDA_HD int min_surface() {
        if (surface_ == INT_MIN) surface_ = static_cast<int>(floorf(chunk_surface(t, w, x, z))) + surface_depth - 8;
        return surface_;
    }
    MCCUDA_HD int secondary(int range) {
        if (!has_secondary) {
            secondary_ = dim == 0 ? t.nr.ow_noises[OW_SURFACE_SECONDARY].get(x, 0.0, z) : t.nr.ne_noises[NE_SURFACE_SECONDARY].get(x, 0.0, z);
            has_secondary = true;
        }
        double a = (static_cast<double>(secondary_) - -1.0) / (1.0 - -1.0);
        return static_cast<int>(0.0 + a * (static_cast<double>(range) - 0.0));
    }
    template <typename P> MCCUDA_HD bool fades(const P& random, int all, int none) const {
        if (y <= all) return true;
        if (y >= none) return false;
        double a = (static_cast<double>(y) - all) / (static_cast<double>(none) - all), chance = 1.0 + a * (0.0 - 1.0);
        auto r = random_at(random, x, y, z);
        return static_cast<double>(next_float(r)) < chance;
    }
    MCCUDA_HD int band() const {
        int offset = static_cast<int>(floor(static_cast<double>(t.nr.ow_noises[OW_CLAY_BANDS_OFFSET].get(x, 0.0, z) * 4.0f) + 0.5));
        return t.bands[(y + offset + 192) % 192];
    }
    template <typename P, typename D, typename R, typename G>
    MCCUDA_HD int vein(const P& random, D density, R richness, G gap, int ore, int raw, int filler, float raw_chance) const {
        float d = density(t.nr, cc, x, y, z);
        if (d <= 0.0f) return -1;
        auto r = random_at(random, x, y, z);
        if (next_float(r) > d) return -1;
        float rich = richness(t.nr, cc, x, y, z);
        if (next_float(r) < rich && gap(t.nr, cc, x, y, z) < 0.0f) return next_float(r) < raw_chance ? raw : ore;
        return filler;
    }
};

} // namespace mccuda
