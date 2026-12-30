#pragma once
// Where the game may start a structure: for every structure set of 26.4.1, whether a chunk is one of its chunks. This is the grid of the
// game's data (data/minecraft/worldgen/structure_set), before the biome and the ground say which structure, if any, is built there.
// The strongholds, placed in rings around the origin by a search of the biomes, are in strongholds.hpp.
#include "mccuda/noise_primitives.hpp"

namespace mccuda {

enum StructureSetKind : int {
    SET_ABANDONED_CAMP, SET_ANCIENT_CITY, SET_BURIED_TREASURE, SET_DESERT_PYRAMID, SET_END_CITY, SET_IGLOO, SET_JUNGLE_TEMPLE, SET_MINESHAFT,
    SET_NETHER_COMPLEX, SET_NETHER_FOSSIL, SET_OCEAN_MONUMENT, SET_OCEAN_RUIN, SET_PILLAGER_OUTPOST, SET_RUINED_PORTAL, SET_SHIPWRECK,
    SET_SWAMP_HUT, SET_TRAIL_RUINS, SET_TRIAL_CHAMBERS, SET_VILLAGE, SET_WOODLAND_MANSION, STRUCTURE_SETS
};

// How a set drops some of its chunks (the game's frequency_reduction_method)
enum FrequencyKind : int { KEEP_ALL, KEEP_DEFAULT, KEEP_OUTPOST, KEEP_SALTED, KEEP_DOUBLE };

struct StructureGrid { const char* name; int spacing, separation, salt; bool triangular; FrequencyKind kind; float frequency; };

MCCUDA_HD StructureGrid structure_grid(int set) {
    switch (set) {
    case SET_ABANDONED_CAMP:    return {"abandoned_camp", 37, 8, 91231127, false, KEEP_ALL, 1.0f};
    case SET_ANCIENT_CITY:      return {"ancient_cities", 24, 8, 20083232, false, KEEP_ALL, 1.0f};
    case SET_BURIED_TREASURE:   return {"buried_treasures", 1, 0, 0, false, KEEP_SALTED, 0.01f};
    case SET_DESERT_PYRAMID:    return {"desert_pyramids", 32, 8, 14357617, false, KEEP_ALL, 1.0f};
    case SET_END_CITY:          return {"end_cities", 20, 11, 10387313, true, KEEP_ALL, 1.0f};
    case SET_IGLOO:             return {"igloos", 32, 8, 14357618, false, KEEP_ALL, 1.0f};
    case SET_JUNGLE_TEMPLE:     return {"jungle_temples", 32, 8, 14357619, false, KEEP_ALL, 1.0f};
    case SET_MINESHAFT:         return {"mineshafts", 1, 0, 0, false, KEEP_DOUBLE, 0.004f};
    case SET_NETHER_COMPLEX:    return {"nether_complexes", 27, 4, 30084232, false, KEEP_ALL, 1.0f};
    case SET_NETHER_FOSSIL:     return {"nether_fossils", 2, 1, 14357921, false, KEEP_ALL, 1.0f};
    case SET_OCEAN_MONUMENT:    return {"ocean_monuments", 32, 5, 10387313, true, KEEP_ALL, 1.0f};
    case SET_OCEAN_RUIN:        return {"ocean_ruins", 20, 8, 14357621, false, KEEP_ALL, 1.0f};
    case SET_PILLAGER_OUTPOST:  return {"pillager_outposts", 32, 8, 165745296, false, KEEP_OUTPOST, 0.2f};
    case SET_RUINED_PORTAL:     return {"ruined_portals", 40, 15, 34222645, false, KEEP_ALL, 1.0f};
    case SET_SHIPWRECK:         return {"shipwrecks", 24, 4, 165745295, false, KEEP_ALL, 1.0f};
    case SET_SWAMP_HUT:         return {"swamp_huts", 32, 8, 14357620, false, KEEP_ALL, 1.0f};
    case SET_TRAIL_RUINS:       return {"trail_ruins", 34, 8, 83469867, false, KEEP_ALL, 1.0f};
    case SET_TRIAL_CHAMBERS:    return {"trial_chambers", 34, 12, 94251327, false, KEEP_ALL, 1.0f};
    case SET_VILLAGE:           return {"villages", 34, 8, 10387312, false, KEEP_ALL, 1.0f};
    default:                    return {"woodland_mansions", 80, 20, 10387319, true, KEEP_ALL, 1.0f};
    }
}

// The game's setLargeFeatureWithSalt
MCCUDA_HD LegacyRandomSource salted_random(int64_t seed, int x, int z, int salt) {
    return LegacyRandomSource::from_seed(static_cast<int64_t>(static_cast<uint64_t>(static_cast<int64_t>(x)) * 341873128712ULL
        + static_cast<uint64_t>(static_cast<int64_t>(z)) * 132897987541ULL + static_cast<uint64_t>(seed) + static_cast<uint64_t>(static_cast<int64_t>(salt))));
}

// The game's setLargeFeatureSeed: also how a set with several structures chooses among them
MCCUDA_HD LegacyRandomSource large_feature_random(int64_t seed, int x, int z) {
    LegacyRandomSource r = LegacyRandomSource::from_seed(seed);
    uint64_t a = static_cast<uint64_t>(r.next_long()), b = static_cast<uint64_t>(r.next_long());
    return LegacyRandomSource::from_seed(static_cast<int64_t>(static_cast<uint64_t>(static_cast<int64_t>(x)) * a
        ^ static_cast<uint64_t>(static_cast<int64_t>(z)) * b ^ static_cast<uint64_t>(seed)));
}

MCCUDA_HD bool structure_frequency_keeps(const StructureGrid& g, int64_t seed, int x, int z) {
    switch (g.kind) {
    case KEEP_ALL: return true;
    // The game passes (seed, salt, x, z) where (seed, x, z, salt) is expected
    case KEEP_DEFAULT: { LegacyRandomSource r = salted_random(seed, g.salt, x, z); return static_cast<float>(r.next_bits(24)) * 5.9604645E-8f < g.frequency; }
    case KEEP_OUTPOST: {
        LegacyRandomSource r = LegacyRandomSource::from_seed(static_cast<int64_t>(static_cast<int64_t>((x >> 4) ^ ((z >> 4) << 4))) ^ seed);
        r.next_int();
        return r.next_int(static_cast<int>(1.0f / g.frequency)) == 0;
    }
    case KEEP_SALTED: { LegacyRandomSource r = salted_random(seed, x, z, 10387320); return static_cast<float>(r.next_bits(24)) * 5.9604645E-8f < g.frequency; }
    default: { LegacyRandomSource r = large_feature_random(seed, x, z); return r.next_double() < static_cast<double>(g.frequency); }
    }
}

// The one chunk of its grid cell, and whether the set keeps it
MCCUDA_HD bool structure_grid_chunk(const StructureGrid& g, int64_t seed, int x, int z) {
    int gx = x / g.spacing - (x % g.spacing < 0), gz = z / g.spacing - (z % g.spacing < 0), limit = g.spacing - g.separation;
    LegacyRandomSource r = salted_random(seed, gx, gz, g.salt);
    int sx = r.next_int(limit); if (g.triangular) sx = (sx + r.next_int(limit)) / 2;
    int sz = r.next_int(limit); if (g.triangular) sz = (sz + r.next_int(limit)) / 2;
    return gx * g.spacing + sx == x && gz * g.spacing + sz == z && structure_frequency_keeps(g, seed, x, z);
}

MCCUDA_HD bool structure_chunk(int set, int64_t seed, int x, int z) {
    if (!structure_grid_chunk(structure_grid(set), seed, x, z)) return false;
    if (set != SET_PILLAGER_OUTPOST) return true;
    StructureGrid villages = structure_grid(SET_VILLAGE);        // no outpost within 10 chunks of a village's chunk
    for (int i = x - 10; i <= x + 10; i++)
        for (int k = z - 10; k <= z + 10; k++)
            if (structure_grid_chunk(villages, seed, i, k)) return false;
    return true;
}

} // namespace mccuda
