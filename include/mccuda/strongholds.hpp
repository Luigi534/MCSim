#pragma once
// The 128 chunks of the strongholds: rings around the origin, each moved to a biome the game prefers within 112 blocks
// (ChunkGeneratorStructureState.generateRingPositions and BiomeSource.findBiomeHorizontal of 26.4.1).
#include "mccuda/terrain.hpp"

namespace mccuda {

constexpr int STRONGHOLDS = 128;

MCCUDA_HD bool stronghold_likes(int b) {        // the tag stronghold_biased_to
    switch (b) {
    case Biome::PLAINS: case Biome::SUNFLOWER_PLAINS: case Biome::SNOWY_PLAINS: case Biome::ICE_SPIKES: case Biome::DESERT: case Biome::FOREST:
    case Biome::FLOWER_FOREST: case Biome::BIRCH_FOREST: case Biome::DARK_FOREST: case Biome::PALE_GARDEN: case Biome::OLD_GROWTH_BIRCH_FOREST:
    case Biome::OLD_GROWTH_PINE_TAIGA: case Biome::OLD_GROWTH_SPRUCE_TAIGA: case Biome::TAIGA: case Biome::SNOWY_TAIGA: case Biome::SAVANNA:
    case Biome::SAVANNA_PLATEAU: case Biome::WINDSWEPT_HILLS: case Biome::WINDSWEPT_GRAVELLY_HILLS: case Biome::WINDSWEPT_FOREST:
    case Biome::WINDSWEPT_SAVANNA: case Biome::JUNGLE: case Biome::SPARSE_JUNGLE: case Biome::BAMBOO_JUNGLE: case Biome::BADLANDS:
    case Biome::ERODED_BADLANDS: case Biome::WOODED_BADLANDS: case Biome::MEADOW: case Biome::CHERRY_GROVE: case Biome::GROVE:
    case Biome::SNOWY_SLOPES: case Biome::FROZEN_PEAKS: case Biome::JAGGED_PEAKS: case Biome::STONY_PEAKS: case Biome::MUSHROOM_FIELDS:
    case Biome::DRIPSTONE_CAVES: case Biome::LUSH_CAVES: case Biome::SULFUR_CAVES: case Biome::ICE_CAVES: return true;
    default: return false;
    }
}

// One stronghold: of the biomes it likes around (bx, bz), one drawn by r; where it started if there is none
MCCUDA_HD_FN void stronghold_near(const TerrainState& t, int bx, int bz, LegacyRandomSource r, int& chunk_x, int& chunk_z) {
    int qx = bx >> 2, qz = bz >> 2, radius = 112 >> 2, found = 0, last = -1;
    chunk_x = bx >> 4; chunk_z = bz >> 4;
    Climate c;
    for (int z = -radius; z <= radius; z++)
        for (int x = -radius; x <= radius; x++) {
            c.column(t, 0, (qx + x) * 4, (qz + z) * 4);
            c.height(0, 0);
            bool tie = false;
            int leaf = nearest_leaf(t.tree[0], OVERWORLD_BIOME_NODES, c.v, tie);
            // as close as the last answer: the game keeps that one
            if (tie && last >= 0 && biome_distance(t.tree[0][last], c.v) == biome_distance(t.tree[0][leaf], c.v)) leaf = last;
            last = leaf;
            if (!stronghold_likes(t.tree[0][leaf].biome)) continue;
            if (found == 0 || r.next_int(found + 1) == 0) { chunk_x = (qx + x) >> 2; chunk_z = (qz + z) >> 2; }
            found++;
        }
}

// Where the ring puts stronghold i before the biomes move it, and the die of each one's search. The rings are drawn one after the other
inline void stronghold_rings(int64_t seed, int (*block)[2], LegacyRandomSource* dice) {
    LegacyRandomSource r = LegacyRandomSource::from_seed(seed);
    const double turn = 3.14159265358979323846 * 2.0;
    double angle = r.next_double() * turn;
    int spread = 3, in_circle = 0, circle = 0;
    const int distance = 32;
    for (int i = 0; i < STRONGHOLDS; i++) {
        double dist = 4 * distance + distance * circle * 6 + (r.next_double() - 0.5) * (distance * 2.5);
        // Java's Math.round: halves up
        block[i][0] = static_cast<int>(floor(cos(angle) * dist + 0.5)) * 16 + 8;
        block[i][1] = static_cast<int>(floor(sin(angle) * dist + 0.5)) * 16 + 8;
        dice[i] = LegacyRandomSource::from_seed(r.next_long());
        angle += turn / spread;
        if (++in_circle == spread) {
            circle++;
            in_circle = 0;
            spread += 2 * spread / (circle + 1);
            if (spread > STRONGHOLDS - i) spread = STRONGHOLDS - i;
            angle += r.next_double() * turn;
        }
    }
}

} // namespace mccuda
