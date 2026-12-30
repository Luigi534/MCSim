// Made by tools/compile_features.py from the game's data: do not edit
#pragma once
#include "mccuda/features.hpp"

namespace mccuda {

struct PlacedFeature { int index, step; uint64_t biomes[2]; };
constexpr int FEATURES = 239;
MCCUDA_HD int feature_first(int dim) { constexpr int f[] = {0, 197, 234, 239}; return f[dim]; }
MCCUDA_HD_FN PlacedFeature placed_feature(int f) {
    static constexpr PlacedFeature t[] = {{0, 1, {0xa7f7bfeffff1f77bull, 0xfull}}, {1, 1, {0xa7f7bfeffff1f77bull, 0xfull}}, {2, 1, {0x80000000000000ull, 0x0ull}}, {3, 1, {0x80000000000000ull, 0x0ull}}, {0, 2, {0x801000ull, 0x0ull}}, {1, 2, {0x801000ull, 0x0ull}}, {2, 2, {0xa7f7bfeffff1ff7bull, 0xfull}}, {3, 2, {0x8000000ull, 0x0ull}}, {4, 2, {0x10000ull, 0x0ull}}, {5, 2, {0x18000000000ull, 0x0ull}}, {0, 3, {0x200000200008000ull, 0x0ull}}, {1, 3, {0x200000200008000ull, 0x0ull}}, {2, 3, {0xa7f7bfeffff1ff7bull, 0xfull}}, {3, 3, {0xa7f7bfeffff1ff7bull, 0xfull}}, {0, 4, {0x10000000ull, 0x0ull}}, {1, 4, {0x10000000ull, 0x0ull}}, {2, 4, {0x8000ull, 0x0ull}}, {3, 4, {0x801000ull, 0x0ull}}, {0, 6, {0xa7f7bfeff7f1ff7bull, 0xfull}}, {1, 6, {0xa7f7bfeff7f1ff7bull, 0xfull}}, {2, 6, {0xa7f7bfeff7f1ff7bull, 0xfull}}, {3, 6, {0xa7f7bfeff7f1ff7bull, 0xfull}}, {4, 6, {0xa7f7bfeff7f1ff7bull, 0xfull}}, {5, 6, {0xa7f7bfeff7f1ff7bull, 0xfull}}, {6, 6, {0xa7f7bfeff7f1ff7bull, 0xfull}}, {7, 6, {0xa7f7bfeff7f1ff7bull, 0xfull}}, {8, 6, {0xa7f7bfeffff1ff7bull, 0xfull}}, {9, 6, {0x8000000ull, 0x0ull}}, {10, 6, {0x8000000ull, 0x0ull}}, {11, 6, {0x8000000ull, 0x0ull}}, {12, 6, {0x8000000ull, 0x0ull}}, {13, 6, {0x8000000ull, 0x0ull}}, {14, 6, {0x8000000ull, 0x0ull}}, {15, 6, {0x8000000ull, 0x0ull}}, {16, 6, {0x8000000ull, 0x0ull}}, {17, 6, {0x8000000ull, 0x0ull}}, {18, 6, {0x8000000ull, 0x0ull}}, {19, 6, {0x8000000ull, 0x0ull}}, {20, 6, {0x8000000ull, 0x0ull}}, {21, 6, {0x8000000ull, 0x0ull}}, {22, 6, {0x8000000ull, 0x0ull}}, {23, 6, {0x8000000ull, 0x0ull}}, {24, 6, {0x8000000ull, 0x0ull}}, {25, 6, {0x8000000ull, 0x0ull}}, {26, 6, {0x8000000ull, 0x0ull}}, {27, 6, {0x8000000ull, 0x0ull}}, {28, 6, {0x8000000ull, 0x0ull}}, {29, 6, {0x8000000ull, 0x0ull}}, {30, 6, {0xa7f7bfeff7f1ff7bull, 0xfull}}, {31, 6, {0xa7f7bfeff7f1ff7bull, 0xfull}}, {32, 6, {0xa7f7bfeff7f1ff7bull, 0xfull}}, {33, 6, {0xa7f7bfeff7f1ff7bull, 0xfull}}, {34, 6, {0xa7f7bfeff7f1ff7bull, 0xfull}}, {35, 6, {0xa7f7bfeff7f1ff7bull, 0xfull}}, {36, 6, {0xa7f7bfeff7f1ff7bull, 0xfull}}, {37, 6, {0xa7f7bfeff7f1ff7bull, 0xfull}}, {38, 6, {0xa7f7bfeff7f1ff7bull, 0xfull}}, {39, 6, {0xa7f7bfeff7f1ff7bull, 0xfull}}, {40, 6, {0xa7f7bfeff7f1ff7bull, 0xfull}}, {41, 6, {0xa7f7bfeff7f1ff7bull, 0xfull}}, {42, 6, {0xa7f7bfeff7f1ff7bull, 0xfull}}, {43, 6, {0xa7f7bfeff7f1ff7bull, 0xfull}}, {44, 6, {0xa7f7bfeff7f1ff7bull, 0xfull}}, {45, 6, {0x10000ull, 0x0ull}}, {46, 6, {0xa7f7bfeff7f0ff7bull, 0xfull}}, {47, 6, {0xa7f7bfeff7f1ff7bull, 0xfull}}, {48, 6, {0x100000000ull, 0x0ull}}, {49, 6, {0x100001ull, 0x8ull}}, {50, 6, {0x200000000ull, 0x0ull}}, {51, 6, {0xa5f7bfedfff1ff7bull, 0xfull}}, {52, 6, {0xa7f7bfeffff1ff7bull, 0xfull}}, {53, 6, {0xa5f7bfedfff1ff7bull, 0xfull}}, {54, 6, {0x8022000425000020ull, 0x3ull}}, {0, 7, {0x8000000ull, 0x0ull}}, {1, 7, {0x8000000ull, 0x0ull}}, {2, 7, {0x8000000ull, 0x0ull}}, {3, 7, {0x8000000ull, 0x0ull}}, {4, 7, {0x800ull, 0x0ull}}, {5, 7, {0x800ull, 0x0ull}}, {6, 7, {0x80000000000000ull, 0x0ull}}, {7, 7, {0x80000000000000ull, 0x0ull}}, {8, 7, {0x10000ull, 0x0ull}}, {9, 7, {0x10000ull, 0x0ull}}, {10, 7, {0x8022000425000020ull, 0x3ull}}, {0, 8, {0xa7f7bfeffff1f77bull, 0xfull}}, {1, 8, {0xa7f7bfeffff1f77bull, 0xfull}}, {2, 8, {0x2000025000000ull, 0x0ull}}, {0, 9, {0xa7f7bfeff7f1ff7bull, 0xfull}}, {1, 9, {0x0ull, 0x4ull}}, {2, 9, {0x2ull, 0x0ull}}, {3, 9, {0x2ull, 0x0ull}}, {4, 9, {0x10000000000000ull, 0x0ull}}, {5, 9, {0x100ull, 0x0ull}}, {6, 9, {0x100ull, 0x0ull}}, {7, 9, {0x100ull, 0x0ull}}, {8, 9, {0x0ull, 0x8ull}}, {9, 9, {0x40000000ull, 0x0ull}}, {10, 9, {0x40000000ull, 0x0ull}}, {11, 9, {0x300000000000ull, 0x0ull}}, {12, 9, {0x300000000000ull, 0x0ull}}, {13, 9, {0x10300040000002ull, 0x0ull}}, {14, 9, {0x10000040000002ull, 0x0ull}}, {15, 9, {0x300000000000ull, 0x0ull}}, {16, 9, {0x20000000000ull, 0x0ull}}, {17, 9, {0x20000000000ull, 0x0ull}}, {18, 9, {0x20000000000ull, 0x0ull}}, {19, 9, {0x20000000000ull, 0x0ull}}, {20, 9, {0x200ull, 0x0ull}}, {21, 9, {0x200000ull, 0x0ull}}, {22, 9, {0x200000ull, 0x0ull}}, {23, 9, {0x200000ull, 0x0ull}}, {24, 9, {0x4000400210ull, 0x0ull}}, {25, 9, {0x4000000010ull, 0x0ull}}, {26, 9, {0x4000000000ull, 0x0ull}}, {27, 9, {0x10ull, 0x0ull}}, {28, 9, {0x400000ull, 0x0ull}}, {29, 9, {0x180040500010820ull, 0x0ull}}, {30, 9, {0x100000000ull, 0x0ull}}, {31, 9, {0x100000000ull, 0x0ull}}, {32, 9, {0x100000000ull, 0x0ull}}, {33, 9, {0x100000000ull, 0x0ull}}, {34, 9, {0x100000000ull, 0x0ull}}, {35, 9, {0x100000000ull, 0x0ull}}, {36, 9, {0x100000000ull, 0x0ull}}, {37, 9, {0x100000000000000ull, 0x0ull}}, {38, 9, {0x400000000ull, 0x0ull}}, {39, 9, {0x400000000ull, 0x0ull}}, {40, 9, {0x400000000ull, 0x0ull}}, {41, 9, {0x400000000ull, 0x0ull}}, {42, 9, {0x8000000000000000ull, 0x0ull}}, {43, 9, {0x404018000000000ull, 0x0ull}}, {44, 9, {0x8000000000ull, 0x0ull}}, {45, 9, {0x10000000000ull, 0x0ull}}, {46, 9, {0x404000000000000ull, 0x0ull}}, {47, 9, {0x4000000ull, 0x0ull}}, {48, 9, {0x0ull, 0x3ull}}, {49, 9, {0x1000010000000ull, 0x0ull}}, {50, 9, {0x200000000ull, 0x0ull}}, {51, 9, {0x200000000000000ull, 0x0ull}}, {52, 9, {0x200000000000000ull, 0x0ull}}, {53, 9, {0x2000082082807440ull, 0x0ull}}, {54, 9, {0x80000c4002400010ull, 0x3ull}}, {55, 9, {0x100040000010800ull, 0x0ull}}, {56, 9, {0x100040000010800ull, 0x0ull}}, {57, 9, {0x100040000010820ull, 0x0ull}}, {58, 9, {0x20ull, 0x0ull}}, {59, 9, {0x20ull, 0x0ull}}, {60, 9, {0xa44589e092c0f658ull, 0x7ull}}, {61, 9, {0x18000000000ull, 0x0ull}}, {62, 9, {0x24000400310ull, 0x0ull}}, {63, 9, {0x404000000000000ull, 0x0ull}}, {64, 9, {0x200000200000000ull, 0x4ull}}, {65, 9, {0x200018200000000ull, 0x0ull}}, {66, 9, {0x18000000000ull, 0x0ull}}, {67, 9, {0x18000000000ull, 0x0ull}}, {68, 9, {0x200000200000000ull, 0x0ull}}, {69, 9, {0x200000000000000ull, 0x0ull}}, {70, 9, {0x200000000000000ull, 0x0ull}}, {71, 9, {0xa041882092b0f449ull, 0xbull}}, {72, 9, {0x8000ull, 0x0ull}}, {73, 9, {0x8000ull, 0x0ull}}, {74, 9, {0x100001ull, 0x8ull}}, {75, 9, {0x100001ull, 0x8ull}}, {76, 9, {0xe351bdf0d2f1fedbull, 0xfull}}, {77, 9, {0xe351bdf0d2f1fedbull, 0xfull}}, {78, 9, {0x8000ull, 0x0ull}}, {79, 9, {0x100001ull, 0x8ull}}, {80, 9, {0x200ull, 0x0ull}}, {81, 9, {0x200000000000000ull, 0x0ull}}, {82, 9, {0x800000000ull, 0x0ull}}, {83, 9, {0x404000800000000ull, 0x0ull}}, {84, 9, {0x404000800000000ull, 0x0ull}}, {85, 9, {0xa757bfe0d6f1fe5bull, 0xfull}}, {86, 9, {0x8000ull, 0x0ull}}, {87, 9, {0x100001ull, 0x8ull}}, {88, 9, {0x200000000000000ull, 0x0ull}}, {89, 9, {0x200000000000000ull, 0x0ull}}, {90, 9, {0x200000200000000ull, 0x0ull}}, {91, 9, {0xa555bfe8d2e0765aull, 0x7ull}}, {92, 9, {0xa555bfead2f0765bull, 0xfull}}, {93, 9, {0x80000000000ull, 0x0ull}}, {94, 9, {0x10000040000002ull, 0x0ull}}, {95, 9, {0x10000000000000ull, 0x0ull}}, {96, 9, {0x40000002ull, 0x0ull}}, {97, 9, {0x400018000000000ull, 0x0ull}}, {98, 9, {0x4000000000000ull, 0x0ull}}, {99, 9, {0x2000000000000000ull, 0x0ull}}, {100, 9, {0x2000000080000000ull, 0x0ull}}, {101, 9, {0x2000000000000000ull, 0x0ull}}, {102, 9, {0x2000ull, 0x0ull}}, {103, 9, {0x80002000ull, 0x0ull}}, {104, 9, {0x2000000000ull, 0x0ull}}, {105, 9, {0x4000ull, 0x0ull}}, {106, 9, {0x40ull, 0x0ull}}, {107, 9, {0x400ull, 0x0ull}}, {108, 9, {0x2000004440ull, 0x0ull}}, {0, 10, {0xa7f7bfeffff1ff7bull, 0xfull}}, {0, 2, {0x8000000000000ull, 0x0ull}}, {0, 4, {0x4ull, 0x0ull}}, {1, 4, {0x4ull, 0x0ull}}, {2, 4, {0x4ull, 0x0ull}}, {0, 7, {0x4ull, 0x0ull}}, {1, 7, {0x4ull, 0x0ull}}, {2, 7, {0x4ull, 0x0ull}}, {3, 7, {0x4008001000000080ull, 0x0ull}}, {4, 7, {0x4008001000000084ull, 0x0ull}}, {5, 7, {0x4008001000000004ull, 0x0ull}}, {6, 7, {0x4008001000000084ull, 0x0ull}}, {7, 7, {0x4008001000000084ull, 0x0ull}}, {8, 7, {0x8000000000000ull, 0x0ull}}, {9, 7, {0x1000000004ull, 0x0ull}}, {10, 7, {0x1000000004ull, 0x0ull}}, {11, 7, {0x4008001000000084ull, 0x0ull}}, {12, 7, {0x4ull, 0x0ull}}, {13, 7, {0x4ull, 0x0ull}}, {14, 7, {0x4ull, 0x0ull}}, {15, 7, {0x4008001000000080ull, 0x0ull}}, {16, 7, {0x8000000000000ull, 0x0ull}}, {17, 7, {0x4008001000000080ull, 0x0ull}}, {18, 7, {0x4008001000000080ull, 0x0ull}}, {19, 7, {0x4008001000000080ull, 0x0ull}}, {20, 7, {0x4008001000000080ull, 0x0ull}}, {21, 7, {0x4008001000000084ull, 0x0ull}}, {22, 7, {0x4008001000000084ull, 0x0ull}}, {0, 9, {0x4008001000000080ull, 0x0ull}}, {1, 9, {0xe351bdf0d2f1fedbull, 0xfull}}, {2, 9, {0xe351bdf0d2f1fedbull, 0xfull}}, {3, 9, {0x4000000000000000ull, 0x0ull}}, {4, 9, {0x4000000000000000ull, 0x0ull}}, {5, 9, {0x4000000000000000ull, 0x0ull}}, {6, 9, {0x4000000000000000ull, 0x0ull}}, {7, 9, {0x80ull, 0x0ull}}, {8, 9, {0x80ull, 0x0ull}}, {9, 9, {0x80ull, 0x0ull}}, {0, 0, {0x400000000000ull, 0x0ull}}, {0, 4, {0x40000ull, 0x0ull}}, {1, 4, {0x800000000000000ull, 0x0ull}}, {0, 9, {0x40000ull, 0x0ull}}, {0, 10, {0x800000000000000ull, 0x0ull}}};
    return t[f];
}
MCCUDA_HD bool has_feature(int biome, int f) { PlacedFeature p = placed_feature(f); return p.biomes[biome >> 6] >> (biome & 63) & 1; }
inline const char* feature_name(int f) { static const char* n[] = {"lake_lava_underground", "lake_lava_surface", "rooted_sulfur_spring", "sulfur_pool", "iceberg_packed", "iceberg_blue", "amethyst_geode", "large_icicle", "large_dripstone", "forest_rock", "fossil_upper", "fossil_lower", "monster_room", "monster_room_deep", "ice_spike", "ice_patch", "desert_well", "blue_ice", "ore_dirt", "ore_gravel", "ore_granite_upper", "ore_granite_lower", "ore_diorite_upper", "ore_diorite_lower", "ore_andesite_upper", "ore_andesite_lower", "ore_tuff", "ice_cave_ore_coal_upper", "ice_cave_ore_coal_lower", "ice_cave_ore_iron_upper", "ice_cave_ore_iron_middle", "ice_cave_ore_iron_small", "ice_cave_ore_gold", "ice_cave_ore_gold_lower", "ice_cave_ore_redstone", "ice_cave_ore_redstone_lower", "ice_cave_ore_diamond", "ice_cave_ore_diamond_medium", "ice_cave_ore_diamond_large", "ice_cave_ore_diamond_buried", "ice_cave_ore_lapis", "ice_cave_ore_lapis_buried", "ice_cave_ore_copper", "ice_cave_ore_gravel", "ice_cave_ore_diorite_upper", "ice_cave_ore_diorite_lower", "ice_cave_ore_andesite_upper", "ice_cave_ore_andesite_lower", "ore_coal_upper", "ore_coal_lower", "ore_iron_upper", "ore_iron_middle", "ore_iron_small", "ore_gold", "ore_gold_lower", "ore_redstone", "ore_redstone_lower", "ore_diamond", "ore_diamond_medium", "ore_diamond_large", "ore_diamond_buried", "ore_lapis", "ore_lapis_buried", "ore_copper_large", "ore_copper", "underwater_magma", "ore_clay", "ore_gold_extra", "disk_grass", "disk_sand", "disk_clay", "disk_gravel", "ore_emerald", "snow_layers", "ice_crystals", "icicle_cluster", "ice_crevasse", "sculk_vein", "sculk_patch_deep_dark", "sulfur_spike_cluster", "sulfur_spike", "dripstone_cluster", "pointed_dripstone", "ore_infested", "spring_water", "spring_lava", "spring_lava_frozen", "glow_lichen", "trees_windswept_savanna", "bamboo", "bamboo_vegetation", "trees_sparse_jungle", "trees_dappled_forest", "brown_mushroom_dappled_forest", "patch_red_shrub", "trees_badlands", "bamboo_light", "trees_jungle", "patch_tall_grass", "trees_savanna", "flower_warm", "patch_grass_jungle", "patch_grass_savanna", "pale_garden_vegetation", "pale_moss_patch", "pale_garden_flowers", "flower_pale_garden", "dark_forest_vegetation", "flower_forest_flowers", "trees_flower_forest", "flower_flower_forest", "forest_flowers", "wildflowers_birch_forest", "birch_tall", "trees_birch", "trees_birch_and_oak_leaf_litter", "patch_tall_grass_2", "lush_caves_ceiling_vegetation", "cave_vines", "lush_caves_clay", "lush_caves_vegetation", "rooted_azalea_tree", "spore_blossom", "classic_vines_cave_feature", "patch_sunflower", "patch_grass_meadow", "flower_meadow", "trees_meadow", "wildflowers_meadow", "trees_windswept_forest", "patch_large_fern", "trees_old_growth_pine_taiga", "trees_old_growth_spruce_taiga", "trees_taiga", "trees_grove", "trees_windswept_hills", "trees_snowy", "trees_mangrove", "trees_swamp", "flower_swamp", "trees_water", "patch_bush", "trees_plains", "flower_plains", "patch_grass_plain", "flower_cherry", "trees_cherry", "flower_default", "patch_grass_taiga", "patch_grass_forest", "patch_grass_taiga_2", "patch_grass_normal", "patch_dead_bush", "brown_mushroom_old_growth", "red_mushroom_old_growth", "patch_waterlily", "brown_mushroom_swamp", "red_mushroom_swamp", "patch_grass_badlands", "patch_dry_grass_desert", "patch_dead_bush_2", "patch_dry_grass_badlands", "patch_dead_bush_badlands", "brown_mushroom_normal", "red_mushroom_normal", "patch_sugar_cane_desert", "patch_sugar_cane_badlands", "patch_leaf_litter", "patch_sugar_cane_swamp", "mushroom_island_vegetation", "brown_mushroom_taiga", "red_mushroom_taiga", "patch_pumpkin", "patch_cactus_desert", "patch_cactus_decorated", "patch_firefly_bush_swamp", "patch_firefly_bush_near_water_swamp", "seagrass_swamp", "patch_sugar_cane", "patch_firefly_bush_near_water", "seagrass_river", "vines", "patch_melon_sparse", "patch_melon", "patch_berry_common", "patch_berry_rare", "warm_ocean_vegetation", "seagrass_warm", "sea_pickle", "seagrass_deep_warm", "kelp_warm", "seagrass_normal", "seagrass_deep", "seagrass_cold", "seagrass_deep_cold", "kelp_cold", "freeze_top_layer", "basalt_pillar", "delta", "small_basalt_columns", "large_basalt_columns", "basalt_blobs", "blackstone_blobs", "spring_delta", "spring_open", "patch_fire", "patch_soul_fire", "glowstone_extra", "glowstone", "patch_crimson_roots", "brown_mushroom_nether", "red_mushroom_nether", "ore_magma", "spring_closed_double", "ore_gold_deltas", "ore_quartz_deltas", "spring_closed", "ore_soul_sand", "ore_gravel_nether", "ore_blackstone", "ore_gold_nether", "ore_quartz_nether", "ore_ancient_debris_large", "ore_debris_small", "spring_lava", "brown_mushroom_normal", "red_mushroom_normal", "warped_fungi", "warped_forest_vegetation", "nether_sprouts", "twisting_vines", "weeping_vines", "crimson_fungi", "crimson_forest_vegetation", "end_island_decorated", "end_gateway_return", "end_spike", "chorus_plant", "end_platform"}; return f < FEATURES ? n[f] : nullptr; }
inline bool feature_written(int f) { constexpr bool w[] = {true, true, false, true, true, true, true, true, true, true, false, false, true, true, true, true, false, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true}; return w[f]; }

MCCUDA_HD_FN int ore_target(int list, int b, int y) {
    switch (list) {
    case 0: if (block_in(6, b)) return 10; break;
    case 1: if (block_in(6, b)) return 127; break;
    case 2: if (block_in(6, b)) return 2; break;
    case 3: if (block_in(6, b)) return 4; break;
    case 4: if (block_in(6, b)) return 6; break;
    case 5: if (block_in(6, b)) return 27650; break;
    case 6: if (block_in(10, b)) return 1; if (b == 1266) return 35891; if (((y >= 4 && y <= 2031) && (b == 1085 || block_in(11, b)))) return 1; if ((b == 1085 || block_in(11, b))) return 35891; break;
    case 7: if (block_in(10, b)) return 136; if (b == 1266) return 137; if (((y >= 4 && y <= 2031) && b == 1085)) return 136; if (b == 1085) return 137; break;
    case 8: if (block_in(10, b)) return 134; if (b == 1266) return 135; if (((y >= 4 && y <= 2031) && b == 1085)) return 134; if (b == 1085) return 135; break;
    case 9: if (block_in(10, b)) return 132; if (b == 1266) return 133; if (((y >= 4 && y <= 2031) && b == 1085)) return 132; if (b == 1085) return 133; break;
    case 10: if (block_in(10, b)) return 8552; if (b == 1266) return 8554; if (((y >= 4 && y <= 2031) && b == 1085)) return 8552; if (b == 1085) return 8554; break;
    case 11: if (block_in(10, b)) return 6863; if (b == 1266) return 6864; if (((y >= 4 && y <= 2031) && b == 1085)) return 6863; if (b == 1085) return 6864; break;
    case 12: if (block_in(10, b)) return 662; if (b == 1266) return 663; if (((y >= 4 && y <= 2031) && b == 1085)) return 662; if (b == 1085) return 663; break;
    case 13: if (block_in(10, b)) return 33224; if (b == 1266) return 33225; if (((y >= 4 && y <= 2031) && b == 1085)) return 33224; if (b == 1085) return 33225; break;
    case 14: if ((block_in(6, b) || block_in(11, b))) return 127; break;
    case 15: if ((block_in(6, b) || block_in(11, b))) return 4; break;
    case 16: if ((block_in(6, b) || block_in(11, b))) return 6; break;
    case 17: if (block_in(6, b)) return 9027; break;
    case 18: if (block_in(10, b)) return 11728; if (b == 1266) return 11729; if (((y >= 4 && y <= 2031) && b == 1085)) return 11728; if (b == 1085) return 11729; break;
    case 19: if (block_in(10, b)) return 9907; if (b == 1266) return 37541; if (((y >= 4 && y <= 2031) && b == 1085)) return 9907; if (b == 1085) return 37541; break;
    case 20: if (b == 338) return 17655; break;
    case 21: if (b == 338) return 138; break;
    case 22: if (b == 338) return 13492; break;
    case 23: if (b == 338) return 9081; break;
    case 24: if (b == 338) return 127; break;
    case 25: if (b == 338) return 26017; break;
    case 26: if (block_in(41, b)) return 26005; break;
    }
    return NO_STATE;
}

MCCUDA_HD_FN int number_case(int id, FeatureRandom& r) {
    switch (id) {
    case 0: return r.between(4, 6);
    case 1: return r.between(3, 4);
    case 2: return r.between(1, 2);
    case 3: return r.between(2, 3);
    case 4: return r.between(2, 6);
    case 5: return r.between(2, 5);
    case 6: return r.between(3, 5);
    case 7: return r.between(6, 10);
    case 8: return r.between(1, 4);
    case 9: return r.between(2, 8);
    case 10: return r.between(2, 4);
    case 11: return r.between(3, 6);
    case 12: return r.between(4, 7);
    case 13: return r.between(4, 11);
    case 14: return ([&]() -> int { int w = r.next_int(12); return w < 5 ? 5 : w < 10 ? 6 : w < 11 ? 7 : 8; }());
    case 15: return r.between(5, 6);
    case 16: return r.between(0, 2);
    case 17: return r.between(5, 8);
    case 18: return r.between(5, 15);
    case 19: return ([&]() -> int { int w = r.next_int(6); return w < 5 ? r.between(0, 3) : r.between(1, 7); }());
    case 20: return r.between(23, 25);
    case 21: return ([&]() -> int { int w = r.next_int(15); return w < 2 ? r.between(0, 19) : w < 5 ? r.between(0, 2) : r.between(0, 6); }());
    case 22: return ([&]() -> int { int w = r.next_int(3); return w < 2 ? r.between(0, 4) : 0; }());
    case 23: return r.between(13, 17);
    case 24: return r.between(3, 7);
    case 25: return r.between(0, 4);
    case 26: return r.between(1, 6);
    case 27: return r.between(0, 1);
    case 28: return r.between(1, 3);
    case 29: return ([&]() -> int { int w = r.next_int(3); return w < 1 ? 1 : w < 2 ? 2 : 3; }());
    case 30: return r.between(-4, -3);
    case 31: return r.between(-4, -4);
    case 32: return r.between(-1, 0);
    case 33: return (2 + r.next_int(r.next_int(3) + 1));
    case 34: return (1 + r.next_int(r.next_int(3) + 1));
    case 35: return ([&]() -> int { int w = r.next_int(4); return w < 3 ? 0 : 1; }());
    case 36: return r.between(0, 9);
    case 37: return r.between(20, 23);
    case 38: return r.between(5, 10);
    case 39: return ([&]() -> int { int w = r.next_int(15); return w < 10 ? r.between(0, 7) : w < 12 ? r.between(1, 15) : 0; }());
    case 40: return r.between(17, 25);
    case 41: return ([&]() -> int { int w = r.next_int(15); return w < 10 ? r.between(1, 8) : w < 12 ? r.between(2, 17) : 1; }());
    }
    return 0;
}

MCCUDA_HD_FN bool test(int id, const FeatureLevel& l, Pos p) {
    switch (id) {
    case 0: return true;
    case 1: return !(block_in(0, l.block(p)));
    case 2: return !(block_in(1, l.block(p)));
    case 3: return (!(block_in(2, l.block(p))) && !l.outside(off(p, 0, -5, 0).y));
    case 4: return block_in(2, l.block(p));
    case 5: return l.is(p, IS_SOLID);
    case 6: return !(l.block(p) == 1249);
    case 7: return (l.is(p, IS_SOLID) && l.is(off(p, 0, 1, 0), IS_WATER));
    case 8: return block_in(7, l.block(p));
    case 9: return l.block(p) == 327;
    case 10: return block_in(8, l.block(p));
    case 11: return block_in(9, l.block(p));
    case 12: return block_in(12, l.block(p));
    case 13: return block_in(13, l.block(p));
    case 14: return block_in(14, l.block(p));
    case 15: return l.block(p) == 614;
    case 16: return block_in(16, l.block(p));
    case 17: return block_in(17, l.block(p));
    case 18: return (block_in(2, l.block(p)) || l.block(p) == 37);
    case 19: return block_in(27, l.block(p));
    case 20: return sturdy(l, p, 0);
    case 21: return ((block_in(2, l.block(p)) || block_in(29, l.block(p))) && block_in(30, l.block(off(p, 0, -1, 0))));
    case 22: return !(l.block(p) == 1140);
    case 23: return (l.block(p) == 37 && l.block(off(p, 0, 1, 0)) == 37);
    case 24: return l.block(p) == 341;
    case 25: return (block_in(2, l.block(p)) || (l.block(p) == 38 && (p.y >= (l.low + 0) && p.y <= (l.sea + 0))));
    case 26: return block_in(42, l.block(p));
    case 27: return !(block_in(2, l.block(p)));
    }
    return false;
}

MCCUDA_HD_FN int provider_0(const FeatureLevel& l, FeatureRandom& r, Pos p) { if (!((l.is(off(p, 0, 1, 0), IS_SOLID) || l.is(off(p, 0, 1, 0), IS_WATER)))) return maybe(9, l, r, p); return maybe(10, l, r, p); }
MCCUDA_HD_FN int provider_1(const FeatureLevel& l, FeatureRandom& r, Pos p) { if (l.block(off(p, 0, -1, 0)) == 0) return maybe(677, l, r, p); return maybe(121, l, r, p); }
MCCUDA_HD_FN int provider_2(const FeatureLevel& l, FeatureRandom& r, Pos p) { if (!(block_in(24, l.block(p)))) return maybe(10, l, r, p); return NO_STATE; }
MCCUDA_HD_FN int provider_3(const FeatureLevel& l, FeatureRandom& r, Pos p) { int w = r.next_int(3); if (w < 2) return 3829; return 3828; }
MCCUDA_HD_FN int provider_4(const FeatureLevel& l, FeatureRandom& r, Pos p) { int w = r.next_int(4); if (w < 3) return 2363; return 2364; }
MCCUDA_HD_FN int provider_5(const FeatureLevel& l, FeatureRandom& r, Pos p) { static constexpr uint16_t s[] = {35813, 35825, 35817, 35821, 35814, 35826, 35818, 35822, 35815, 35827, 35819, 35823}; return s[r.next_int(12)]; }
MCCUDA_HD_FN int provider_6(const FeatureLevel& l, FeatureRandom& r, Pos p) { static constexpr uint16_t s[] = {35813, 35825, 35817, 35821, 35814, 35826, 35818, 35822, 35815, 35827, 35819, 35823, 35816, 35828, 35820, 35824}; return s[r.next_int(16)]; }
MCCUDA_HD_FN int provider_7(const FeatureLevel& l, FeatureRandom& r, Pos p) { int w = r.next_int(3); if (w < 2) return 3816; return 3813; }
MCCUDA_HD_FN int provider_8(const FeatureLevel& l, FeatureRandom& r, Pos p) { int w = r.next_int(60); if (w < 25) return 37671; if (w < 50) return 2363; return 15596; }
MCCUDA_HD_FN int provider_9(const FeatureLevel& l, FeatureRandom& r, Pos p) { static constexpr uint16_t s[] = {3813, 3816, 3818, 3819, 3820, 3821, 3822, 3823, 3824, 3825, 3827}; return random_state(s, 11, noise_at(l.work->noises[1], p, 0.020833334f)); }
MCCUDA_HD_FN int provider_10(const FeatureLevel& l, FeatureRandom& r, Pos p) { static constexpr uint16_t s[] = {35797, 35809, 35801, 35805, 35798, 35810, 35802, 35806, 35799, 35811, 35803, 35807, 35800, 35812, 35804, 35808}; return s[r.next_int(16)]; }
MCCUDA_HD_FN int provider_11(const FeatureLevel& l, FeatureRandom& r, Pos p) { int w = r.next_int(5); if (w < 4) return 35776; return 35775; }
MCCUDA_HD_FN int provider_12(const FeatureLevel& l, FeatureRandom& r, Pos p) { int w = r.next_int(5); if (w < 4) return 35724; return 35723; }
MCCUDA_HD_FN int provider_13(const FeatureLevel& l, FeatureRandom& r, Pos p) { int s = maybe(-14, l, r, p); if (s != NO_STATE && state_has(s, P_AGE)) s = state_with(s, P_AGE, number(-1020, r)); return s; }
MCCUDA_HD_FN int provider_14(const FeatureLevel& l, FeatureRandom& r, Pos p) { static constexpr uint16_t s[] = {35885, 35881, 35873, 35877}; return s[r.next_int(4)]; }
MCCUDA_HD_FN int provider_15(const FeatureLevel& l, FeatureRandom& r, Pos p) { int w = r.next_int(96); if (w < 4) return 35779; if (w < 11) return 35778; if (w < 36) return 35780; if (w < 86) return 2363; return 15596; }
MCCUDA_HD_FN int provider_16(const FeatureLevel& l, FeatureRandom& r, Pos p) { int w = r.next_int(4); if (w < 3) return 630; return 658; }
MCCUDA_HD_FN int provider_17(const FeatureLevel& l, FeatureRandom& r, Pos p) { static constexpr uint16_t s[] = {15596, 3818, 3816, 3819, 3813, 3825, 3824, 2363}; int kinds = static_cast<int>(clamped_map(slow_noise_at(l.work->noises[2], p, 1.0f), -1.0, 1.0, 1, 4)); uint16_t some[4]; for (int i = 0; i < kinds; i++) some[i] = static_cast<uint16_t>(random_state(s, 8, slow_noise_at(l.work->noises[2], off(p, i * 54545, 0, i * 34234), 1.0f))); return random_state(some, kinds, noise_at(l.work->noises[3], p, 1.0f)); }
MCCUDA_HD_FN int provider_18(const FeatureLevel& l, FeatureRandom& r, Pos p) { if (block_in(31, l.block(p))) return maybe(13, l, r, p); return NO_STATE; }
MCCUDA_HD_FN int provider_19(const FeatureLevel& l, FeatureRandom& r, Pos p) { int s = maybe(47, l, r, p); if (s != NO_STATE && state_has(s, P_AGE)) s = state_with(s, P_AGE, number(-1025, r)); return s; }
MCCUDA_HD_FN int provider_20(const FeatureLevel& l, FeatureRandom& r, Pos p) { if (noise_at(l.work->noises[1], p, 0.005f) < -0.8f) { static constexpr uint16_t s[] = {3821, 3820, 3823, 3822}; return s[r.next_int(4)]; } if (r.next_float() < 0.33333334f) { static constexpr uint16_t s[] = {3816, 3819, 3824, 3825}; return s[r.next_int(4)]; } return 3813; }
MCCUDA_HD_FN int provider_21(const FeatureLevel& l, FeatureRandom& r, Pos p) { static constexpr uint16_t s[] = {35781, 35793, 35785, 35789, 35782, 35794, 35786, 35790, 35783, 35795, 35787, 35791, 35784, 35796, 35788, 35792}; return s[r.next_int(16)]; }
MCCUDA_HD_FN int provider_22(const FeatureLevel& l, FeatureRandom& r, Pos p) { int w = r.next_int(5); if (w < 1) return 2363; return 2364; }
MCCUDA_HD_FN int provider_23(const FeatureLevel& l, FeatureRandom& r, Pos p) { static constexpr uint16_t s[] = {2368, 2369}; return s[r.next_int(2)]; }
MCCUDA_HD_FN int provider_24(const FeatureLevel& l, FeatureRandom& r, Pos p) { static constexpr uint16_t b[] = {863, 864, 865, 866, 867, 873, 874, 875, 876, 877}; return block_state(b[r.next_int(10)]); }
MCCUDA_HD_FN int provider_25(const FeatureLevel& l, FeatureRandom& r, Pos p) { int s = maybe(19453, l, r, p); if (s != NO_STATE && state_has(s, P_PICKLES)) s = state_with(s, P_PICKLES, number(-1008, r)); return s; }
MCCUDA_HD_FN int provider_26(const FeatureLevel& l, FeatureRandom& r, Pos p) { static constexpr uint16_t b[] = {883, 884, 885, 886, 887}; return block_state(b[r.next_int(5)]); }
MCCUDA_HD_FN int provider_27(const FeatureLevel& l, FeatureRandom& r, Pos p) { int d = 2; return state_turned(provide(-28, l, r, p), d); }
MCCUDA_HD_FN int provider_28(const FeatureLevel& l, FeatureRandom& r, Pos p) { int d = 5; return state_turned(provide(-28, l, r, p), d); }
MCCUDA_HD_FN int provider_29(const FeatureLevel& l, FeatureRandom& r, Pos p) { int d = 3; return state_turned(provide(-28, l, r, p), d); }
MCCUDA_HD_FN int provider_30(const FeatureLevel& l, FeatureRandom& r, Pos p) { int d = 4; return state_turned(provide(-28, l, r, p), d); }
MCCUDA_HD_FN int provider_31(const FeatureLevel& l, FeatureRandom& r, Pos p) { int s = maybe(19248, l, r, p); if (s != NO_STATE && state_has(s, P_AGE)) s = state_with(s, P_AGE, number(-1037, r)); return s; }
MCCUDA_HD_FN int provider_32(const FeatureLevel& l, FeatureRandom& r, Pos p) { if (!(block_in(2, l.block(off(p, 0, -1, 0))))) return maybe(9084, l, r, p); return NO_STATE; }
MCCUDA_HD_FN int provider_33(const FeatureLevel& l, FeatureRandom& r, Pos p) { int w = r.next_int(100); if (w < 85) return 25146; if (w < 86) return 25217; if (w < 99) return 25144; return 25161; }
MCCUDA_HD_FN int provider_34(const FeatureLevel& l, FeatureRandom& r, Pos p) { int s = maybe(25190, l, r, p); if (s != NO_STATE && state_has(s, P_AGE)) s = state_with(s, P_AGE, number(-1040, r)); return s; }
MCCUDA_HD_FN int provider_35(const FeatureLevel& l, FeatureRandom& r, Pos p) { int s = maybe(25163, l, r, p); if (s != NO_STATE && state_has(s, P_AGE)) s = state_with(s, P_AGE, number(-1040, r)); return s; }
MCCUDA_HD_FN int provider_36(const FeatureLevel& l, FeatureRandom& r, Pos p) { int w = r.next_int(99); if (w < 87) return 25217; if (w < 98) return 25161; return 25144; }
MCCUDA_HD_FN int provide_case(int id, const FeatureLevel& l, FeatureRandom& r, Pos p) {
    switch (-2 - id) {
    case 0: return provider_0(l, r, p);
    case 1: return provider_1(l, r, p);
    case 2: return provider_2(l, r, p);
    case 3: return provider_3(l, r, p);
    case 4: return provider_4(l, r, p);
    case 5: return provider_5(l, r, p);
    case 6: return provider_6(l, r, p);
    case 7: return provider_7(l, r, p);
    case 8: return provider_8(l, r, p);
    case 9: return provider_9(l, r, p);
    case 10: return provider_10(l, r, p);
    case 11: return provider_11(l, r, p);
    case 12: return provider_12(l, r, p);
    case 13: return provider_13(l, r, p);
    case 14: return provider_14(l, r, p);
    case 15: return provider_15(l, r, p);
    case 16: return provider_16(l, r, p);
    case 17: return provider_17(l, r, p);
    case 18: return provider_18(l, r, p);
    case 19: return provider_19(l, r, p);
    case 20: return provider_20(l, r, p);
    case 21: return provider_21(l, r, p);
    case 22: return provider_22(l, r, p);
    case 23: return provider_23(l, r, p);
    case 24: return provider_24(l, r, p);
    case 25: return provider_25(l, r, p);
    case 26: return provider_26(l, r, p);
    case 27: return provider_27(l, r, p);
    case 28: return provider_28(l, r, p);
    case 29: return provider_29(l, r, p);
    case 30: return provider_30(l, r, p);
    case 31: return provider_31(l, r, p);
    case 32: return provider_32(l, r, p);
    case 33: return provider_33(l, r, p);
    case 34: return provider_34(l, r, p);
    case 35: return provider_35(l, r, p);
    case 36: return provider_36(l, r, p);
    }
    return NO_STATE;
}

MCCUDA_HD_FN void feature_noises(FeatureWork& w, uint64_t seed) {
    auto make = [&](int i, uint64_t s, int octave, double size) {
        LegacyRandomSource r = LegacyRandomSource::from_seed(static_cast<int64_t>(s));
        w.noises[i].init_generic<LegacyRandomSource, LegacyPositional>(r, octave, size, 1, nullptr, 0, 0);
    };
    make(0, seed, -4, 0.955388882960065);     // geodes
    make(1, 2345, 0, 0.955388882960065);
    make(2, 2345, -10, 0.955388882960065);
    make(3, 2345, -3, 0.955388882960065);
}

MCCUDA_HD_FN bool part_0(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_1(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_2(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_3(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_4(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_5(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_6(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_7(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_8(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_9(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_10(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_11(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_12(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_13(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_14(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_15(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_16(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_17(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_18(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_19(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_20(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_21(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_22(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_23(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_24(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_25(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_26(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_27(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_28(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_29(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_30(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_31(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_32(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_33(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_34(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_35(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_36(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_37(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_38(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_39(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_40(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_41(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_42(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_43(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_44(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_45(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_46(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_47(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_48(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_49(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_50(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_51(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_52(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_53(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_54(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_55(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_56(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_57(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_58(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_59(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_60(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_61(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_62(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_63(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_64(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_65(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_66(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_67(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_68(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_69(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_70(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_71(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_72(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_73(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_74(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_75(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_76(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_77(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_78(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_79(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_80(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_81(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_82(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_83(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_84(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_85(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_86(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_87(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_88(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_89(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_90(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_91(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_92(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_93(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_94(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_95(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_96(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_97(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_98(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_99(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_100(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_101(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_102(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_103(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_104(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_105(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_106(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_107(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_108(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_109(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_110(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_111(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_112(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_113(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_114(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_115(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_116(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_117(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_118(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_119(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_120(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_121(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_122(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_123(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_124(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_125(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_126(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_127(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_128(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_129(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_130(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_131(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_132(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_133(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_134(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_135(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_136(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_137(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_138(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_139(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_140(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_141(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_142(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_143(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_144(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_145(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_146(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_147(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_148(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_149(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_150(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_151(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_152(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_153(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_154(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_155(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_156(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_157(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_158(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_159(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_160(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_161(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_162(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_163(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_164(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_165(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_166(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_167(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_168(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_169(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_170(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_171(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_172(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_173(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_174(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_175(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_176(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_177(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_178(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_179(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_180(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_181(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_182(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_183(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_184(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_185(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_186(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_187(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_188(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_189(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_190(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_191(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_192(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_193(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_194(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_195(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_196(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_197(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_198(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_199(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_200(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_201(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_202(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_203(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_204(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_205(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_206(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_207(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_208(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_209(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_210(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_211(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_212(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_213(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_214(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_215(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_216(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_217(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_218(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_219(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_220(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_221(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_222(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_223(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_224(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_225(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_226(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_227(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_228(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_229(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_230(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_231(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_232(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_233(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_234(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_235(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_236(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_237(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_238(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_239(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_240(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_241(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_242(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_243(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_244(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_245(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_246(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_247(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_248(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_249(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_250(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_251(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_252(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_253(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_254(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_255(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_256(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_257(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_258(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_259(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_260(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_261(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_262(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_263(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_264(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_265(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_266(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_267(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_268(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_269(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_270(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_271(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_272(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_273(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_274(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_275(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_276(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_277(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_278(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_279(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_280(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_281(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_282(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_283(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_284(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_285(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_286(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_287(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_288(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_289(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_290(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_291(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_292(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_293(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_294(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_295(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_296(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_297(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_298(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_299(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_300(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_301(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_302(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_303(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_304(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_305(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_306(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_307(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_308(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_309(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_310(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_311(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_312(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_313(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_314(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_315(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_316(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_317(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_318(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_319(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_320(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_321(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_322(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_323(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_324(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_325(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_326(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_327(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_328(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_329(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_330(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_331(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_332(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_333(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_334(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_335(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_336(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_337(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_338(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_339(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_340(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_341(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_342(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_343(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_344(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_345(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_346(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_347(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_348(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_349(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_350(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_351(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_352(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_353(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_354(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_355(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_356(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_357(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_358(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_359(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_360(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_361(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_362(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_363(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_364(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_365(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_366(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_367(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_368(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_369(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_370(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_371(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_372(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_373(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_374(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_375(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_376(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_377(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_378(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_379(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_380(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_381(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_382(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_383(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_384(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_385(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_386(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_387(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_388(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_389(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_390(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_391(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_392(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_393(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_394(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_395(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_396(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_397(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_398(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_399(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_400(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_401(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_402(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_403(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_404(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_405(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_406(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_407(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_408(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_409(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_410(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_411(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_412(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_413(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_414(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_415(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_416(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_417(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_418(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_419(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_420(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_421(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_422(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_423(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_424(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_425(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_426(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_427(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_428(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_429(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_430(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_431(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_432(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_433(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_434(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_435(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_436(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_437(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_438(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_439(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_440(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_441(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_442(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_443(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_444(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_445(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_446(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_447(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_448(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_449(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_450(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_451(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_452(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_453(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_454(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_455(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_456(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_457(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_458(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_459(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_460(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_461(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_462(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_463(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_464(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_465(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_466(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_467(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_468(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_469(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_470(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_471(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_472(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_473(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_474(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_475(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_476(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_477(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_478(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_479(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_480(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_481(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_482(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_483(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_484(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_485(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_486(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_487(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_488(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_489(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_490(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_491(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_492(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_493(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_494(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_495(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_496(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_497(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_498(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_499(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_500(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_501(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_502(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_503(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_504(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_505(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_506(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_507(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_508(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_509(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_510(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_511(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_512(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_513(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_514(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_515(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_516(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_517(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_518(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_519(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_520(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_521(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_522(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_523(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_524(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_525(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_526(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_527(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_528(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_529(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_530(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_531(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_532(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_533(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_534(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_535(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_536(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_537(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_538(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_539(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_540(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_541(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_542(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_543(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_544(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_545(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_546(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_547(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_548(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_549(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_550(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_551(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_552(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_553(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_554(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_555(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_556(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_557(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_558(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_559(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_560(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_561(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_562(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_563(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_564(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_565(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_566(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_567(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_568(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_569(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_570(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_571(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_572(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_573(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_574(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_575(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_576(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_577(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_578(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_579(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_580(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_581(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_582(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_583(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_584(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_585(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_586(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_587(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_588(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_589(FeatureLevel& l, FeatureRandom& r, int f, Pos p);
MCCUDA_HD_FN bool part_590(FeatureLevel& l, FeatureRandom& r, int f, Pos p);

MCCUDA_HD_FN bool part_0(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // lake_lava
    return place_lake(l, r, p, 105, 1, 0, 1, 2);
}
MCCUDA_HD_FN bool part_1(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // lake_lava_underground
    bool any = false; if (!(r.next_float() < 1.0f / 9.0f)) return any; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, 0, (l.low + l.height - 1 - 0)); if (!scan_for(l, p, 0, 32, 3, -1)) return any; if (p.y > l.top(OCEAN_FLOOR_WG, p.x, p.z) + -5) return any; if (!has_feature(l.biome(p), f)) return any; any |= part_0(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_2(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // lake_lava_surface
    bool any = false; if (!(r.next_float() < 1.0f / 200.0f)) return any; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(WORLD_SURFACE_WG, p.x, p.z); if (p.y <= l.low) return any; if (!has_feature(l.biome(p), f)) return any; any |= part_0(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_3(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // simple_block
    return place_simple_block(l, r, p, 27650);
}
MCCUDA_HD_FN bool part_4(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {
    bool any = false; { Pos o = p; for (int n11 = 64; n11 > 0; n11--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 4); p.z += minus(r, 8); if (!scan_for(l, p, 0, 4, 5, -1)) continue; if (!(l.is(p, IS_SOLID))) continue; any |= part_3(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_5(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // lake
    return place_lake(l, r, p, 89, 28885, 6, 1, 2);
}
MCCUDA_HD_FN bool part_6(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // simple_block
    return place_simple_block(l, r, p, 28887);
}
MCCUDA_HD_FN bool part_7(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {
    bool any = false; if (!scan_for(l, p, 0, 4, 7, -1)) return any; any |= part_6(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_8(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // sulfur_pool
    if (!part_5(l, r, f, p)) return false; if (!part_7(l, r, f, p)) return false; return true;
}
MCCUDA_HD_FN bool part_9(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // sulfur_pool
    bool any = false; { Pos o = p; for (int n16 = 256; n16 > 0; n16--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 0), 256); if (!(l.is(p, IS_SOLID))) continue; if (!scan_for(l, p, 1, 32, 4, -1)) continue; p.y += -1; if (!(l.block(p) == 1099)) continue; if (!has_feature(l.biome(p), f)) continue; any |= part_8(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_10(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // iceberg_packed
    return place_iceberg(l, r, p, 15174);
}
MCCUDA_HD_FN bool part_11(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // iceberg_packed
    bool any = false; if (!(r.next_float() < 1.0f / 16.0f)) return any; p.x += r.next_int(16); p.z += r.next_int(16); if (!has_feature(l.biome(p), f)) return any; any |= part_10(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_12(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // iceberg_blue
    return place_iceberg(l, r, p, 19461);
}
MCCUDA_HD_FN bool part_13(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // iceberg_blue
    bool any = false; if (!(r.next_float() < 1.0f / 200.0f)) return any; p.x += r.next_int(16); p.z += r.next_int(16); if (!has_feature(l.biome(p), f)) return any; any |= part_12(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_14(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // amethyst_geode
    static constexpr uint16_t s[] = {27647, 27635, 27623, 27611}; return place_geode(l, r, p, Geode{0, 27588, 27601, 31358, 37543, 0, 4, 1.7, 2.2, 3.2, 4.2, 0.95, 2.0, 2, 0.35, 0.083, true, -1000, 6, -1001, -1002, -16, 16, 0.05, 1, s, 4});
}
MCCUDA_HD_FN bool part_15(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // amethyst_geode
    bool any = false; if (!(r.next_float() < 1.0f / 24.0f)) return any; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 6), 30); if (!has_feature(l.biome(p), f)) return any; any |= part_14(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_16(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // large_icicle
    return place_large_speleothem(l, r, p, LargeSpeleothem{614, 5, 30, 3, 16, 0.4f, 2.0f, 0.33f, 0.3f, 0.9f, 0.4f, 1.0f, 0.0f, 0.3f, 4, 0.6f});
}
MCCUDA_HD_FN bool part_17(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // large_icicle
    bool any = false; { Pos o = p; for (int n34 = r.between(48, 64); n34 > 0; n34--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 0), 256); if (!has_feature(l.biome(p), f)) continue; any |= part_16(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_18(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // large_dripstone
    return place_large_speleothem(l, r, p, LargeSpeleothem{1246, 6, 30, 3, 16, 0.4f, 2.0f, 0.33f, 0.3f, 0.9f, 0.4f, 1.0f, 0.0f, 0.3f, 4, 0.6f});
}
MCCUDA_HD_FN bool part_19(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // large_dripstone
    bool any = false; { Pos o = p; for (int n38 = r.between(10, 48); n38 > 0; n38--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 0), 256); if (!has_feature(l.biome(p), f)) continue; any |= part_18(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_20(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // forest_rock
    return place_block_blob(l, r, p, 4924, 8);
}
MCCUDA_HD_FN bool part_21(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // forest_rock
    bool any = false; { Pos o = p; for (int n42 = 2; n42 > 0; n42--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(MOTION_BLOCKING, p.x, p.z); if (p.y <= l.low) continue; if (!has_feature(l.biome(p), f)) continue; any |= part_20(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_22(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // monster_room
    return place_monster_room(l, r, p);
}
MCCUDA_HD_FN bool part_23(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // monster_room
    bool any = false; { Pos o = p; for (int n46 = 10; n46 > 0; n46--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, 0, (l.low + l.height - 1 - 0)); if (!has_feature(l.biome(p), f)) continue; any |= part_22(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_24(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // monster_room_deep
    bool any = false; { Pos o = p; for (int n50 = 4; n50 > 0; n50--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 6), -1); if (!has_feature(l.biome(p), f)) continue; any |= part_22(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_25(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_spike
    return place_spike(l, r, p, 15174, 9, 10);
}
MCCUDA_HD_FN bool part_26(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_spike
    bool any = false; { Pos o = p; for (int n54 = 3; n54 > 0; n54--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(MOTION_BLOCKING, p.x, p.z); if (p.y <= l.low) continue; if (!has_feature(l.biome(p), f)) continue; any |= part_25(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_27(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_patch
    int radius = number(-1003, r); return place_disk(l, r, p, 15174, 11, radius, 1);
}
MCCUDA_HD_FN bool part_28(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_patch
    bool any = false; { Pos o = p; for (int n58 = 2; n58 > 0; n58--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(MOTION_BLOCKING, p.x, p.z); if (p.y <= l.low) continue; p.y += -1; if (!(l.block(p) == 327)) continue; if (!has_feature(l.biome(p), f)) continue; any |= part_27(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_29(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // blue_ice
    return place_blue_ice(l, r, p);
}
MCCUDA_HD_FN bool part_30(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // blue_ice
    bool any = false; { Pos o = p; for (int n64 = r.between(0, 19); n64 > 0; n64--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, 30, 61); if (!has_feature(l.biome(p), f)) continue; any |= part_29(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_31(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_dirt
    return place_ore(l, r, p, 0, 33, 0.0f);
}
MCCUDA_HD_FN bool part_32(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_dirt
    bool any = false; { Pos o = p; for (int n68 = 7; n68 > 0; n68--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, 0, 160); if (!has_feature(l.biome(p), f)) continue; any |= part_31(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_33(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_gravel
    return place_ore(l, r, p, 1, 33, 0.0f);
}
MCCUDA_HD_FN bool part_34(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_gravel
    bool any = false; { Pos o = p; for (int n72 = 14; n72 > 0; n72--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 0), (l.low + l.height - 1 - 0)); if (!has_feature(l.biome(p), f)) continue; any |= part_33(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_35(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_granite
    return place_ore(l, r, p, 2, 64, 0.0f);
}
MCCUDA_HD_FN bool part_36(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_granite_upper
    bool any = false; if (!(r.next_float() < 1.0f / 6.0f)) return any; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, 64, 128); if (!has_feature(l.biome(p), f)) return any; any |= part_35(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_37(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_granite_lower
    bool any = false; { Pos o = p; for (int n80 = 2; n80 > 0; n80--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, 0, 60); if (!has_feature(l.biome(p), f)) continue; any |= part_35(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_38(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_diorite
    return place_ore(l, r, p, 3, 64, 0.0f);
}
MCCUDA_HD_FN bool part_39(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_diorite_upper
    bool any = false; if (!(r.next_float() < 1.0f / 6.0f)) return any; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, 64, 128); if (!has_feature(l.biome(p), f)) return any; any |= part_38(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_40(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_diorite_lower
    bool any = false; { Pos o = p; for (int n88 = 2; n88 > 0; n88--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, 0, 60); if (!has_feature(l.biome(p), f)) continue; any |= part_38(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_41(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_andesite
    return place_ore(l, r, p, 4, 64, 0.0f);
}
MCCUDA_HD_FN bool part_42(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_andesite_upper
    bool any = false; if (!(r.next_float() < 1.0f / 6.0f)) return any; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, 64, 128); if (!has_feature(l.biome(p), f)) return any; any |= part_41(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_43(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_andesite_lower
    bool any = false; { Pos o = p; for (int n96 = 2; n96 > 0; n96--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, 0, 60); if (!has_feature(l.biome(p), f)) continue; any |= part_41(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_44(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_tuff
    return place_ore(l, r, p, 5, 64, 0.0f);
}
MCCUDA_HD_FN bool part_45(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_tuff
    bool any = false; { Pos o = p; for (int n100 = 2; n100 > 0; n100--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 0), 0); if (!has_feature(l.biome(p), f)) continue; any |= part_44(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_46(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore
    return place_ore(l, r, p, 6, 20, 0.0f);
}
MCCUDA_HD_FN bool part_47(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore
    return place_ore(l, r, p, 7, 17, 0.0f);
}
MCCUDA_HD_FN bool part_48(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_coal
    if (!part_46(l, r, f, p)) return false; if (!part_47(l, r, f, p)) return false; return true;
}
MCCUDA_HD_FN bool part_49(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_coal_upper
    bool any = false; { Pos o = p; for (int n104 = 30; n104 > 0; n104--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, 136, (l.low + l.height - 1 - 0)); if (!has_feature(l.biome(p), f)) continue; any |= part_48(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_50(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore
    return place_ore(l, r, p, 7, 17, 0.5f);
}
MCCUDA_HD_FN bool part_51(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_coal_buried
    if (!part_46(l, r, f, p)) return false; if (!part_50(l, r, f, p)) return false; return true;
}
MCCUDA_HD_FN bool part_52(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_coal_lower
    bool any = false; { Pos o = p; for (int n108 = 20; n108 > 0; n108--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_trapezoid(r, 0, 192, 0); if (!has_feature(l.biome(p), f)) continue; any |= part_51(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_53(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore
    return place_ore(l, r, p, 8, 9, 0.0f);
}
MCCUDA_HD_FN bool part_54(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_iron
    if (!part_46(l, r, f, p)) return false; if (!part_53(l, r, f, p)) return false; return true;
}
MCCUDA_HD_FN bool part_55(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_iron_upper
    bool any = false; { Pos o = p; for (int n112 = 90; n112 > 0; n112--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_trapezoid(r, 80, 384, 0); if (!has_feature(l.biome(p), f)) continue; any |= part_54(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_56(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_iron_middle
    bool any = false; { Pos o = p; for (int n116 = 10; n116 > 0; n116--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_trapezoid(r, -24, 56, 0); if (!has_feature(l.biome(p), f)) continue; any |= part_54(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_57(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore
    return place_ore(l, r, p, 8, 4, 0.0f);
}
MCCUDA_HD_FN bool part_58(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_iron_small
    if (!part_46(l, r, f, p)) return false; if (!part_57(l, r, f, p)) return false; return true;
}
MCCUDA_HD_FN bool part_59(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_iron_small
    bool any = false; { Pos o = p; for (int n120 = 10; n120 > 0; n120--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 0), 72); if (!has_feature(l.biome(p), f)) continue; any |= part_58(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_60(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore
    return place_ore(l, r, p, 9, 9, 0.5f);
}
MCCUDA_HD_FN bool part_61(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_gold_buried
    if (!part_46(l, r, f, p)) return false; if (!part_60(l, r, f, p)) return false; return true;
}
MCCUDA_HD_FN bool part_62(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_gold
    bool any = false; { Pos o = p; for (int n124 = 4; n124 > 0; n124--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_trapezoid(r, -64, 32, 0); if (!has_feature(l.biome(p), f)) continue; any |= part_61(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_63(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_gold_lower
    bool any = false; { Pos o = p; for (int n128 = r.between(0, 1); n128 > 0; n128--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, -64, -48); if (!has_feature(l.biome(p), f)) continue; any |= part_61(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_64(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore
    return place_ore(l, r, p, 10, 8, 0.0f);
}
MCCUDA_HD_FN bool part_65(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_redstone
    if (!part_46(l, r, f, p)) return false; if (!part_64(l, r, f, p)) return false; return true;
}
MCCUDA_HD_FN bool part_66(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_redstone
    bool any = false; { Pos o = p; for (int n132 = 4; n132 > 0; n132--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 0), 15); if (!has_feature(l.biome(p), f)) continue; any |= part_65(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_67(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_redstone_lower
    bool any = false; { Pos o = p; for (int n136 = 8; n136 > 0; n136--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_trapezoid(r, (l.low + -32), (l.low + 32), 0); if (!has_feature(l.biome(p), f)) continue; any |= part_65(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_68(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore
    return place_ore(l, r, p, 11, 4, 0.5f);
}
MCCUDA_HD_FN bool part_69(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_diamond_small
    if (!part_46(l, r, f, p)) return false; if (!part_68(l, r, f, p)) return false; return true;
}
MCCUDA_HD_FN bool part_70(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_diamond
    bool any = false; { Pos o = p; for (int n140 = 7; n140 > 0; n140--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_trapezoid(r, (l.low + -80), (l.low + 80), 0); if (!has_feature(l.biome(p), f)) continue; any |= part_69(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_71(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore
    return place_ore(l, r, p, 11, 8, 0.5f);
}
MCCUDA_HD_FN bool part_72(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_diamond_medium
    if (!part_46(l, r, f, p)) return false; if (!part_71(l, r, f, p)) return false; return true;
}
MCCUDA_HD_FN bool part_73(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_diamond_medium
    bool any = false; { Pos o = p; for (int n144 = 2; n144 > 0; n144--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, -64, -4); if (!has_feature(l.biome(p), f)) continue; any |= part_72(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_74(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore
    return place_ore(l, r, p, 11, 12, 0.7f);
}
MCCUDA_HD_FN bool part_75(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_diamond_large
    if (!part_46(l, r, f, p)) return false; if (!part_74(l, r, f, p)) return false; return true;
}
MCCUDA_HD_FN bool part_76(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_diamond_large
    bool any = false; if (!(r.next_float() < 1.0f / 9.0f)) return any; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_trapezoid(r, (l.low + -80), (l.low + 80), 0); if (!has_feature(l.biome(p), f)) return any; any |= part_75(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_77(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore
    return place_ore(l, r, p, 11, 8, 1.0f);
}
MCCUDA_HD_FN bool part_78(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_diamond_buried
    if (!part_46(l, r, f, p)) return false; if (!part_77(l, r, f, p)) return false; return true;
}
MCCUDA_HD_FN bool part_79(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_diamond_buried
    bool any = false; { Pos o = p; for (int n152 = 4; n152 > 0; n152--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_trapezoid(r, (l.low + -80), (l.low + 80), 0); if (!has_feature(l.biome(p), f)) continue; any |= part_78(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_80(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore
    return place_ore(l, r, p, 12, 7, 0.0f);
}
MCCUDA_HD_FN bool part_81(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_lapis
    if (!part_46(l, r, f, p)) return false; if (!part_80(l, r, f, p)) return false; return true;
}
MCCUDA_HD_FN bool part_82(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_lapis
    bool any = false; { Pos o = p; for (int n156 = 2; n156 > 0; n156--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_trapezoid(r, -32, 32, 0); if (!has_feature(l.biome(p), f)) continue; any |= part_81(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_83(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore
    return place_ore(l, r, p, 12, 7, 1.0f);
}
MCCUDA_HD_FN bool part_84(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_lapis_buried
    if (!part_46(l, r, f, p)) return false; if (!part_83(l, r, f, p)) return false; return true;
}
MCCUDA_HD_FN bool part_85(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_lapis_buried
    bool any = false; { Pos o = p; for (int n160 = 4; n160 > 0; n160--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 0), 64); if (!has_feature(l.biome(p), f)) continue; any |= part_84(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_86(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore
    return place_ore(l, r, p, 13, 10, 0.0f);
}
MCCUDA_HD_FN bool part_87(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_copper_small
    if (!part_46(l, r, f, p)) return false; if (!part_86(l, r, f, p)) return false; return true;
}
MCCUDA_HD_FN bool part_88(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_copper
    bool any = false; { Pos o = p; for (int n164 = 16; n164 > 0; n164--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_trapezoid(r, -16, 112, 0); if (!has_feature(l.biome(p), f)) continue; any |= part_87(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_89(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_gravel
    return place_ore(l, r, p, 14, 33, 0.0f);
}
MCCUDA_HD_FN bool part_90(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_gravel
    bool any = false; { Pos o = p; for (int n168 = 14; n168 > 0; n168--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 0), (l.low + l.height - 1 - 0)); if (!has_feature(l.biome(p), f)) continue; any |= part_89(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_91(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_diorite
    return place_ore(l, r, p, 15, 64, 0.0f);
}
MCCUDA_HD_FN bool part_92(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_diorite_upper
    bool any = false; if (!(r.next_float() < 1.0f / 6.0f)) return any; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, 64, 128); if (!has_feature(l.biome(p), f)) return any; any |= part_91(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_93(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_diorite_lower
    bool any = false; { Pos o = p; for (int n176 = 2; n176 > 0; n176--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, 0, 60); if (!has_feature(l.biome(p), f)) continue; any |= part_91(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_94(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_andesite
    return place_ore(l, r, p, 16, 64, 0.0f);
}
MCCUDA_HD_FN bool part_95(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_andesite_upper
    bool any = false; if (!(r.next_float() < 1.0f / 6.0f)) return any; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, 64, 128); if (!has_feature(l.biome(p), f)) return any; any |= part_94(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_96(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_andesite_lower
    bool any = false; { Pos o = p; for (int n184 = 2; n184 > 0; n184--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, 0, 60); if (!has_feature(l.biome(p), f)) continue; any |= part_94(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_97(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_coal_upper
    bool any = false; { Pos o = p; for (int n188 = 30; n188 > 0; n188--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, 136, (l.low + l.height - 1 - 0)); if (!has_feature(l.biome(p), f)) continue; any |= part_47(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_98(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_coal_lower
    bool any = false; { Pos o = p; for (int n192 = 20; n192 > 0; n192--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_trapezoid(r, 0, 192, 0); if (!has_feature(l.biome(p), f)) continue; any |= part_50(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_99(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_iron_upper
    bool any = false; { Pos o = p; for (int n196 = 90; n196 > 0; n196--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_trapezoid(r, 80, 384, 0); if (!has_feature(l.biome(p), f)) continue; any |= part_53(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_100(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_iron_middle
    bool any = false; { Pos o = p; for (int n200 = 10; n200 > 0; n200--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_trapezoid(r, -24, 56, 0); if (!has_feature(l.biome(p), f)) continue; any |= part_53(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_101(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_iron_small
    bool any = false; { Pos o = p; for (int n204 = 10; n204 > 0; n204--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 0), 72); if (!has_feature(l.biome(p), f)) continue; any |= part_57(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_102(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_gold
    bool any = false; { Pos o = p; for (int n208 = 4; n208 > 0; n208--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_trapezoid(r, -64, 32, 0); if (!has_feature(l.biome(p), f)) continue; any |= part_60(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_103(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_gold_lower
    bool any = false; { Pos o = p; for (int n212 = r.between(0, 1); n212 > 0; n212--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, -64, -48); if (!has_feature(l.biome(p), f)) continue; any |= part_60(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_104(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_redstone
    bool any = false; { Pos o = p; for (int n216 = 4; n216 > 0; n216--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 0), 15); if (!has_feature(l.biome(p), f)) continue; any |= part_64(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_105(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_redstone_lower
    bool any = false; { Pos o = p; for (int n220 = 8; n220 > 0; n220--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_trapezoid(r, (l.low + -32), (l.low + 32), 0); if (!has_feature(l.biome(p), f)) continue; any |= part_64(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_106(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_diamond
    bool any = false; { Pos o = p; for (int n224 = 7; n224 > 0; n224--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_trapezoid(r, (l.low + -80), (l.low + 80), 0); if (!has_feature(l.biome(p), f)) continue; any |= part_68(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_107(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_diamond_medium
    bool any = false; { Pos o = p; for (int n228 = 2; n228 > 0; n228--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, -64, -4); if (!has_feature(l.biome(p), f)) continue; any |= part_71(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_108(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_diamond_large
    bool any = false; if (!(r.next_float() < 1.0f / 9.0f)) return any; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_trapezoid(r, (l.low + -80), (l.low + 80), 0); if (!has_feature(l.biome(p), f)) return any; any |= part_74(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_109(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_diamond_buried
    bool any = false; { Pos o = p; for (int n236 = 4; n236 > 0; n236--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_trapezoid(r, (l.low + -80), (l.low + 80), 0); if (!has_feature(l.biome(p), f)) continue; any |= part_77(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_110(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_lapis
    bool any = false; { Pos o = p; for (int n240 = 2; n240 > 0; n240--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_trapezoid(r, -32, 32, 0); if (!has_feature(l.biome(p), f)) continue; any |= part_80(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_111(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_lapis_buried
    bool any = false; { Pos o = p; for (int n244 = 4; n244 > 0; n244--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 0), 64); if (!has_feature(l.biome(p), f)) continue; any |= part_83(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_112(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_copper_large
    return place_ore(l, r, p, 13, 20, 0.0f);
}
MCCUDA_HD_FN bool part_113(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_copper_large
    bool any = false; { Pos o = p; for (int n248 = 16; n248 > 0; n248--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_trapezoid(r, -16, 112, 0); if (!has_feature(l.biome(p), f)) continue; any |= part_112(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_114(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_copper
    bool any = false; { Pos o = p; for (int n252 = 16; n252 > 0; n252--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_trapezoid(r, -16, 112, 0); if (!has_feature(l.biome(p), f)) continue; any |= part_86(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_115(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // underwater_magma
    return place_underwater_magma(l, r, p, 5, 1, 0.5f);
}
MCCUDA_HD_FN bool part_116(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // underwater_magma
    bool any = false; { Pos o = p; for (int n256 = r.between(44, 52); n256 > 0; n256--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 0), 256); if (p.y > l.top(OCEAN_FLOOR_WG, p.x, p.z) + -2) continue; if (!has_feature(l.biome(p), f)) continue; any |= part_115(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_117(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_clay
    return place_ore(l, r, p, 17, 33, 0.0f);
}
MCCUDA_HD_FN bool part_118(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_clay
    bool any = false; { Pos o = p; for (int n261 = 46; n261 > 0; n261--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 0), 256); if (!has_feature(l.biome(p), f)) continue; any |= part_117(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_119(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_gold
    return place_ore(l, r, p, 9, 9, 0.0f);
}
MCCUDA_HD_FN bool part_120(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_gold_extra
    bool any = false; { Pos o = p; for (int n265 = 50; n265 > 0; n265--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, 32, 256); if (!has_feature(l.biome(p), f)) continue; any |= part_119(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_121(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // disk_grass
    int radius = number(-1004, r); return place_disk(l, r, p, -2, 12, radius, 2);
}
MCCUDA_HD_FN bool part_122(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // disk_grass
    bool any = false; { Pos o = p; for (int n269 = 1; n269 > 0; n269--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(OCEAN_FLOOR_WG, p.x, p.z); if (p.y <= l.low) continue; p.y += -1; if (!(l.block(p) == 1265)) continue; if (!has_feature(l.biome(p), f)) continue; any |= part_121(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_123(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // disk_sand
    int radius = number(-1004, r); return place_disk(l, r, p, -3, 13, radius, 2);
}
MCCUDA_HD_FN bool part_124(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // disk_sand
    bool any = false; { Pos o = p; for (int n275 = 3; n275 > 0; n275--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(OCEAN_FLOOR_WG, p.x, p.z); if (p.y <= l.low) continue; if (!(l.is(p, IS_WATER))) continue; if (!has_feature(l.biome(p), f)) continue; any |= part_123(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_125(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // disk_clay
    int radius = number(-1003, r); return place_disk(l, r, p, 9027, 14, radius, 1);
}
MCCUDA_HD_FN bool part_126(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // disk_clay
    bool any = false; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(OCEAN_FLOOR_WG, p.x, p.z); if (p.y <= l.low) return any; if (!(l.is(p, IS_WATER))) return any; if (!has_feature(l.biome(p), f)) return any; any |= part_125(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_127(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // disk_gravel
    int radius = number(-1005, r); return place_disk(l, r, p, 127, 13, radius, 2);
}
MCCUDA_HD_FN bool part_128(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // disk_gravel
    bool any = false; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(OCEAN_FLOOR_WG, p.x, p.z); if (p.y <= l.low) return any; if (!(l.is(p, IS_WATER))) return any; if (!has_feature(l.biome(p), f)) return any; any |= part_127(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_129(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_emerald
    return place_ore(l, r, p, 18, 3, 0.0f);
}
MCCUDA_HD_FN bool part_130(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_emerald
    bool any = false; { Pos o = p; for (int n288 = 100; n288 > 0; n288--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_trapezoid(r, -16, 480, 0); if (!has_feature(l.biome(p), f)) continue; any |= part_129(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_131(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // snow_layer
    return place_simple_block(l, r, p, 8589);
}
MCCUDA_HD_FN bool part_132(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // snow_layers
    bool any = false; { Pos o = p; for (int n292 = r.between(16, 24); n292 > 0; n292--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 0), 256); { Pos o = p; for (int n295 = 32; n295 > 0; n295--) { Pos p = o; p.x += minus(r, 5); p.y += minus(r, 1); p.z += minus(r, 5); if (!scan_for(l, p, 0, 32, 5, 4)) continue; p.y += 1; if (!has_feature(l.biome(p), f)) continue; any |= part_131(l, r, f, p); } }} }return any;
}
MCCUDA_HD_FN bool part_133(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_crystal
    return place_simple_block(l, r, p, 27598);
}
MCCUDA_HD_FN bool part_134(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_crystals
    bool any = false; { Pos o = p; for (int n300 = r.between(48, 64); n300 > 0; n300--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 0), 256); { Pos o = p; for (int n303 = 2; n303 > 0; n303--) { Pos p = o; p.x += minus(r, 3); p.y += minus(r, 1); p.z += minus(r, 3); if (!scan_for(l, p, 0, 32, 15, 4)) continue; p.y += 1; if (!has_feature(l.biome(p), f)) continue; any |= part_133(l, r, f, p); } }} }return any;
}
MCCUDA_HD_FN bool part_135(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // icicle_cluster
    return place_speleothem_cluster(l, r, p, SpeleothemCluster{614, 1247, 15, 32, -1006, 6, 1, 3, -1003, 0.3f, 0.7f, 0.0f, 0.0f, 0.0f, 0.0f, 0.1f, 3, 8, 2, true, false});
}
MCCUDA_HD_FN bool part_136(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // icicle_cluster
    bool any = false; { Pos o = p; for (int n308 = r.between(24, 64); n308 > 0; n308--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 0), 256); if (!has_feature(l.biome(p), f)) continue; any |= part_135(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_137(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_crevasse
    return place_crevasse(l, r, p, Crevasse{4, 16, 10, 8, 8, 4.0f, 0.6f, 0.05f, -1007, -1000, 17651, 89, 16, 17});
}
MCCUDA_HD_FN bool part_138(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_crevasse
    bool any = false; { Pos o = p; for (int n312 = 16; n312 > 0; n312--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 24), (l.low + l.height - 1 - 64)); if (!scan_for(l, p, 0, 8, 16, 4)) continue; if (!has_feature(l.biome(p), f)) continue; any |= part_137(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_139(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // sculk_vein
    return place_multiface_growth(l, r, p, 1144, 20, true, true, true, 1.0f, 18);
}
MCCUDA_HD_FN bool part_140(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // sculk_vein
    bool any = false; { Pos o = p; for (int n317 = r.between(204, 250); n317 > 0; n317--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 0), 256); if (!has_feature(l.biome(p), f)) continue; any |= part_139(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_141(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // sculk_patch
    return place_sculk_patch(l, r, p, 10, 32, 64, 0, 1);
}
MCCUDA_HD_FN bool part_142(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // simple_block
    return place_simple_block(l, r, p, 33206);
}
MCCUDA_HD_FN bool part_143(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {
    bool any = false; if (!(r.next_float() < 0.5f)) return any; if (!(sturdy(l, off(p, 0, -1, 0), 1))) return any; any |= part_142(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_144(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // sculk_patch_deep_dark
    if (!part_141(l, r, f, p)) return false; if (!part_143(l, r, f, p)) return false; return true;
}
MCCUDA_HD_FN bool part_145(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // sculk_patch_deep_dark
    bool any = false; { Pos o = p; for (int n323 = 256; n323 > 0; n323--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 0), 256); if (!has_feature(l.biome(p), f)) continue; any |= part_144(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_146(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // sulfur_spike_cluster
    return place_speleothem_cluster(l, r, p, SpeleothemCluster{1099, 1249, 19, 12, -1008, -1009, 1, 3, -1010, 0.3f, 0.7f, 0.0f, 0.0f, 0.0f, 0.0f, 0.1f, 3, 8, 0, false, true});
}
MCCUDA_HD_FN bool part_147(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // sulfur_spike_cluster
    bool any = false; { Pos o = p; for (int n327 = r.between(48, 96); n327 > 0; n327--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 0), 256); if (!has_feature(l.biome(p), f)) continue; any |= part_146(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_148(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // speleothem
    return place_speleothem(l, r, p, 1099, 1249, 19, 0.2f, 0.7f, 0.5f, 0.5f);
}
MCCUDA_HD_FN bool part_149(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {
    bool any = false; if (!scan_for(l, p, 0, 12, 5, 18)) return any; p.y += 1; any |= part_148(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_150(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {
    bool any = false; if (!scan_for(l, p, 1, 12, 5, 18)) return any; p.y += -1; any |= part_148(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_151(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // sulfur_spike
    switch (r.next_int(2)) { case 0: return part_149(l, r, f, p); case 1: return part_150(l, r, f, p); } return false;
}
MCCUDA_HD_FN bool part_152(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // sulfur_spike
    bool any = false; { Pos o = p; for (int n335 = r.between(192, 256); n335 > 0; n335--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 0), 256); { Pos o = p; for (int n338 = r.between(1, 5); n338 > 0; n338--) { Pos p = o; p.x += static_cast<int>(clamped_normal(r, 0.0f, 3.0f, -10.0f, 10.0f)); p.y += static_cast<int>(clamped_normal(r, 0.0f, 0.6f, -2.0f, 2.0f)); p.z += static_cast<int>(clamped_normal(r, 0.0f, 3.0f, -10.0f, 10.0f)); if (!has_feature(l.biome(p), f)) continue; any |= part_151(l, r, f, p); } }} }return any;
}
MCCUDA_HD_FN bool part_153(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // dripstone_cluster
    return place_speleothem_cluster(l, r, p, SpeleothemCluster{1246, 1248, 6, 12, -1011, -1009, 1, 3, -1010, 0.3f, 0.7f, 0.1f, 0.3f, 0.1f, 0.9f, 0.1f, 3, 8, 0, false, true});
}
MCCUDA_HD_FN bool part_154(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // dripstone_cluster
    bool any = false; { Pos o = p; for (int n341 = r.between(48, 96); n341 > 0; n341--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 0), 256); if (!has_feature(l.biome(p), f)) continue; any |= part_153(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_155(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // speleothem
    return place_speleothem(l, r, p, 1246, 1248, 6, 0.2f, 0.7f, 0.5f, 0.5f);
}
MCCUDA_HD_FN bool part_156(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {
    bool any = false; if (!scan_for(l, p, 0, 12, 5, 18)) return any; p.y += 1; any |= part_155(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_157(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {
    bool any = false; if (!scan_for(l, p, 1, 12, 5, 18)) return any; p.y += -1; any |= part_155(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_158(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // pointed_dripstone
    switch (r.next_int(2)) { case 0: return part_156(l, r, f, p); case 1: return part_157(l, r, f, p); } return false;
}
MCCUDA_HD_FN bool part_159(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // pointed_dripstone
    bool any = false; { Pos o = p; for (int n349 = r.between(192, 256); n349 > 0; n349--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 0), 256); { Pos o = p; for (int n352 = r.between(1, 5); n352 > 0; n352--) { Pos p = o; p.x += static_cast<int>(clamped_normal(r, 0.0f, 3.0f, -10.0f, 10.0f)); p.y += static_cast<int>(clamped_normal(r, 0.0f, 0.6f, -2.0f, 2.0f)); p.z += static_cast<int>(clamped_normal(r, 0.0f, 3.0f, -10.0f, 10.0f)); if (!has_feature(l.biome(p), f)) continue; any |= part_158(l, r, f, p); } }} }return any;
}
MCCUDA_HD_FN bool part_160(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_infested
    return place_ore(l, r, p, 19, 9, 0.0f);
}
MCCUDA_HD_FN bool part_161(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_infested
    bool any = false; { Pos o = p; for (int n355 = 14; n355 > 0; n355--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 0), 63); if (!has_feature(l.biome(p), f)) continue; any |= part_160(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_162(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // spring_water
    return place_spring_feature(l, p, 89, true, 4, 1, 20);
}
MCCUDA_HD_FN bool part_163(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // spring_water
    bool any = false; { Pos o = p; for (int n359 = 25; n359 > 0; n359--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 0), 192); if (!has_feature(l.biome(p), f)) continue; any |= part_162(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_164(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // spring_lava_overworld
    return place_spring_feature(l, p, 105, true, 4, 1, 21);
}
MCCUDA_HD_FN bool part_165(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // spring_lava
    bool any = false; { Pos o = p; for (int n363 = 20; n363 > 0; n363--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_very_low(r, (l.low + 0), (l.low + l.height - 1 - 8), 8); if (!has_feature(l.biome(p), f)) continue; any |= part_164(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_166(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // spring_lava_frozen
    return place_spring_feature(l, p, 105, true, 4, 1, 22);
}
MCCUDA_HD_FN bool part_167(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // spring_lava_frozen
    bool any = false; { Pos o = p; for (int n367 = 20; n367 > 0; n367--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_very_low(r, (l.low + 0), (l.low + l.height - 1 - 8), 8); if (!has_feature(l.biome(p), f)) continue; any |= part_166(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_168(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // glow_lichen
    return place_multiface_growth(l, r, p, 421, 20, false, true, true, 0.5f, 23);
}
MCCUDA_HD_FN bool part_169(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // glow_lichen
    bool any = false; { Pos o = p; for (int n371 = r.between(104, 157); n371 > 0; n371--) { Pos p = o; p.y = height_uniform(r, (l.low + 0), 256); p.x += r.next_int(16); p.z += r.next_int(16); if (p.y > l.top(OCEAN_FLOOR_WG, p.x, p.z) + -13) continue; if (!has_feature(l.biome(p), f)) continue; any |= part_168(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_170(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // acacia
    static constexpr TreeShape c{152, 406, -4, {TRUNK_FORKING, 5, 2, 2, {0}, 0.0f, -1}, {FOLIAGE_ACACIA, 2, 0, 0, 0, {0.0f}}, {1, 0, 0, 2, 2, -1}, true, false, {}}; return place_tree(l, r, p, c, [&](TreeDecorator& t) { });
}
MCCUDA_HD_FN bool part_171(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // acacia_checked
    bool any = false; if (!(can_survive(l, 38, p))) return any; any |= part_170(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_172(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // fallen_oak_tree
    return place_fallen_tree(l, r, p, 140, -1012, [&](TreeDecorator& t) { t.trunk_vine(); }, [&](TreeDecorator& t) { { static constexpr int d[] = {1}; t.attached_to_logs(0.1f, -5, d, 1); } });
}
MCCUDA_HD_FN bool part_173(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // fallen_oak_tree
    bool any = false; if (!(can_survive(l, 30, p))) return any; any |= part_172(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_174(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // oak
    static constexpr TreeShape c{140, 294, -4, {TRUNK_STRAIGHT, 4, 2, 0, {1}, 0.0f, -1}, {FOLIAGE_BLOB, 2, 0, 3, 0, {0.0f}}, {1, 0, 0, 1, 1, -1}, true, false, {}}; return place_tree(l, r, p, c, [&](TreeDecorator& t) { });
}
MCCUDA_HD_FN bool part_175(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // oak_checked
    bool any = false; if (!(can_survive(l, 30, p))) return any; any |= part_174(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_176(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // trees_savanna
    if (r.next_float() < 0.8f) return part_171(l, r, f, p); if (r.next_float() < 0.0125f) return part_173(l, r, f, p); return part_175(l, r, f, p);
}
MCCUDA_HD_FN bool part_177(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // trees_windswept_savanna
    bool any = false; { Pos o = p; for (int n379 = ([&]() -> int { int w = r.next_int(10); return w < 9 ? 2 : 3; }()); n379 > 0; n379--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); if (l.top(WORLD_SURFACE, p.x, p.z) - l.top(OCEAN_FLOOR, p.x, p.z) > 0) continue; p.y = l.top(OCEAN_FLOOR, p.x, p.z); if (p.y <= l.low) continue; if (!has_feature(l.biome(p), f)) continue; any |= part_176(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_178(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // bamboo_some_podzol
    return place_bamboo(l, r, p, 0.2f);
}
MCCUDA_HD_FN bool part_179(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // bamboo
    bool any = false; { Pos o = p; for (int n384 = ceil_i((l.t->patches.simplex2d(o.x / 80.0, o.z / 80.0) + 0.3) * 160); n384 > 0; n384--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(WORLD_SURFACE_WG, p.x, p.z); if (p.y <= l.low) continue; if (!has_feature(l.biome(p), f)) continue; any |= part_178(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_180(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // fancy_oak
    static constexpr TreeShape c{140, 294, -4, {TRUNK_FANCY, 3, 11, 0, {0}, 0.0f, -1}, {FOLIAGE_FANCY, 2, 4, 4, 0, {0.0f}}, {0, 0, 0, 0, 0, 4}, true, false, {}}; return place_tree(l, r, p, c, [&](TreeDecorator& t) { });
}
MCCUDA_HD_FN bool part_181(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // fancy_oak_checked
    bool any = false; if (!(can_survive(l, 30, p))) return any; any |= part_180(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_182(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // jungle_bush
    static constexpr TreeShape c{149, 294, -4, {TRUNK_STRAIGHT, 1, 0, 0, {1}, 0.0f, -1}, {FOLIAGE_BUSH, 2, 1, 2, 0, {0.0f}}, {0, 0, 0, 0, 0, -1}, false, false, {}}; return place_tree(l, r, p, c, [&](TreeDecorator& t) { });
}
MCCUDA_HD_FN bool part_183(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // jungle_bush
    bool any = false; if (!(can_survive(l, 30, p))) return any; any |= part_182(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_184(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // mega_jungle_tree
    static constexpr TreeShape c{149, 378, -4, {TRUNK_MEGA_JUNGLE, 10, 2, 19, {0}, 0.0f, -1}, {FOLIAGE_JUNGLE, 2, 0, 2, 0, {0.0f}}, {1, 0, 1, 2, 2, -1}, false, false, {}}; return place_tree(l, r, p, c, [&](TreeDecorator& t) { t.trunk_vine(); t.leave_vine(0.25f); });
}
MCCUDA_HD_FN bool part_185(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // mega_jungle_tree_checked
    bool any = false; if (!(can_survive(l, 36, p))) return any; any |= part_184(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_186(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // grass_jungle
    return place_simple_block(l, r, p, -6);
}
MCCUDA_HD_FN bool part_187(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {
    bool any = false; { Pos o = p; for (int n391 = 32; n391 > 0; n391--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 4); p.z += minus(r, 8); if (!((block_in(2, l.block(p)) && !(l.block(off(p, 0, -1, 0)) == 11)))) continue; any |= part_186(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_188(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // bamboo_vegetation
    if (r.next_float() < 0.05f) return part_181(l, r, f, p); if (r.next_float() < 0.15f) return part_183(l, r, f, p); if (r.next_float() < 0.7f) return part_185(l, r, f, p); return part_187(l, r, f, p);
}
MCCUDA_HD_FN bool part_189(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // bamboo_vegetation
    bool any = false; { Pos o = p; for (int n394 = ([&]() -> int { int w = r.next_int(10); return w < 9 ? 30 : 31; }()); n394 > 0; n394--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); if (l.top(WORLD_SURFACE, p.x, p.z) - l.top(OCEAN_FLOOR, p.x, p.z) > 0) continue; p.y = l.top(OCEAN_FLOOR, p.x, p.z); if (p.y <= l.low) continue; if (!has_feature(l.biome(p), f)) continue; any |= part_188(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_190(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // fallen_jungle_tree
    return place_fallen_tree(l, r, p, 149, -1013, [&](TreeDecorator& t) { t.trunk_vine(); }, [&](TreeDecorator& t) { { static constexpr int d[] = {1}; t.attached_to_logs(0.1f, -5, d, 1); } });
}
MCCUDA_HD_FN bool part_191(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // fallen_jungle_tree
    bool any = false; if (!(can_survive(l, 36, p))) return any; any |= part_190(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_192(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // jungle_tree
    static constexpr TreeShape c{149, 378, -4, {TRUNK_STRAIGHT, 4, 8, 0, {1}, 0.0f, -1}, {FOLIAGE_BLOB, 2, 0, 3, 0, {0.0f}}, {1, 0, 0, 1, 1, -1}, true, false, {}}; return place_tree(l, r, p, c, [&](TreeDecorator& t) { t.cocoa(0.2f); t.trunk_vine(); t.leave_vine(0.25f); });
}
MCCUDA_HD_FN bool part_193(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // jungle_tree
    bool any = false; if (!(can_survive(l, 36, p))) return any; any |= part_192(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_194(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // trees_sparse_jungle
    if (r.next_float() < 0.1f) return part_181(l, r, f, p); if (r.next_float() < 0.5f) return part_183(l, r, f, p); if (r.next_float() < 0.0125f) return part_191(l, r, f, p); return part_193(l, r, f, p);
}
MCCUDA_HD_FN bool part_195(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // trees_sparse_jungle
    bool any = false; { Pos o = p; for (int n401 = ([&]() -> int { int w = r.next_int(10); return w < 9 ? 2 : 3; }()); n401 > 0; n401--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); if (l.top(WORLD_SURFACE, p.x, p.z) - l.top(OCEAN_FLOOR, p.x, p.z) > 0) continue; p.y = l.top(OCEAN_FLOOR, p.x, p.z); if (p.y <= l.low) continue; if (!has_feature(l.biome(p), f)) continue; any |= part_194(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_196(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // red_poplar_leaf_litter
    static constexpr TreeShape c{167, 546, -4, {TRUNK_POPLAR, 7, 4, 0, {4, -1008}, 0.0f, -1}, {FOLIAGE_POPLAR, -1014, 0, -1015, 0, {0.15f}}, {1, 0, 0, 2, 2, -1}, true, false, {}}; return place_tree(l, r, p, c, [&](TreeDecorator& t) { t.place_on_ground(96, 4, 2, -7); t.place_on_ground(150, 2, 2, -8); t.shelf_mushroom(0.4f); });
}
MCCUDA_HD_FN bool part_197(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // red_poplar_leaf_litter
    bool any = false; if (!(can_survive(l, 86, p))) return any; any |= part_196(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_198(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // orange_poplar_leaf_litter
    static constexpr TreeShape c{167, 574, -4, {TRUNK_POPLAR, 7, 4, 0, {4, -1008}, 0.0f, -1}, {FOLIAGE_POPLAR, -1014, 0, -1015, 0, {0.15f}}, {1, 0, 0, 2, 2, -1}, true, false, {}}; return place_tree(l, r, p, c, [&](TreeDecorator& t) { t.place_on_ground(96, 4, 2, -7); t.place_on_ground(150, 2, 2, -8); t.shelf_mushroom(0.4f); });
}
MCCUDA_HD_FN bool part_199(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // orange_poplar_leaf_litter
    bool any = false; if (!(can_survive(l, 86, p))) return any; any |= part_198(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_200(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // yellow_poplar_leaf_litter
    static constexpr TreeShape c{167, 602, -4, {TRUNK_POPLAR, 7, 4, 0, {4, -1008}, 0.0f, -1}, {FOLIAGE_POPLAR, -1014, 0, -1015, 0, {0.15f}}, {1, 0, 0, 2, 2, -1}, true, false, {}}; return place_tree(l, r, p, c, [&](TreeDecorator& t) { t.place_on_ground(96, 4, 2, -7); t.place_on_ground(150, 2, 2, -8); t.shelf_mushroom(0.4f); });
}
MCCUDA_HD_FN bool part_201(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // yellow_poplar_leaf_litter
    bool any = false; if (!(can_survive(l, 86, p))) return any; any |= part_200(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_202(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // spruce
    static constexpr TreeShape c{143, 322, -4, {TRUNK_STRAIGHT, 5, 2, 1, {1}, 0.0f, -1}, {FOLIAGE_SPRUCE, -1003, -1016, -1002, 0, {0.0f}}, {2, 0, 0, 2, 2, -1}, true, false, {}}; return place_tree(l, r, p, c, [&](TreeDecorator& t) { });
}
MCCUDA_HD_FN bool part_203(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // spruce_checked
    bool any = false; if (!(can_survive(l, 32, p))) return any; any |= part_202(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_204(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // fallen_poplar_tree
    return place_fallen_tree(l, r, p, 167, -1012, [&](TreeDecorator& t) { }, [&](TreeDecorator& t) { { static constexpr int d[] = {1}; t.attached_to_logs(0.1f, 3828, d, 1); } t.shelf_mushroom(0.8f); });
}
MCCUDA_HD_FN bool part_205(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // fallen_poplar_tree
    bool any = false; if (!(can_survive(l, 86, p))) return any; any |= part_204(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_206(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // trees_dappled_forest
    int w = r.next_int(677); if (w < 200) return part_197(l, r, f, p); if (w < 440) return part_199(l, r, f, p); if (w < 530) return part_201(l, r, f, p); if (w < 557) return part_203(l, r, f, p); return part_205(l, r, f, p);
}
MCCUDA_HD_FN bool part_207(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // trees_dappled_forest
    bool any = false; { Pos o = p; for (int n411 = 6; n411 > 0; n411--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); if (l.top(WORLD_SURFACE, p.x, p.z) - l.top(OCEAN_FLOOR, p.x, p.z) > 0) continue; p.y = l.top(OCEAN_FLOOR, p.x, p.z); if (p.y <= l.low) continue; if (!has_feature(l.biome(p), f)) continue; any |= part_206(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_208(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // brown_mushroom
    return place_simple_block(l, r, p, 3828);
}
MCCUDA_HD_FN bool part_209(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // brown_mushroom_dappled_forest
    bool any = false; if (!(r.next_float() < 1.0f / 2.0f)) return any; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(MOTION_BLOCKING, p.x, p.z); if (p.y <= l.low) return any; if (!has_feature(l.biome(p), f)) return any; { Pos o = p; for (int n420 = 96; n420 > 0; n420--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 4); p.z += minus(r, 8); if (!((block_in(2, l.block(p)) && (p.y < l.top(MOTION_BLOCKING, p.x, p.z) || block_in(25, l.block(off(p, 0, -1, 0))))))) continue; any |= part_208(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_210(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // red_shrub
    return place_simple_block(l, r, p, 2367);
}
MCCUDA_HD_FN bool part_211(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // patch_red_shrub
    bool any = false; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(WORLD_SURFACE_WG, p.x, p.z); if (p.y <= l.low) return any; if (!has_feature(l.biome(p), f)) return any; { Pos o = p; for (int n426 = 8; n426 > 0; n426--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 4); p.z += minus(r, 8); if (!(block_in(2, l.block(p)))) continue; any |= part_210(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_212(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // oak_leaf_litter
    static constexpr TreeShape c{140, 294, -4, {TRUNK_STRAIGHT, 4, 2, 0, {1}, 0.0f, -1}, {FOLIAGE_BLOB, 2, 0, 3, 0, {0.0f}}, {1, 0, 0, 1, 1, -1}, true, false, {}}; return place_tree(l, r, p, c, [&](TreeDecorator& t) { t.place_on_ground(96, 4, 2, -7); t.place_on_ground(150, 2, 2, -8); });
}
MCCUDA_HD_FN bool part_213(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // oak_leaf_litter
    bool any = false; if (!(can_survive(l, 30, p))) return any; any |= part_212(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_214(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // trees_badlands
    if (r.next_float() < 0.0125f) return part_173(l, r, f, p); return part_213(l, r, f, p);
}
MCCUDA_HD_FN bool part_215(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // trees_badlands
    bool any = false; { Pos o = p; for (int n430 = ([&]() -> int { int w = r.next_int(10); return w < 9 ? 5 : 6; }()); n430 > 0; n430--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); if (l.top(WORLD_SURFACE, p.x, p.z) - l.top(OCEAN_FLOOR, p.x, p.z) > 0) continue; p.y = l.top(OCEAN_FLOOR, p.x, p.z); if (p.y <= l.low) continue; if (!has_feature(l.biome(p), f)) continue; if (!(can_survive(l, 30, p))) continue; any |= part_214(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_216(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // bamboo_no_podzol
    return place_bamboo(l, r, p, 0.0f);
}
MCCUDA_HD_FN bool part_217(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // bamboo_light
    bool any = false; if (!(r.next_float() < 1.0f / 4.0f)) return any; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(MOTION_BLOCKING, p.x, p.z); if (p.y <= l.low) return any; if (!has_feature(l.biome(p), f)) return any; any |= part_216(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_218(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // trees_jungle
    if (r.next_float() < 0.1f) return part_181(l, r, f, p); if (r.next_float() < 0.5f) return part_183(l, r, f, p); if (r.next_float() < 0.33333334f) return part_185(l, r, f, p); if (r.next_float() < 0.0125f) return part_191(l, r, f, p); return part_193(l, r, f, p);
}
MCCUDA_HD_FN bool part_219(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // trees_jungle
    bool any = false; { Pos o = p; for (int n440 = ([&]() -> int { int w = r.next_int(10); return w < 9 ? 50 : 51; }()); n440 > 0; n440--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); if (l.top(WORLD_SURFACE, p.x, p.z) - l.top(OCEAN_FLOOR, p.x, p.z) > 0) continue; p.y = l.top(OCEAN_FLOOR, p.x, p.z); if (p.y <= l.low) continue; if (!has_feature(l.biome(p), f)) continue; any |= part_218(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_220(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // tall_grass
    return place_simple_block(l, r, p, 15596);
}
MCCUDA_HD_FN bool part_221(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // patch_tall_grass
    bool any = false; if (!(r.next_float() < 1.0f / 5.0f)) return any; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(MOTION_BLOCKING, p.x, p.z); if (p.y <= l.low) return any; if (!has_feature(l.biome(p), f)) return any; { Pos o = p; for (int n449 = 96; n449 > 0; n449--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 4); p.z += minus(r, 8); if (!(block_in(2, l.block(p)))) continue; any |= part_220(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_222(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // trees_savanna
    bool any = false; { Pos o = p; for (int n452 = ([&]() -> int { int w = r.next_int(10); return w < 9 ? 1 : 2; }()); n452 > 0; n452--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); if (l.top(WORLD_SURFACE, p.x, p.z) - l.top(OCEAN_FLOOR, p.x, p.z) > 0) continue; p.y = l.top(OCEAN_FLOOR, p.x, p.z); if (p.y <= l.low) continue; if (!has_feature(l.biome(p), f)) continue; any |= part_176(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_223(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // flower_default
    return place_simple_block(l, r, p, -9);
}
MCCUDA_HD_FN bool part_224(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // flower_warm
    bool any = false; if (!(r.next_float() < 1.0f / 16.0f)) return any; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(MOTION_BLOCKING, p.x, p.z); if (p.y <= l.low) return any; if (!has_feature(l.biome(p), f)) return any; { Pos o = p; for (int n461 = 64; n461 > 0; n461--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 4); p.z += minus(r, 8); if (!(block_in(2, l.block(p)))) continue; any |= part_223(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_225(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // patch_grass_jungle
    bool any = false; { Pos o = p; for (int n464 = 25; n464 > 0; n464--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(WORLD_SURFACE_WG, p.x, p.z); if (p.y <= l.low) continue; if (!has_feature(l.biome(p), f)) continue; { Pos o = p; for (int n468 = 32; n468 > 0; n468--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 4); p.z += minus(r, 8); if (!((block_in(2, l.block(p)) && !(l.block(off(p, 0, -1, 0)) == 11)))) continue; any |= part_186(l, r, f, p); } }} }return any;
}
MCCUDA_HD_FN bool part_226(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // grass
    return place_simple_block(l, r, p, 2363);
}
MCCUDA_HD_FN bool part_227(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // patch_grass_savanna
    bool any = false; { Pos o = p; for (int n471 = 20; n471 > 0; n471--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(WORLD_SURFACE_WG, p.x, p.z); if (p.y <= l.low) continue; if (!has_feature(l.biome(p), f)) continue; { Pos o = p; for (int n475 = 32; n475 > 0; n475--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 4); p.z += minus(r, 8); if (!(block_in(2, l.block(p)))) continue; any |= part_226(l, r, f, p); } }} }return any;
}
MCCUDA_HD_FN bool part_228(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // pale_moss_vegetation
    return place_simple_block(l, r, p, -10);
}
MCCUDA_HD_FN bool part_229(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // pale_moss_patch
    return place_vegetation_patch(l, r, p, VegetationPatch{26, 37670, false, 1, 0.0f, 5, 0.3f, -1010, 0.75f, false}, [&](Pos p) { return part_228(l, r, f, p); });
}
MCCUDA_HD_FN bool part_230(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // pale_oak_creaking
    static constexpr TreeShape c{161, 490, -4, {TRUNK_DARK_OAK, 6, 2, 1, {0}, 0.0f, -1}, {FOLIAGE_DARK_OAK, 0, 0, 4, 0, {0.0f}}, {1, 1, 0, 1, 2, -1}, true, false, {}}; return place_tree(l, r, p, c, [&](TreeDecorator& t) { t.pale_moss(0.15f, 0.4f, 0.8f, [&](Pos p) { part_229(l, r, f, p); }); t.creaking_heart(1.0f); });
}
MCCUDA_HD_FN bool part_231(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // pale_oak_creaking_checked
    bool any = false; if (!(can_survive(l, 44, p))) return any; any |= part_230(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_232(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // pale_oak
    static constexpr TreeShape c{161, 490, -4, {TRUNK_DARK_OAK, 6, 2, 1, {0}, 0.0f, -1}, {FOLIAGE_DARK_OAK, 0, 0, 4, 0, {0.0f}}, {1, 1, 0, 1, 2, -1}, true, false, {}}; return place_tree(l, r, p, c, [&](TreeDecorator& t) { t.pale_moss(0.15f, 0.4f, 0.8f, [&](Pos p) { part_229(l, r, f, p); }); });
}
MCCUDA_HD_FN bool part_233(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // pale_oak_checked
    bool any = false; if (!(can_survive(l, 44, p))) return any; any |= part_232(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_234(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // pale_garden_vegetation
    if (r.next_float() < 0.1f) return part_231(l, r, f, p); if (r.next_float() < 0.9f) return part_233(l, r, f, p); return part_233(l, r, f, p);
}
MCCUDA_HD_FN bool part_235(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // pale_garden_vegetation
    bool any = false; { Pos o = p; for (int n480 = 16; n480 > 0; n480--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); if (l.top(WORLD_SURFACE, p.x, p.z) - l.top(OCEAN_FLOOR, p.x, p.z) > 0) continue; p.y = l.top(OCEAN_FLOOR, p.x, p.z); if (p.y <= l.low) continue; if (!has_feature(l.biome(p), f)) continue; any |= part_234(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_236(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // pale_moss_patch
    bool any = false; { Pos o = p; for (int n485 = 1; n485 > 0; n485--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(MOTION_BLOCKING_NO_LEAVES, p.x, p.z); if (p.y <= l.low) continue; if (!has_feature(l.biome(p), f)) continue; any |= part_229(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_237(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // pale_forest_flower
    return place_simple_block(l, r, p, 37836);
}
MCCUDA_HD_FN bool part_238(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // pale_garden_flowers
    bool any = false; if (!(r.next_float() < 1.0f / 8.0f)) return any; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(MOTION_BLOCKING_NO_LEAVES, p.x, p.z); if (p.y <= l.low) return any; if (!has_feature(l.biome(p), f)) return any; { Pos o = p; for (int n493 = 96; n493 > 0; n493--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 4); p.z += minus(r, 8); if (!(block_in(2, l.block(p)))) continue; any |= part_237(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_239(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // flower_pale_garden
    bool any = false; if (!(r.next_float() < 1.0f / 32.0f)) return any; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(MOTION_BLOCKING, p.x, p.z); if (p.y <= l.low) return any; if (!has_feature(l.biome(p), f)) return any; any |= part_237(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_240(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // huge_brown_mushroom
    return place_huge_mushroom(l, r, p, 9945, 10075, 3, 19, false);
}
MCCUDA_HD_FN bool part_241(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // huge_red_mushroom
    return place_huge_mushroom(l, r, p, 10009, 10075, 2, 19, true);
}
MCCUDA_HD_FN bool part_242(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // dark_oak_leaf_litter
    static constexpr TreeShape c{158, 462, -4, {TRUNK_DARK_OAK, 6, 2, 1, {0}, 0.0f, -1}, {FOLIAGE_DARK_OAK, 0, 0, 4, 0, {0.0f}}, {1, 1, 0, 1, 2, -1}, true, false, {}}; return place_tree(l, r, p, c, [&](TreeDecorator& t) { t.place_on_ground(96, 4, 2, -7); t.place_on_ground(150, 2, 2, -8); });
}
MCCUDA_HD_FN bool part_243(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // dark_oak_leaf_litter
    bool any = false; if (!(can_survive(l, 42, p))) return any; any |= part_242(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_244(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // fallen_birch_tree
    return place_fallen_tree(l, r, p, 146, -1017, [&](TreeDecorator& t) { }, [&](TreeDecorator& t) { { static constexpr int d[] = {1}; t.attached_to_logs(0.1f, -5, d, 1); } });
}
MCCUDA_HD_FN bool part_245(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // fallen_birch_tree
    bool any = false; if (!(can_survive(l, 34, p))) return any; any |= part_244(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_246(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // birch_leaf_litter
    static constexpr TreeShape c{146, 350, -4, {TRUNK_STRAIGHT, 5, 2, 0, {1}, 0.0f, -1}, {FOLIAGE_BLOB, 2, 0, 3, 0, {0.0f}}, {1, 0, 0, 1, 1, -1}, true, false, {}}; return place_tree(l, r, p, c, [&](TreeDecorator& t) { t.place_on_ground(96, 4, 2, -7); t.place_on_ground(150, 2, 2, -8); });
}
MCCUDA_HD_FN bool part_247(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // birch_leaf_litter
    bool any = false; if (!(can_survive(l, 34, p))) return any; any |= part_246(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_248(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // fancy_oak_leaf_litter
    static constexpr TreeShape c{140, 294, -4, {TRUNK_FANCY, 3, 11, 0, {0}, 0.0f, -1}, {FOLIAGE_FANCY, 2, 4, 4, 0, {0.0f}}, {0, 0, 0, 0, 0, 4}, true, false, {}}; return place_tree(l, r, p, c, [&](TreeDecorator& t) { t.place_on_ground(96, 4, 2, -7); t.place_on_ground(150, 2, 2, -8); });
}
MCCUDA_HD_FN bool part_249(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // fancy_oak_leaf_litter
    bool any = false; if (!(can_survive(l, 30, p))) return any; any |= part_248(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_250(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // dark_forest_vegetation
    if (r.next_float() < 0.025f) return part_240(l, r, f, p); if (r.next_float() < 0.05f) return part_241(l, r, f, p); if (r.next_float() < 0.6666667f) return part_243(l, r, f, p); if (r.next_float() < 0.0025f) return part_245(l, r, f, p); if (r.next_float() < 0.2f) return part_247(l, r, f, p); if (r.next_float() < 0.0125f) return part_173(l, r, f, p); if (r.next_float() < 0.1f) return part_249(l, r, f, p); return part_213(l, r, f, p);
}
MCCUDA_HD_FN bool part_251(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // dark_forest_vegetation
    bool any = false; { Pos o = p; for (int n504 = 16; n504 > 0; n504--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); if (l.top(WORLD_SURFACE, p.x, p.z) - l.top(OCEAN_FLOOR, p.x, p.z) > 0) continue; p.y = l.top(OCEAN_FLOOR, p.x, p.z); if (p.y <= l.low) continue; if (!has_feature(l.biome(p), f)) continue; any |= part_250(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_252(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // simple_block
    return place_simple_block(l, r, p, 15590);
}
MCCUDA_HD_FN bool part_253(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {
    bool any = false; { Pos o = p; for (int n509 = 96; n509 > 0; n509--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 4); p.z += minus(r, 8); if (!(block_in(2, l.block(p)))) continue; any |= part_252(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_254(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // simple_block
    return place_simple_block(l, r, p, 15592);
}
MCCUDA_HD_FN bool part_255(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {
    bool any = false; { Pos o = p; for (int n512 = 96; n512 > 0; n512--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 4); p.z += minus(r, 8); if (!(block_in(2, l.block(p)))) continue; any |= part_254(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_256(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // simple_block
    return place_simple_block(l, r, p, 15594);
}
MCCUDA_HD_FN bool part_257(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {
    bool any = false; { Pos o = p; for (int n515 = 96; n515 > 0; n515--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 4); p.z += minus(r, 8); if (!(block_in(2, l.block(p)))) continue; any |= part_256(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_258(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // simple_block
    return place_simple_block(l, r, p, 3827);
}
MCCUDA_HD_FN bool part_259(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {
    bool any = false; { Pos o = p; for (int n518 = 96; n518 > 0; n518--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 4); p.z += minus(r, 8); if (!(block_in(2, l.block(p)))) continue; any |= part_258(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_260(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // forest_flowers
    switch (r.next_int(4)) { case 0: return part_253(l, r, f, p); case 1: return part_255(l, r, f, p); case 2: return part_257(l, r, f, p); case 3: return part_259(l, r, f, p); } return false;
}
MCCUDA_HD_FN bool part_261(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // flower_forest_flowers
    bool any = false; if (!(r.next_float() < 1.0f / 7.0f)) return any; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(MOTION_BLOCKING, p.x, p.z); if (p.y <= l.low) return any; { Pos o = p; for (int n524 = clamp_i(r.between(-1, 3), 0, 3); n524 > 0; n524--) { Pos p = o; if (!has_feature(l.biome(p), f)) continue; any |= part_260(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_262(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // birch_bees_002
    static constexpr TreeShape c{146, 350, -4, {TRUNK_STRAIGHT, 5, 2, 0, {1}, 0.0f, -1}, {FOLIAGE_BLOB, 2, 0, 3, 0, {0.0f}}, {1, 0, 0, 1, 1, -1}, true, false, {}}; return place_tree(l, r, p, c, [&](TreeDecorator& t) { t.beehive(0.02f); });
}
MCCUDA_HD_FN bool part_263(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // birch_bees_002
    bool any = false; if (!(can_survive(l, 34, p))) return any; any |= part_262(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_264(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // fancy_oak_bees_002
    static constexpr TreeShape c{140, 294, -4, {TRUNK_FANCY, 3, 11, 0, {0}, 0.0f, -1}, {FOLIAGE_FANCY, 2, 4, 4, 0, {0.0f}}, {0, 0, 0, 0, 0, 4}, true, false, {}}; return place_tree(l, r, p, c, [&](TreeDecorator& t) { t.beehive(0.02f); });
}
MCCUDA_HD_FN bool part_265(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // fancy_oak_bees_002
    bool any = false; if (!(can_survive(l, 30, p))) return any; any |= part_264(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_266(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // oak_bees_002
    static constexpr TreeShape c{140, 294, -4, {TRUNK_STRAIGHT, 4, 2, 0, {1}, 0.0f, -1}, {FOLIAGE_BLOB, 2, 0, 3, 0, {0.0f}}, {1, 0, 0, 1, 1, -1}, true, false, {}}; return place_tree(l, r, p, c, [&](TreeDecorator& t) { t.beehive(0.02f); });
}
MCCUDA_HD_FN bool part_267(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // oak_bees_002
    bool any = false; if (!(can_survive(l, 30, p))) return any; any |= part_266(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_268(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // trees_flower_forest
    if (r.next_float() < 0.0025f) return part_245(l, r, f, p); if (r.next_float() < 0.2f) return part_263(l, r, f, p); if (r.next_float() < 0.1f) return part_265(l, r, f, p); return part_267(l, r, f, p);
}
MCCUDA_HD_FN bool part_269(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // trees_flower_forest
    bool any = false; { Pos o = p; for (int n529 = ([&]() -> int { int w = r.next_int(10); return w < 9 ? 6 : 7; }()); n529 > 0; n529--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); if (l.top(WORLD_SURFACE, p.x, p.z) - l.top(OCEAN_FLOOR, p.x, p.z) > 0) continue; p.y = l.top(OCEAN_FLOOR, p.x, p.z); if (p.y <= l.low) continue; if (!has_feature(l.biome(p), f)) continue; any |= part_268(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_270(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // flower_flower_forest
    return place_simple_block(l, r, p, -11);
}
MCCUDA_HD_FN bool part_271(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // flower_flower_forest
    bool any = false; { Pos o = p; for (int n534 = 3; n534 > 0; n534--) { Pos p = o; if (!(r.next_float() < 1.0f / 2.0f)) continue; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(MOTION_BLOCKING, p.x, p.z); if (p.y <= l.low) continue; if (!has_feature(l.biome(p), f)) continue; { Pos o = p; for (int n539 = 96; n539 > 0; n539--) { Pos p = o; p.x += minus(r, 7); p.y += minus(r, 3); p.z += minus(r, 7); if (!(block_in(2, l.block(p)))) continue; any |= part_270(l, r, f, p); } }} }return any;
}
MCCUDA_HD_FN bool part_272(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // forest_flowers
    bool any = false; if (!(r.next_float() < 1.0f / 7.0f)) return any; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(MOTION_BLOCKING, p.x, p.z); if (p.y <= l.low) return any; { Pos o = p; for (int n545 = clamp_i(r.between(-3, 1), 0, 1); n545 > 0; n545--) { Pos p = o; if (!has_feature(l.biome(p), f)) continue; any |= part_260(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_273(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // wildflower
    return place_simple_block(l, r, p, -12);
}
MCCUDA_HD_FN bool part_274(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // wildflowers_birch_forest
    bool any = false; { Pos o = p; for (int n547 = 3; n547 > 0; n547--) { Pos p = o; if (!(r.next_float() < 1.0f / 2.0f)) continue; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(MOTION_BLOCKING, p.x, p.z); if (p.y <= l.low) continue; if (!has_feature(l.biome(p), f)) continue; { Pos o = p; for (int n552 = 64; n552 > 0; n552--) { Pos p = o; p.x += minus(r, 7); p.y += minus(r, 3); p.z += minus(r, 7); if (!(block_in(2, l.block(p)))) continue; any |= part_273(l, r, f, p); } }} }return any;
}
MCCUDA_HD_FN bool part_275(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // fallen_super_birch_tree
    return place_fallen_tree(l, r, p, 146, -1018, [&](TreeDecorator& t) { }, [&](TreeDecorator& t) { { static constexpr int d[] = {1}; t.attached_to_logs(0.1f, -5, d, 1); } });
}
MCCUDA_HD_FN bool part_276(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // fallen_super_birch_tree
    bool any = false; if (!(can_survive(l, 34, p))) return any; any |= part_275(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_277(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // super_birch_bees_0002
    static constexpr TreeShape c{146, 350, -4, {TRUNK_STRAIGHT, 5, 2, 6, {1}, 0.0f, -1}, {FOLIAGE_BLOB, 2, 0, 3, 0, {0.0f}}, {1, 0, 0, 1, 1, -1}, true, false, {}}; return place_tree(l, r, p, c, [&](TreeDecorator& t) { t.beehive(0.002f); });
}
MCCUDA_HD_FN bool part_278(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // super_birch_bees_0002
    bool any = false; if (!(can_survive(l, 34, p))) return any; any |= part_277(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_279(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // birch_bees_0002
    static constexpr TreeShape c{146, 350, -4, {TRUNK_STRAIGHT, 5, 2, 0, {1}, 0.0f, -1}, {FOLIAGE_BLOB, 2, 0, 3, 0, {0.0f}}, {1, 0, 0, 1, 1, -1}, true, false, {}}; return place_tree(l, r, p, c, [&](TreeDecorator& t) { t.beehive(0.002f); });
}
MCCUDA_HD_FN bool part_280(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // birch_bees_0002
    bool any = false; if (!(can_survive(l, 34, p))) return any; any |= part_279(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_281(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // birch_tall
    if (r.next_float() < 0.00625f) return part_276(l, r, f, p); if (r.next_float() < 0.5f) return part_278(l, r, f, p); if (r.next_float() < 0.0125f) return part_245(l, r, f, p); return part_280(l, r, f, p);
}
MCCUDA_HD_FN bool part_282(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // birch_tall
    bool any = false; { Pos o = p; for (int n558 = ([&]() -> int { int w = r.next_int(10); return w < 9 ? 10 : 11; }()); n558 > 0; n558--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); if (l.top(WORLD_SURFACE, p.x, p.z) - l.top(OCEAN_FLOOR, p.x, p.z) > 0) continue; p.y = l.top(OCEAN_FLOOR, p.x, p.z); if (p.y <= l.low) continue; if (!has_feature(l.biome(p), f)) continue; any |= part_281(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_283(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // trees_birch
    if (r.next_float() < 0.0125f) return part_245(l, r, f, p); return part_280(l, r, f, p);
}
MCCUDA_HD_FN bool part_284(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // trees_birch
    bool any = false; { Pos o = p; for (int n563 = ([&]() -> int { int w = r.next_int(10); return w < 9 ? 10 : 11; }()); n563 > 0; n563--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); if (l.top(WORLD_SURFACE, p.x, p.z) - l.top(OCEAN_FLOOR, p.x, p.z) > 0) continue; p.y = l.top(OCEAN_FLOOR, p.x, p.z); if (p.y <= l.low) continue; if (!has_feature(l.biome(p), f)) continue; if (!(can_survive(l, 34, p))) continue; any |= part_283(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_285(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // birch_bees_0002_leaf_litter
    static constexpr TreeShape c{146, 350, -4, {TRUNK_STRAIGHT, 5, 2, 0, {1}, 0.0f, -1}, {FOLIAGE_BLOB, 2, 0, 3, 0, {0.0f}}, {1, 0, 0, 1, 1, -1}, true, false, {}}; return place_tree(l, r, p, c, [&](TreeDecorator& t) { t.beehive(0.002f); t.place_on_ground(96, 4, 2, -7); t.place_on_ground(150, 2, 2, -8); });
}
MCCUDA_HD_FN bool part_286(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // birch_bees_0002_leaf_litter
    bool any = false; if (!(can_survive(l, 34, p))) return any; any |= part_285(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_287(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // fancy_oak_bees_0002_leaf_litter
    static constexpr TreeShape c{140, 294, -4, {TRUNK_FANCY, 3, 11, 0, {0}, 0.0f, -1}, {FOLIAGE_FANCY, 2, 4, 4, 0, {0.0f}}, {0, 0, 0, 0, 0, 4}, true, false, {}}; return place_tree(l, r, p, c, [&](TreeDecorator& t) { t.beehive(0.002f); t.place_on_ground(96, 4, 2, -7); t.place_on_ground(150, 2, 2, -8); });
}
MCCUDA_HD_FN bool part_288(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // fancy_oak_bees_0002_leaf_litter
    bool any = false; if (!(can_survive(l, 30, p))) return any; any |= part_287(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_289(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // oak_bees_0002_leaf_litter
    static constexpr TreeShape c{140, 294, -4, {TRUNK_STRAIGHT, 4, 2, 0, {1}, 0.0f, -1}, {FOLIAGE_BLOB, 2, 0, 3, 0, {0.0f}}, {1, 0, 0, 1, 1, -1}, true, false, {}}; return place_tree(l, r, p, c, [&](TreeDecorator& t) { t.beehive(0.002f); t.place_on_ground(96, 4, 2, -7); t.place_on_ground(150, 2, 2, -8); });
}
MCCUDA_HD_FN bool part_290(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // oak_bees_0002_leaf_litter
    bool any = false; if (!(can_survive(l, 30, p))) return any; any |= part_289(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_291(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // trees_birch_and_oak_leaf_litter
    if (r.next_float() < 0.0025f) return part_245(l, r, f, p); if (r.next_float() < 0.2f) return part_286(l, r, f, p); if (r.next_float() < 0.1f) return part_288(l, r, f, p); if (r.next_float() < 0.0125f) return part_173(l, r, f, p); return part_290(l, r, f, p);
}
MCCUDA_HD_FN bool part_292(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // trees_birch_and_oak_leaf_litter
    bool any = false; { Pos o = p; for (int n572 = ([&]() -> int { int w = r.next_int(10); return w < 9 ? 10 : 11; }()); n572 > 0; n572--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); if (l.top(WORLD_SURFACE, p.x, p.z) - l.top(OCEAN_FLOOR, p.x, p.z) > 0) continue; p.y = l.top(OCEAN_FLOOR, p.x, p.z); if (p.y <= l.low) continue; if (!has_feature(l.biome(p), f)) continue; any |= part_291(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_293(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // patch_tall_grass_2
    bool any = false; { Pos o = p; for (int n577 = l.t->patches.simplex2d(o.x / 200.0, o.z / 200.0) < -0.8 ? 0 : 7; n577 > 0; n577--) { Pos p = o; if (!(r.next_float() < 1.0f / 32.0f)) continue; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(MOTION_BLOCKING, p.x, p.z); if (p.y <= l.low) continue; if (!has_feature(l.biome(p), f)) continue; { Pos o = p; for (int n582 = 96; n582 > 0; n582--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 4); p.z += minus(r, 8); if (!(block_in(2, l.block(p)))) continue; any |= part_220(l, r, f, p); } }} }return any;
}
MCCUDA_HD_FN bool part_294(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // cave_vine_in_moss
    ColumnLayer c[] = {{number(-1019, r), -13}, {number(1, r), -15}}; return place_block_column(l, r, p, c, 2, 0, 4, true);
}
MCCUDA_HD_FN bool part_295(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // moss_patch_ceiling
    return place_vegetation_patch(l, r, p, VegetationPatch{26, 35829, true, -1002, 0.0f, 5, 0.08f, -1012, 0.3f, false}, [&](Pos p) { return part_294(l, r, f, p); });
}
MCCUDA_HD_FN bool part_296(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // lush_caves_ceiling_vegetation
    bool any = false; { Pos o = p; for (int n585 = 125; n585 > 0; n585--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 0), 256); if (!scan_for(l, p, 1, 12, 5, 4)) continue; p.y += -1; if (!has_feature(l.biome(p), f)) continue; any |= part_295(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_297(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // cave_vine
    ColumnLayer c[] = {{number(-1021, r), -13}, {number(1, r), -15}}; return place_block_column(l, r, p, c, 2, 0, 4, true);
}
MCCUDA_HD_FN bool part_298(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // cave_vines
    bool any = false; { Pos o = p; for (int n591 = 188; n591 > 0; n591--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 0), 256); if (!scan_for(l, p, 1, 12, 20, 4)) continue; p.y += -1; if (!has_feature(l.biome(p), f)) continue; any |= part_297(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_299(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // simple_block
    return place_simple_block(l, r, p, -16);
}
MCCUDA_HD_FN bool part_300(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // block_column
    ColumnLayer c[] = {{number(-1022, r), 35869}, {number(1, r), 35855}}; return place_block_column(l, r, p, c, 2, 1, 18, true);
}
MCCUDA_HD_FN bool part_301(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // block_column
    ColumnLayer c[] = {{number(-1022, r), 35867}, {number(1, r), 35847}}; return place_block_column(l, r, p, c, 2, 1, 18, true);
}
MCCUDA_HD_FN bool part_302(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // block_column
    ColumnLayer c[] = {{number(-1022, r), 35865}, {number(1, r), 35839}}; return place_block_column(l, r, p, c, 2, 1, 18, true);
}
MCCUDA_HD_FN bool part_303(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // block_column
    ColumnLayer c[] = {{number(-1022, r), 35863}, {number(1, r), 35831}}; return place_block_column(l, r, p, c, 2, 1, 18, true);
}
MCCUDA_HD_FN bool part_304(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // dripleaf
    switch (r.next_int(5)) { case 0: return part_299(l, r, f, p); case 1: return part_300(l, r, f, p); case 2: return part_301(l, r, f, p); case 3: return part_302(l, r, f, p); case 4: return part_303(l, r, f, p); } return false;
}
MCCUDA_HD_FN bool part_305(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // clay_with_dripleaves
    return place_vegetation_patch(l, r, p, VegetationPatch{28, 9027, false, 3, 0.8f, 2, 0.05f, -1012, 0.7f, false}, [&](Pos p) { return part_304(l, r, f, p); });
}
MCCUDA_HD_FN bool part_306(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // clay_pool_with_dripleaves
    return place_vegetation_patch(l, r, p, VegetationPatch{28, 9027, false, 3, 0.8f, 5, 0.1f, -1012, 0.7f, true}, [&](Pos p) { return part_304(l, r, f, p); });
}
MCCUDA_HD_FN bool part_307(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // lush_caves_clay
    return r.next_boolean() ? part_305(l, r, f, p) : part_306(l, r, f, p);
}
MCCUDA_HD_FN bool part_308(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // lush_caves_clay
    bool any = false; { Pos o = p; for (int n597 = 62; n597 > 0; n597--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 0), 256); if (!scan_for(l, p, 0, 12, 5, 4)) continue; p.y += 1; if (!has_feature(l.biome(p), f)) continue; any |= part_307(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_309(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // moss_vegetation
    return place_simple_block(l, r, p, -17);
}
MCCUDA_HD_FN bool part_310(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // moss_patch
    return place_vegetation_patch(l, r, p, VegetationPatch{26, 35829, false, 1, 0.0f, 5, 0.8f, -1012, 0.3f, false}, [&](Pos p) { return part_309(l, r, f, p); });
}
MCCUDA_HD_FN bool part_311(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // lush_caves_vegetation
    bool any = false; { Pos o = p; for (int n603 = 125; n603 > 0; n603--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 0), 256); if (!scan_for(l, p, 0, 12, 5, 4)) continue; p.y += 1; if (!has_feature(l.biome(p), f)) continue; any |= part_310(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_312(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // azalea_tree
    static constexpr TreeShape c{140, -18, 35888, {TRUNK_BENDING, 4, 2, 0, {3, -1002}, 0.0f, -1}, {FOLIAGE_RANDOM_SPREAD, 3, 0, 2, 50, {0.0f}}, {1, 0, 0, 1, 1, -1}, false, false, {}}; return place_tree(l, r, p, c, [&](TreeDecorator& t) { });
}
MCCUDA_HD_FN bool part_313(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // rooted_azalea_tree
    return place_root_system(l, r, p, RootSystem{3, 0, 0, 3, 3, 35888, 20, 100, 3, 2, 35887, 20, 2, 21}, [&](Pos p) { return part_312(l, r, f, p); });
}
MCCUDA_HD_FN bool part_314(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // rooted_azalea_tree
    bool any = false; { Pos o = p; for (int n609 = r.between(1, 2); n609 > 0; n609--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 0), 256); if (!scan_for(l, p, 1, 12, 5, 4)) continue; p.y += -1; if (!has_feature(l.biome(p), f)) continue; any |= part_313(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_315(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // spore_blossom
    return place_simple_block(l, r, p, 35777);
}
MCCUDA_HD_FN bool part_316(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // spore_blossom
    bool any = false; { Pos o = p; for (int n615 = 25; n615 > 0; n615--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 0), 256); if (!scan_for(l, p, 1, 12, 5, 4)) continue; p.y += -1; if (!has_feature(l.biome(p), f)) continue; any |= part_315(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_317(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // vines
    return place_vines(l, p);
}
MCCUDA_HD_FN bool part_318(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // classic_vines_cave_feature
    bool any = false; { Pos o = p; for (int n621 = 256; n621 > 0; n621--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 0), 256); if (!has_feature(l.biome(p), f)) continue; any |= part_317(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_319(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // sunflower
    return place_simple_block(l, r, p, 15588);
}
MCCUDA_HD_FN bool part_320(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // patch_sunflower
    bool any = false; if (!(r.next_float() < 1.0f / 3.0f)) return any; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(MOTION_BLOCKING, p.x, p.z); if (p.y <= l.low) return any; if (!has_feature(l.biome(p), f)) return any; { Pos o = p; for (int n629 = 96; n629 > 0; n629--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 4); p.z += minus(r, 8); if (!(block_in(2, l.block(p)))) continue; any |= part_319(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_321(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // patch_grass_meadow
    bool any = false; { Pos o = p; for (int n632 = l.t->patches.simplex2d(o.x / 200.0, o.z / 200.0) < -0.8 ? 5 : 10; n632 > 0; n632--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(WORLD_SURFACE_WG, p.x, p.z); if (p.y <= l.low) continue; if (!has_feature(l.biome(p), f)) continue; { Pos o = p; for (int n636 = 16; n636 > 0; n636--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 4); p.z += minus(r, 8); if (!(block_in(2, l.block(p)))) continue; any |= part_226(l, r, f, p); } }} }return any;
}
MCCUDA_HD_FN bool part_322(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // flower_meadow
    return place_simple_block(l, r, p, -19);
}
MCCUDA_HD_FN bool part_323(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // flower_meadow
    bool any = false; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(MOTION_BLOCKING, p.x, p.z); if (p.y <= l.low) return any; if (!has_feature(l.biome(p), f)) return any; { Pos o = p; for (int n642 = 96; n642 > 0; n642--) { Pos p = o; p.x += minus(r, 7); p.y += minus(r, 3); p.z += minus(r, 7); if (!(block_in(2, l.block(p)))) continue; any |= part_322(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_324(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // fancy_oak_bees
    static constexpr TreeShape c{140, 294, -4, {TRUNK_FANCY, 3, 11, 0, {0}, 0.0f, -1}, {FOLIAGE_FANCY, 2, 4, 4, 0, {0.0f}}, {0, 0, 0, 0, 0, 4}, true, false, {}}; return place_tree(l, r, p, c, [&](TreeDecorator& t) { t.beehive(1.0f); });
}
MCCUDA_HD_FN bool part_325(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // fancy_oak_bees
    bool any = false; if (!(can_survive(l, 30, p))) return any; any |= part_324(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_326(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // super_birch_bees
    static constexpr TreeShape c{146, 350, -4, {TRUNK_STRAIGHT, 5, 2, 6, {1}, 0.0f, -1}, {FOLIAGE_BLOB, 2, 0, 3, 0, {0.0f}}, {1, 0, 0, 1, 1, -1}, true, false, {}}; return place_tree(l, r, p, c, [&](TreeDecorator& t) { t.beehive(1.0f); });
}
MCCUDA_HD_FN bool part_327(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // super_birch_bees
    bool any = false; if (!(can_survive(l, 34, p))) return any; any |= part_326(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_328(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // meadow_trees
    if (r.next_float() < 0.5f) return part_325(l, r, f, p); return part_327(l, r, f, p);
}
MCCUDA_HD_FN bool part_329(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // trees_meadow
    bool any = false; if (!(r.next_float() < 1.0f / 100.0f)) return any; p.x += r.next_int(16); p.z += r.next_int(16); if (l.top(WORLD_SURFACE, p.x, p.z) - l.top(OCEAN_FLOOR, p.x, p.z) > 0) return any; p.y = l.top(OCEAN_FLOOR, p.x, p.z); if (p.y <= l.low) return any; if (!has_feature(l.biome(p), f)) return any; any |= part_328(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_330(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // wildflowers_meadow
    bool any = false; { Pos o = p; for (int n652 = l.t->patches.simplex2d(o.x / 200.0, o.z / 200.0) < -0.8 ? 5 : 10; n652 > 0; n652--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(MOTION_BLOCKING, p.x, p.z); if (p.y <= l.low) continue; if (!has_feature(l.biome(p), f)) continue; { Pos o = p; for (int n656 = 8; n656 > 0; n656--) { Pos p = o; p.x += minus(r, 7); p.y += minus(r, 3); p.z += minus(r, 7); if (!(block_in(2, l.block(p)))) continue; any |= part_273(l, r, f, p); } }} }return any;
}
MCCUDA_HD_FN bool part_331(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // fallen_spruce_tree
    return place_fallen_tree(l, r, p, 143, -1007, [&](TreeDecorator& t) { }, [&](TreeDecorator& t) { { static constexpr int d[] = {1}; t.attached_to_logs(0.1f, -5, d, 1); } });
}
MCCUDA_HD_FN bool part_332(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // fallen_spruce_tree
    bool any = false; if (!(can_survive(l, 32, p))) return any; any |= part_331(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_333(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // trees_windswept_hills
    if (r.next_float() < 0.008325f) return part_332(l, r, f, p); if (r.next_float() < 0.666f) return part_203(l, r, f, p); if (r.next_float() < 0.1f) return part_181(l, r, f, p); if (r.next_float() < 0.0125f) return part_173(l, r, f, p); return part_175(l, r, f, p);
}
MCCUDA_HD_FN bool part_334(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // trees_windswept_forest
    bool any = false; { Pos o = p; for (int n660 = ([&]() -> int { int w = r.next_int(10); return w < 9 ? 3 : 4; }()); n660 > 0; n660--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); if (l.top(WORLD_SURFACE, p.x, p.z) - l.top(OCEAN_FLOOR, p.x, p.z) > 0) continue; p.y = l.top(OCEAN_FLOOR, p.x, p.z); if (p.y <= l.low) continue; if (!has_feature(l.biome(p), f)) continue; any |= part_333(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_335(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // large_fern
    return place_simple_block(l, r, p, 15598);
}
MCCUDA_HD_FN bool part_336(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // patch_large_fern
    bool any = false; if (!(r.next_float() < 1.0f / 5.0f)) return any; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(MOTION_BLOCKING, p.x, p.z); if (p.y <= l.low) return any; if (!has_feature(l.biome(p), f)) return any; { Pos o = p; for (int n669 = 96; n669 > 0; n669--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 4); p.z += minus(r, 8); if (!(block_in(2, l.block(p)))) continue; any |= part_335(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_337(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // mega_spruce
    static constexpr TreeShape c{143, 322, -4, {TRUNK_GIANT, 13, 2, 14, {0}, 0.0f, -1}, {FOLIAGE_MEGA_PINE, 0, 0, -1023, 0, {0.0f}}, {1, 0, 1, 2, 2, -1}, false, false, {}}; return place_tree(l, r, p, c, [&](TreeDecorator& t) { t.alter_ground(-20); });
}
MCCUDA_HD_FN bool part_338(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // mega_spruce_checked
    bool any = false; if (!(can_survive(l, 32, p))) return any; any |= part_337(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_339(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // mega_pine
    static constexpr TreeShape c{143, 322, -4, {TRUNK_GIANT, 13, 2, 14, {0}, 0.0f, -1}, {FOLIAGE_MEGA_PINE, 0, 0, -1024, 0, {0.0f}}, {1, 0, 1, 2, 2, -1}, false, false, {}}; return place_tree(l, r, p, c, [&](TreeDecorator& t) { t.alter_ground(-20); });
}
MCCUDA_HD_FN bool part_340(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // mega_pine_checked
    bool any = false; if (!(can_survive(l, 32, p))) return any; any |= part_339(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_341(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // pine
    static constexpr TreeShape c{143, 322, -4, {TRUNK_STRAIGHT, 6, 4, 0, {1}, 0.0f, -1}, {FOLIAGE_PINE, 1, 1, -1001, 0, {0.0f}}, {2, 0, 0, 2, 2, -1}, true, false, {}}; return place_tree(l, r, p, c, [&](TreeDecorator& t) { });
}
MCCUDA_HD_FN bool part_342(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // pine_checked
    bool any = false; if (!(can_survive(l, 32, p))) return any; any |= part_341(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_343(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // trees_old_growth_pine_taiga
    if (r.next_float() < 0.025641026f) return part_338(l, r, f, p); if (r.next_float() < 0.30769232f) return part_340(l, r, f, p); if (r.next_float() < 0.33333334f) return part_342(l, r, f, p); if (r.next_float() < 0.0125f) return part_332(l, r, f, p); return part_203(l, r, f, p);
}
MCCUDA_HD_FN bool part_344(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // trees_old_growth_pine_taiga
    bool any = false; { Pos o = p; for (int n675 = ([&]() -> int { int w = r.next_int(10); return w < 9 ? 10 : 11; }()); n675 > 0; n675--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); if (l.top(WORLD_SURFACE, p.x, p.z) - l.top(OCEAN_FLOOR, p.x, p.z) > 0) continue; p.y = l.top(OCEAN_FLOOR, p.x, p.z); if (p.y <= l.low) continue; if (!has_feature(l.biome(p), f)) continue; any |= part_343(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_345(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // trees_old_growth_spruce_taiga
    if (r.next_float() < 0.33333334f) return part_338(l, r, f, p); if (r.next_float() < 0.33333334f) return part_342(l, r, f, p); if (r.next_float() < 0.0125f) return part_332(l, r, f, p); return part_203(l, r, f, p);
}
MCCUDA_HD_FN bool part_346(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // trees_old_growth_spruce_taiga
    bool any = false; { Pos o = p; for (int n680 = ([&]() -> int { int w = r.next_int(10); return w < 9 ? 10 : 11; }()); n680 > 0; n680--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); if (l.top(WORLD_SURFACE, p.x, p.z) - l.top(OCEAN_FLOOR, p.x, p.z) > 0) continue; p.y = l.top(OCEAN_FLOOR, p.x, p.z); if (p.y <= l.low) continue; if (!has_feature(l.biome(p), f)) continue; any |= part_345(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_347(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // trees_taiga
    if (r.next_float() < 0.33333334f) return part_342(l, r, f, p); if (r.next_float() < 0.0125f) return part_332(l, r, f, p); return part_203(l, r, f, p);
}
MCCUDA_HD_FN bool part_348(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // trees_taiga
    bool any = false; { Pos o = p; for (int n685 = ([&]() -> int { int w = r.next_int(10); return w < 9 ? 10 : 11; }()); n685 > 0; n685--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); if (l.top(WORLD_SURFACE, p.x, p.z) - l.top(OCEAN_FLOOR, p.x, p.z) > 0) continue; p.y = l.top(OCEAN_FLOOR, p.x, p.z); if (p.y <= l.low) continue; if (!has_feature(l.biome(p), f)) continue; any |= part_347(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_349(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // pine_on_snow
    bool any = false; if (!scan_for(l, p, 1, 8, 22, -1)) return any; if (!(block_in(32, l.block(off(p, 0, -1, 0))))) return any; any |= part_341(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_350(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // spruce_on_snow
    bool any = false; if (!scan_for(l, p, 1, 8, 22, -1)) return any; if (!(block_in(32, l.block(off(p, 0, -1, 0))))) return any; any |= part_202(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_351(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // trees_grove
    if (r.next_float() < 0.33333334f) return part_349(l, r, f, p); return part_350(l, r, f, p);
}
MCCUDA_HD_FN bool part_352(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // trees_grove
    bool any = false; { Pos o = p; for (int n694 = ([&]() -> int { int w = r.next_int(10); return w < 9 ? 10 : 11; }()); n694 > 0; n694--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); if (l.top(WORLD_SURFACE, p.x, p.z) - l.top(OCEAN_FLOOR, p.x, p.z) > 0) continue; p.y = l.top(OCEAN_FLOOR, p.x, p.z); if (p.y <= l.low) continue; if (!has_feature(l.biome(p), f)) continue; any |= part_351(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_353(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // trees_windswept_hills
    bool any = false; { Pos o = p; for (int n699 = ([&]() -> int { int w = r.next_int(10); return w < 9 ? 0 : 1; }()); n699 > 0; n699--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); if (l.top(WORLD_SURFACE, p.x, p.z) - l.top(OCEAN_FLOOR, p.x, p.z) > 0) continue; p.y = l.top(OCEAN_FLOOR, p.x, p.z); if (p.y <= l.low) continue; if (!has_feature(l.biome(p), f)) continue; any |= part_333(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_354(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // trees_snowy
    if (r.next_float() < 0.0125f) return part_332(l, r, f, p); return part_203(l, r, f, p);
}
MCCUDA_HD_FN bool part_355(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // trees_snowy
    bool any = false; { Pos o = p; for (int n704 = ([&]() -> int { int w = r.next_int(10); return w < 9 ? 0 : 1; }()); n704 > 0; n704--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); if (l.top(WORLD_SURFACE, p.x, p.z) - l.top(OCEAN_FLOOR, p.x, p.z) > 0) continue; p.y = l.top(OCEAN_FLOOR, p.x, p.z); if (p.y <= l.low) continue; if (!has_feature(l.biome(p), f)) continue; if (!(can_survive(l, 32, p))) continue; any |= part_354(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_356(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // tall_mangrove
    static constexpr TreeShape c{164, 518, -4, {TRUNK_UPWARDS_BRANCHING, 4, 1, 9, {-1026, -1027}, 0.5f, 33}, {FOLIAGE_RANDOM_SPREAD, 3, 0, 2, 70, {0.0f}}, {3, 0, 0, 2, 2, -1}, true, true, {-1024, 170, 35780, 0.5f, 34, 35, 172, 8, 15, 0.2f}}; return place_tree(l, r, p, c, [&](TreeDecorator& t) { t.leave_vine(0.125f); { static constexpr int d[] = {0}; t.attached_to_leaves(0.14f, 1, 0, -21, 2, d, 1); } t.beehive(0.01f); });
}
MCCUDA_HD_FN bool part_357(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // tall_mangrove_checked
    bool any = false; if (!(can_survive(l, 51, p))) return any; any |= part_356(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_358(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // mangrove
    static constexpr TreeShape c{164, 518, -4, {TRUNK_UPWARDS_BRANCHING, 2, 1, 4, {-1008, -1027}, 0.5f, 33}, {FOLIAGE_RANDOM_SPREAD, 3, 0, 2, 70, {0.0f}}, {2, 0, 0, 2, 2, -1}, true, true, {-1028, 170, 35780, 0.5f, 34, 35, 172, 8, 15, 0.2f}}; return place_tree(l, r, p, c, [&](TreeDecorator& t) { t.leave_vine(0.125f); { static constexpr int d[] = {0}; t.attached_to_leaves(0.14f, 1, 0, -21, 2, d, 1); } t.beehive(0.01f); });
}
MCCUDA_HD_FN bool part_359(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // mangrove_checked
    bool any = false; if (!(can_survive(l, 51, p))) return any; any |= part_358(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_360(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // mangrove_vegetation
    if (r.next_float() < 0.85f) return part_357(l, r, f, p); return part_359(l, r, f, p);
}
MCCUDA_HD_FN bool part_361(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // trees_mangrove
    bool any = false; { Pos o = p; for (int n712 = 25; n712 > 0; n712--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); if (l.top(WORLD_SURFACE, p.x, p.z) - l.top(OCEAN_FLOOR, p.x, p.z) > 5) continue; p.y = l.top(OCEAN_FLOOR, p.x, p.z); if (p.y <= l.low) continue; if (!has_feature(l.biome(p), f)) continue; any |= part_360(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_362(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // swamp_oak
    static constexpr TreeShape c{140, 294, -4, {TRUNK_STRAIGHT, 5, 3, 0, {1}, 0.0f, -1}, {FOLIAGE_BLOB, 3, 0, 3, 0, {0.0f}}, {1, 0, 0, 1, 1, -1}, false, false, {}}; return place_tree(l, r, p, c, [&](TreeDecorator& t) { t.leave_vine(0.25f); });
}
MCCUDA_HD_FN bool part_363(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // trees_swamp
    bool any = false; { Pos o = p; for (int n717 = ([&]() -> int { int w = r.next_int(10); return w < 9 ? 2 : 3; }()); n717 > 0; n717--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); if (l.top(WORLD_SURFACE, p.x, p.z) - l.top(OCEAN_FLOOR, p.x, p.z) > 2) continue; p.y = l.top(OCEAN_FLOOR, p.x, p.z); if (p.y <= l.low) continue; if (!has_feature(l.biome(p), f)) continue; if (!(can_survive(l, 30, p))) continue; any |= part_362(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_364(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // flower_swamp
    return place_simple_block(l, r, p, 3817);
}
MCCUDA_HD_FN bool part_365(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // flower_swamp
    bool any = false; if (!(r.next_float() < 1.0f / 32.0f)) return any; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(MOTION_BLOCKING, p.x, p.z); if (p.y <= l.low) return any; if (!has_feature(l.biome(p), f)) return any; { Pos o = p; for (int n727 = 64; n727 > 0; n727--) { Pos p = o; p.x += minus(r, 7); p.y += minus(r, 3); p.z += minus(r, 7); if (!(block_in(2, l.block(p)))) continue; any |= part_364(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_366(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // trees_water
    if (r.next_float() < 0.1f) return part_181(l, r, f, p); return part_175(l, r, f, p);
}
MCCUDA_HD_FN bool part_367(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // trees_water
    bool any = false; { Pos o = p; for (int n730 = ([&]() -> int { int w = r.next_int(10); return w < 9 ? 0 : 1; }()); n730 > 0; n730--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); if (l.top(WORLD_SURFACE, p.x, p.z) - l.top(OCEAN_FLOOR, p.x, p.z) > 0) continue; p.y = l.top(OCEAN_FLOOR, p.x, p.z); if (p.y <= l.low) continue; if (!has_feature(l.biome(p), f)) continue; any |= part_366(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_368(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // bush
    return place_simple_block(l, r, p, 2366);
}
MCCUDA_HD_FN bool part_369(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // patch_bush
    bool any = false; if (!(r.next_float() < 1.0f / 4.0f)) return any; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(MOTION_BLOCKING, p.x, p.z); if (p.y <= l.low) return any; if (!has_feature(l.biome(p), f)) return any; { Pos o = p; for (int n739 = 24; n739 > 0; n739--) { Pos p = o; p.x += minus(r, 6); p.y += minus(r, 4); p.z += minus(r, 6); if (!(block_in(2, l.block(p)))) continue; any |= part_368(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_370(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // fancy_oak_bees_005
    static constexpr TreeShape c{140, 294, -4, {TRUNK_FANCY, 3, 11, 0, {0}, 0.0f, -1}, {FOLIAGE_FANCY, 2, 4, 4, 0, {0.0f}}, {0, 0, 0, 0, 0, 4}, true, false, {}}; return place_tree(l, r, p, c, [&](TreeDecorator& t) { t.beehive(0.05f); });
}
MCCUDA_HD_FN bool part_371(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // oak_bees_005
    static constexpr TreeShape c{140, 294, -4, {TRUNK_STRAIGHT, 4, 2, 0, {1}, 0.0f, -1}, {FOLIAGE_BLOB, 2, 0, 3, 0, {0.0f}}, {1, 0, 0, 1, 1, -1}, true, false, {}}; return place_tree(l, r, p, c, [&](TreeDecorator& t) { t.beehive(0.05f); });
}
MCCUDA_HD_FN bool part_372(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // trees_plains
    if (r.next_float() < 0.33333334f) return part_370(l, r, f, p); if (r.next_float() < 0.0125f) return part_173(l, r, f, p); return part_371(l, r, f, p);
}
MCCUDA_HD_FN bool part_373(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // trees_plains
    bool any = false; { Pos o = p; for (int n742 = ([&]() -> int { int w = r.next_int(20); return w < 19 ? 0 : 1; }()); n742 > 0; n742--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); if (l.top(WORLD_SURFACE, p.x, p.z) - l.top(OCEAN_FLOOR, p.x, p.z) > 0) continue; p.y = l.top(OCEAN_FLOOR, p.x, p.z); if (p.y <= l.low) continue; if (!(can_survive(l, 30, p))) continue; if (!has_feature(l.biome(p), f)) continue; any |= part_372(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_374(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // flower_plain
    return place_simple_block(l, r, p, -22);
}
MCCUDA_HD_FN bool part_375(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // flower_plains
    bool any = false; { Pos o = p; for (int n748 = l.t->patches.simplex2d(o.x / 200.0, o.z / 200.0) < -0.8 ? 15 : 4; n748 > 0; n748--) { Pos p = o; if (!(r.next_float() < 1.0f / 32.0f)) continue; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(MOTION_BLOCKING, p.x, p.z); if (p.y <= l.low) continue; if (!has_feature(l.biome(p), f)) continue; { Pos o = p; for (int n753 = 64; n753 > 0; n753--) { Pos p = o; p.x += minus(r, 7); p.y += minus(r, 3); p.z += minus(r, 7); if (!(block_in(2, l.block(p)))) continue; any |= part_374(l, r, f, p); } }} }return any;
}
MCCUDA_HD_FN bool part_376(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // patch_grass_plain
    bool any = false; { Pos o = p; for (int n756 = l.t->patches.simplex2d(o.x / 200.0, o.z / 200.0) < -0.8 ? 5 : 10; n756 > 0; n756--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(WORLD_SURFACE_WG, p.x, p.z); if (p.y <= l.low) continue; if (!has_feature(l.biome(p), f)) continue; { Pos o = p; for (int n760 = 32; n760 > 0; n760--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 4); p.z += minus(r, 8); if (!(block_in(2, l.block(p)))) continue; any |= part_226(l, r, f, p); } }} }return any;
}
MCCUDA_HD_FN bool part_377(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // flower_cherry
    return place_simple_block(l, r, p, -23);
}
MCCUDA_HD_FN bool part_378(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // flower_cherry
    bool any = false; { Pos o = p; for (int n763 = l.t->patches.simplex2d(o.x / 200.0, o.z / 200.0) < -0.8 ? 5 : 10; n763 > 0; n763--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(MOTION_BLOCKING, p.x, p.z); if (p.y <= l.low) continue; if (!has_feature(l.biome(p), f)) continue; { Pos o = p; for (int n767 = 96; n767 > 0; n767--) { Pos p = o; p.x += minus(r, 7); p.y += minus(r, 3); p.z += minus(r, 7); if (!(block_in(2, l.block(p)))) continue; any |= part_377(l, r, f, p); } }} }return any;
}
MCCUDA_HD_FN bool part_379(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // cherry_bees_005
    static constexpr TreeShape c{155, 434, -4, {TRUNK_CHERRY, 7, 1, 0, {-1029, -1010, -1030, -1031, -1032}, 0.0f, -1}, {FOLIAGE_CHERRY, 4, 0, 5, 0, {0.25f, 0.25f, 0.16666667f, 0.33333334f}}, {1, 0, 0, 2, 2, -1}, true, false, {}}; return place_tree(l, r, p, c, [&](TreeDecorator& t) { t.beehive(0.05f); });
}
MCCUDA_HD_FN bool part_380(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // trees_cherry
    bool any = false; { Pos o = p; for (int n770 = ([&]() -> int { int w = r.next_int(10); return w < 9 ? 10 : 11; }()); n770 > 0; n770--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); if (l.top(WORLD_SURFACE, p.x, p.z) - l.top(OCEAN_FLOOR, p.x, p.z) > 0) continue; p.y = l.top(OCEAN_FLOOR, p.x, p.z); if (p.y <= l.low) continue; if (!has_feature(l.biome(p), f)) continue; if (!(can_survive(l, 40, p))) continue; any |= part_379(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_381(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // flower_default
    bool any = false; if (!(r.next_float() < 1.0f / 32.0f)) return any; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(MOTION_BLOCKING, p.x, p.z); if (p.y <= l.low) return any; if (!has_feature(l.biome(p), f)) return any; { Pos o = p; for (int n780 = 64; n780 > 0; n780--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 4); p.z += minus(r, 8); if (!(block_in(2, l.block(p)))) continue; any |= part_223(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_382(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // taiga_grass
    return place_simple_block(l, r, p, -24);
}
MCCUDA_HD_FN bool part_383(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // patch_grass_taiga
    bool any = false; { Pos o = p; for (int n783 = 7; n783 > 0; n783--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(WORLD_SURFACE_WG, p.x, p.z); if (p.y <= l.low) continue; if (!has_feature(l.biome(p), f)) continue; { Pos o = p; for (int n787 = 32; n787 > 0; n787--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 4); p.z += minus(r, 8); if (!(block_in(2, l.block(p)))) continue; any |= part_382(l, r, f, p); } }} }return any;
}
MCCUDA_HD_FN bool part_384(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // patch_grass_forest
    bool any = false; { Pos o = p; for (int n790 = 2; n790 > 0; n790--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(WORLD_SURFACE_WG, p.x, p.z); if (p.y <= l.low) continue; if (!has_feature(l.biome(p), f)) continue; { Pos o = p; for (int n794 = 32; n794 > 0; n794--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 4); p.z += minus(r, 8); if (!(block_in(2, l.block(p)))) continue; any |= part_226(l, r, f, p); } }} }return any;
}
MCCUDA_HD_FN bool part_385(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // patch_grass_taiga_2
    bool any = false; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(WORLD_SURFACE_WG, p.x, p.z); if (p.y <= l.low) return any; if (!has_feature(l.biome(p), f)) return any; { Pos o = p; for (int n800 = 32; n800 > 0; n800--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 4); p.z += minus(r, 8); if (!(block_in(2, l.block(p)))) continue; any |= part_382(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_386(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // patch_grass_normal
    bool any = false; { Pos o = p; for (int n803 = 5; n803 > 0; n803--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(WORLD_SURFACE_WG, p.x, p.z); if (p.y <= l.low) continue; if (!has_feature(l.biome(p), f)) continue; { Pos o = p; for (int n807 = 32; n807 > 0; n807--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 4); p.z += minus(r, 8); if (!(block_in(2, l.block(p)))) continue; any |= part_226(l, r, f, p); } }} }return any;
}
MCCUDA_HD_FN bool part_387(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // dead_bush
    return place_simple_block(l, r, p, 2365);
}
MCCUDA_HD_FN bool part_388(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // patch_dead_bush
    bool any = false; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(WORLD_SURFACE_WG, p.x, p.z); if (p.y <= l.low) return any; if (!has_feature(l.biome(p), f)) return any; { Pos o = p; for (int n813 = 4; n813 > 0; n813--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 4); p.z += minus(r, 8); if (!(block_in(2, l.block(p)))) continue; any |= part_387(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_389(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // brown_mushroom_old_growth
    bool any = false; { Pos o = p; for (int n816 = 3; n816 > 0; n816--) { Pos p = o; if (!(r.next_float() < 1.0f / 4.0f)) continue; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(MOTION_BLOCKING, p.x, p.z); if (p.y <= l.low) continue; if (!has_feature(l.biome(p), f)) continue; { Pos o = p; for (int n821 = 96; n821 > 0; n821--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 4); p.z += minus(r, 8); if (!((block_in(2, l.block(p)) && (p.y < l.top(MOTION_BLOCKING, p.x, p.z) || block_in(25, l.block(off(p, 0, -1, 0))))))) continue; any |= part_208(l, r, f, p); } }} }return any;
}
MCCUDA_HD_FN bool part_390(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // red_mushroom
    return place_simple_block(l, r, p, 3829);
}
MCCUDA_HD_FN bool part_391(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // red_mushroom_old_growth
    bool any = false; if (!(r.next_float() < 1.0f / 171.0f)) return any; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(MOTION_BLOCKING, p.x, p.z); if (p.y <= l.low) return any; if (!has_feature(l.biome(p), f)) return any; { Pos o = p; for (int n828 = 96; n828 > 0; n828--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 4); p.z += minus(r, 8); if (!((block_in(2, l.block(p)) && (p.y < l.top(MOTION_BLOCKING, p.x, p.z) || block_in(25, l.block(off(p, 0, -1, 0))))))) continue; any |= part_390(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_392(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // waterlily
    return place_simple_block(l, r, p, 11067);
}
MCCUDA_HD_FN bool part_393(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // patch_waterlily
    bool any = false; { Pos o = p; for (int n831 = 4; n831 > 0; n831--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(WORLD_SURFACE_WG, p.x, p.z); if (p.y <= l.low) continue; if (!has_feature(l.biome(p), f)) continue; { Pos o = p; for (int n835 = 10; n835 > 0; n835--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 4); p.z += minus(r, 8); if (!(block_in(2, l.block(p)))) continue; any |= part_392(l, r, f, p); } }} }return any;
}
MCCUDA_HD_FN bool part_394(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // brown_mushroom_swamp
    bool any = false; { Pos o = p; for (int n838 = 2; n838 > 0; n838--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(MOTION_BLOCKING, p.x, p.z); if (p.y <= l.low) continue; if (!has_feature(l.biome(p), f)) continue; { Pos o = p; for (int n842 = 96; n842 > 0; n842--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 4); p.z += minus(r, 8); if (!((block_in(2, l.block(p)) && (p.y < l.top(MOTION_BLOCKING, p.x, p.z) || block_in(25, l.block(off(p, 0, -1, 0))))))) continue; any |= part_208(l, r, f, p); } }} }return any;
}
MCCUDA_HD_FN bool part_395(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // red_mushroom_swamp
    bool any = false; if (!(r.next_float() < 1.0f / 64.0f)) return any; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(MOTION_BLOCKING, p.x, p.z); if (p.y <= l.low) return any; if (!has_feature(l.biome(p), f)) return any; { Pos o = p; for (int n849 = 96; n849 > 0; n849--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 4); p.z += minus(r, 8); if (!((block_in(2, l.block(p)) && (p.y < l.top(MOTION_BLOCKING, p.x, p.z) || block_in(25, l.block(off(p, 0, -1, 0))))))) continue; any |= part_390(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_396(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // patch_grass_badlands
    bool any = false; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(WORLD_SURFACE_WG, p.x, p.z); if (p.y <= l.low) return any; if (!has_feature(l.biome(p), f)) return any; { Pos o = p; for (int n855 = 32; n855 > 0; n855--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 4); p.z += minus(r, 8); if (!(block_in(2, l.block(p)))) continue; any |= part_226(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_397(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // dry_grass
    return place_simple_block(l, r, p, -25);
}
MCCUDA_HD_FN bool part_398(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // patch_dry_grass_desert
    bool any = false; if (!(r.next_float() < 1.0f / 3.0f)) return any; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(MOTION_BLOCKING, p.x, p.z); if (p.y <= l.low) return any; if (!has_feature(l.biome(p), f)) return any; { Pos o = p; for (int n862 = 64; n862 > 0; n862--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 4); p.z += minus(r, 8); if (!(block_in(2, l.block(p)))) continue; any |= part_397(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_399(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // patch_dead_bush_2
    bool any = false; { Pos o = p; for (int n865 = 2; n865 > 0; n865--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(WORLD_SURFACE_WG, p.x, p.z); if (p.y <= l.low) continue; if (!has_feature(l.biome(p), f)) continue; { Pos o = p; for (int n869 = 4; n869 > 0; n869--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 4); p.z += minus(r, 8); if (!(block_in(2, l.block(p)))) continue; any |= part_387(l, r, f, p); } }} }return any;
}
MCCUDA_HD_FN bool part_400(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // patch_dry_grass_badlands
    bool any = false; if (!(r.next_float() < 1.0f / 6.0f)) return any; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(MOTION_BLOCKING, p.x, p.z); if (p.y <= l.low) return any; if (!has_feature(l.biome(p), f)) return any; { Pos o = p; for (int n876 = 64; n876 > 0; n876--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 4); p.z += minus(r, 8); if (!(block_in(2, l.block(p)))) continue; any |= part_397(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_401(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // patch_dead_bush_badlands
    bool any = false; { Pos o = p; for (int n879 = 20; n879 > 0; n879--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(WORLD_SURFACE_WG, p.x, p.z); if (p.y <= l.low) continue; if (!has_feature(l.biome(p), f)) continue; { Pos o = p; for (int n883 = 4; n883 > 0; n883--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 4); p.z += minus(r, 8); if (!(block_in(2, l.block(p)))) continue; any |= part_387(l, r, f, p); } }} }return any;
}
MCCUDA_HD_FN bool part_402(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // brown_mushroom_normal
    bool any = false; if (!(r.next_float() < 1.0f / 256.0f)) return any; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(MOTION_BLOCKING, p.x, p.z); if (p.y <= l.low) return any; if (!has_feature(l.biome(p), f)) return any; { Pos o = p; for (int n890 = 96; n890 > 0; n890--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 4); p.z += minus(r, 8); if (!((block_in(2, l.block(p)) && (p.y < l.top(MOTION_BLOCKING, p.x, p.z) || block_in(25, l.block(off(p, 0, -1, 0))))))) continue; any |= part_208(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_403(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // red_mushroom_normal
    bool any = false; if (!(r.next_float() < 1.0f / 512.0f)) return any; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(MOTION_BLOCKING, p.x, p.z); if (p.y <= l.low) return any; if (!has_feature(l.biome(p), f)) return any; { Pos o = p; for (int n897 = 96; n897 > 0; n897--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 4); p.z += minus(r, 8); if (!((block_in(2, l.block(p)) && (p.y < l.top(MOTION_BLOCKING, p.x, p.z) || block_in(25, l.block(off(p, 0, -1, 0))))))) continue; any |= part_390(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_404(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // sugar_cane
    ColumnLayer c[] = {{number(-1033, r), 9028}}; return place_block_column(l, r, p, c, 1, 1, 4, false);
}
MCCUDA_HD_FN bool part_405(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // patch_sugar_cane_desert
    bool any = false; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(MOTION_BLOCKING, p.x, p.z); if (p.y <= l.low) return any; if (!has_feature(l.biome(p), f)) return any; { Pos o = p; for (int n903 = 20; n903 > 0; n903--) { Pos p = o; p.x += minus(r, 5); p.y += minus(r, 1); p.z += minus(r, 5); if (!((block_in(2, l.block(p)) && can_survive(l, 9028, p) && (l.is(off(p, 1, -1, 0), IS_WATER) || l.is(off(p, -1, -1, 0), IS_WATER) || l.is(off(p, 0, -1, 1), IS_WATER) || l.is(off(p, 0, -1, -1), IS_WATER))))) continue; any |= part_404(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_406(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // patch_sugar_cane_badlands
    bool any = false; if (!(r.next_float() < 1.0f / 5.0f)) return any; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(MOTION_BLOCKING, p.x, p.z); if (p.y <= l.low) return any; if (!has_feature(l.biome(p), f)) return any; { Pos o = p; for (int n910 = 20; n910 > 0; n910--) { Pos p = o; p.x += minus(r, 5); p.y += minus(r, 1); p.z += minus(r, 5); if (!((block_in(2, l.block(p)) && can_survive(l, 9028, p) && (l.is(off(p, 1, -1, 0), IS_WATER) || l.is(off(p, -1, -1, 0), IS_WATER) || l.is(off(p, 0, -1, 1), IS_WATER) || l.is(off(p, 0, -1, -1), IS_WATER))))) continue; any |= part_404(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_407(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // leaf_litter
    return place_simple_block(l, r, p, -7);
}
MCCUDA_HD_FN bool part_408(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // patch_leaf_litter
    bool any = false; { Pos o = p; for (int n913 = 2; n913 > 0; n913--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(WORLD_SURFACE_WG, p.x, p.z); if (p.y <= l.low) continue; if (!has_feature(l.biome(p), f)) continue; { Pos o = p; for (int n917 = 32; n917 > 0; n917--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 4); p.z += minus(r, 8); if (!((block_in(2, l.block(p)) && l.block(off(p, 0, -1, 0)) == 8))) continue; any |= part_407(l, r, f, p); } }} }return any;
}
MCCUDA_HD_FN bool part_409(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // patch_sugar_cane_swamp
    bool any = false; if (!(r.next_float() < 1.0f / 3.0f)) return any; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(MOTION_BLOCKING, p.x, p.z); if (p.y <= l.low) return any; if (!has_feature(l.biome(p), f)) return any; { Pos o = p; for (int n924 = 20; n924 > 0; n924--) { Pos p = o; p.x += minus(r, 5); p.y += minus(r, 1); p.z += minus(r, 5); if (!((block_in(2, l.block(p)) && can_survive(l, 9028, p) && (l.is(off(p, 1, -1, 0), IS_WATER) || l.is(off(p, -1, -1, 0), IS_WATER) || l.is(off(p, 0, -1, 1), IS_WATER) || l.is(off(p, 0, -1, -1), IS_WATER))))) continue; any |= part_404(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_410(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // mushroom_island_vegetation
    return r.next_boolean() ? part_241(l, r, f, p) : part_240(l, r, f, p);
}
MCCUDA_HD_FN bool part_411(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // mushroom_island_vegetation
    bool any = false; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(MOTION_BLOCKING, p.x, p.z); if (p.y <= l.low) return any; if (!has_feature(l.biome(p), f)) return any; any |= part_410(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_412(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // brown_mushroom_taiga
    bool any = false; if (!(r.next_float() < 1.0f / 4.0f)) return any; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(MOTION_BLOCKING, p.x, p.z); if (p.y <= l.low) return any; if (!has_feature(l.biome(p), f)) return any; { Pos o = p; for (int n934 = 96; n934 > 0; n934--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 4); p.z += minus(r, 8); if (!((block_in(2, l.block(p)) && (p.y < l.top(MOTION_BLOCKING, p.x, p.z) || block_in(25, l.block(off(p, 0, -1, 0))))))) continue; any |= part_208(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_413(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // red_mushroom_taiga
    bool any = false; if (!(r.next_float() < 1.0f / 256.0f)) return any; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(MOTION_BLOCKING, p.x, p.z); if (p.y <= l.low) return any; if (!has_feature(l.biome(p), f)) return any; { Pos o = p; for (int n941 = 96; n941 > 0; n941--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 4); p.z += minus(r, 8); if (!((block_in(2, l.block(p)) && (p.y < l.top(MOTION_BLOCKING, p.x, p.z) || block_in(25, l.block(off(p, 0, -1, 0))))))) continue; any |= part_390(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_414(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // pumpkin
    return place_simple_block(l, r, p, 10479);
}
MCCUDA_HD_FN bool part_415(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // patch_pumpkin
    bool any = false; if (!(r.next_float() < 1.0f / 300.0f)) return any; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(MOTION_BLOCKING, p.x, p.z); if (p.y <= l.low) return any; if (!has_feature(l.biome(p), f)) return any; { Pos o = p; for (int n948 = 96; n948 > 0; n948--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 4); p.z += minus(r, 8); if (!((block_in(2, l.block(p)) && l.block(off(p, 0, -1, 0)) == 8))) continue; any |= part_414(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_416(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // cactus
    ColumnLayer c[] = {{number(-1034, r), 9010}, {number(-1035, r), 9026}}; return place_block_column(l, r, p, c, 2, 1, 4, false);
}
MCCUDA_HD_FN bool part_417(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // patch_cactus_desert
    bool any = false; if (!(r.next_float() < 1.0f / 6.0f)) return any; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(MOTION_BLOCKING, p.x, p.z); if (p.y <= l.low) return any; if (!has_feature(l.biome(p), f)) return any; { Pos o = p; for (int n955 = 10; n955 > 0; n955--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 4); p.z += minus(r, 8); if (!((block_in(2, l.block(p)) && can_survive(l, 9010, p)))) continue; any |= part_416(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_418(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // patch_cactus_decorated
    bool any = false; if (!(r.next_float() < 1.0f / 13.0f)) return any; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(MOTION_BLOCKING, p.x, p.z); if (p.y <= l.low) return any; if (!has_feature(l.biome(p), f)) return any; { Pos o = p; for (int n962 = 10; n962 > 0; n962--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 4); p.z += minus(r, 8); if (!((block_in(2, l.block(p)) && can_survive(l, 9010, p)))) continue; any |= part_416(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_419(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // firefly_bush
    return place_simple_block(l, r, p, 37839);
}
MCCUDA_HD_FN bool part_420(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // patch_firefly_bush_swamp
    bool any = false; if (!(r.next_float() < 1.0f / 8.0f)) return any; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(MOTION_BLOCKING, p.x, p.z); if (p.y <= l.low) return any; if (!has_feature(l.biome(p), f)) return any; { Pos o = p; for (int n969 = 20; n969 > 0; n969--) { Pos p = o; p.x += minus(r, 5); p.y += minus(r, 4); p.z += minus(r, 5); if (!(block_in(2, l.block(p)))) continue; any |= part_419(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_421(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // patch_firefly_bush_near_water_swamp
    bool any = false; { Pos o = p; for (int n972 = 3; n972 > 0; n972--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(MOTION_BLOCKING, p.x, p.z); if (p.y <= l.low) continue; if (!has_feature(l.biome(p), f)) continue; if (!((block_in(2, l.block(p)) && can_survive(l, 37839, p) && (l.is(off(p, 1, -1, 0), IS_WATER) || l.is(off(p, -1, -1, 0), IS_WATER) || l.is(off(p, 0, -1, 1), IS_WATER) || l.is(off(p, 0, -1, -1), IS_WATER))))) continue; { Pos o = p; for (int n977 = 20; n977 > 0; n977--) { Pos p = o; p.x += minus(r, 5); p.y += minus(r, 4); p.z += minus(r, 5); if (!(block_in(2, l.block(p)))) continue; any |= part_419(l, r, f, p); } }} }return any;
}
MCCUDA_HD_FN bool part_422(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // simple_block
    return place_simple_block(l, r, p, 2372);
}
MCCUDA_HD_FN bool part_423(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {
    bool any = false; if (!(l.block(off(p, 0, 1, 0)) == 37)) return any; any |= part_422(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_424(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // simple_block
    return place_simple_block(l, r, p, 2370);
}
MCCUDA_HD_FN bool part_425(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // seagrass_mid
    int w = r.next_int(100); if (w < 60) return part_423(l, r, f, p); return part_424(l, r, f, p);
}
MCCUDA_HD_FN bool part_426(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // seagrass_swamp
    bool any = false; p.x += r.next_int(16); p.z += r.next_int(16); { Pos o = p; for (int n982 = 64; n982 > 0; n982--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 1); p.z += minus(r, 8); p.y = l.top(OCEAN_FLOOR, p.x, p.z); if (p.y <= l.low) continue; if (!(l.block(p) == 37)) continue; if (!has_feature(l.biome(p), f)) continue; any |= part_425(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_427(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // patch_sugar_cane
    bool any = false; if (!(r.next_float() < 1.0f / 6.0f)) return any; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(MOTION_BLOCKING, p.x, p.z); if (p.y <= l.low) return any; if (!has_feature(l.biome(p), f)) return any; { Pos o = p; for (int n991 = 20; n991 > 0; n991--) { Pos p = o; p.x += minus(r, 5); p.y += minus(r, 1); p.z += minus(r, 5); if (!((block_in(2, l.block(p)) && can_survive(l, 9028, p) && (l.is(off(p, 1, -1, 0), IS_WATER) || l.is(off(p, -1, -1, 0), IS_WATER) || l.is(off(p, 0, -1, 1), IS_WATER) || l.is(off(p, 0, -1, -1), IS_WATER))))) continue; any |= part_404(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_428(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // patch_firefly_bush_near_water
    bool any = false; { Pos o = p; for (int n994 = 2; n994 > 0; n994--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(MOTION_BLOCKING_NO_LEAVES, p.x, p.z); if (p.y <= l.low) continue; if (!has_feature(l.biome(p), f)) continue; if (!((block_in(2, l.block(p)) && can_survive(l, 37839, p) && (l.is(off(p, 1, -1, 0), IS_WATER) || l.is(off(p, -1, -1, 0), IS_WATER) || l.is(off(p, 0, -1, 1), IS_WATER) || l.is(off(p, 0, -1, -1), IS_WATER))))) continue; { Pos o = p; for (int n999 = 20; n999 > 0; n999--) { Pos p = o; p.x += minus(r, 5); p.y += minus(r, 4); p.z += minus(r, 5); if (!(block_in(2, l.block(p)))) continue; any |= part_419(l, r, f, p); } }} }return any;
}
MCCUDA_HD_FN bool part_429(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // seagrass_slightly_less_short
    int w = r.next_int(100); if (w < 40) return part_423(l, r, f, p); return part_424(l, r, f, p);
}
MCCUDA_HD_FN bool part_430(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // seagrass_river
    bool any = false; p.x += r.next_int(16); p.z += r.next_int(16); { Pos o = p; for (int n1003 = 48; n1003 > 0; n1003--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 1); p.z += minus(r, 8); p.y = l.top(OCEAN_FLOOR, p.x, p.z); if (p.y <= l.low) continue; if (!(l.block(p) == 37)) continue; if (!has_feature(l.biome(p), f)) continue; any |= part_429(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_431(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // vines
    bool any = false; { Pos o = p; for (int n1008 = 127; n1008 > 0; n1008--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, 64, 100); if (!has_feature(l.biome(p), f)) continue; any |= part_317(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_432(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // melon
    return place_simple_block(l, r, p, 10480);
}
MCCUDA_HD_FN bool part_433(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // patch_melon_sparse
    bool any = false; if (!(r.next_float() < 1.0f / 64.0f)) return any; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(MOTION_BLOCKING, p.x, p.z); if (p.y <= l.low) return any; if (!has_feature(l.biome(p), f)) return any; { Pos o = p; for (int n1016 = 64; n1016 > 0; n1016--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 4); p.z += minus(r, 8); if (!((l.is(p, IS_REPLACEABLE) && fluid_of(l.at(p)) == 0 && l.block(off(p, 0, -1, 0)) == 8))) continue; any |= part_432(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_434(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // patch_melon
    bool any = false; if (!(r.next_float() < 1.0f / 6.0f)) return any; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(MOTION_BLOCKING, p.x, p.z); if (p.y <= l.low) return any; if (!has_feature(l.biome(p), f)) return any; { Pos o = p; for (int n1023 = 64; n1023 > 0; n1023--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 4); p.z += minus(r, 8); if (!((l.is(p, IS_REPLACEABLE) && fluid_of(l.at(p)) == 0 && l.block(off(p, 0, -1, 0)) == 8))) continue; any |= part_432(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_435(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // berry_bush
    return place_simple_block(l, r, p, 25130);
}
MCCUDA_HD_FN bool part_436(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // patch_berry_common
    bool any = false; if (!(r.next_float() < 1.0f / 32.0f)) return any; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(WORLD_SURFACE_WG, p.x, p.z); if (p.y <= l.low) return any; if (!has_feature(l.biome(p), f)) return any; { Pos o = p; for (int n1030 = 96; n1030 > 0; n1030--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 4); p.z += minus(r, 8); if (!((block_in(2, l.block(p)) && l.block(off(p, 0, -1, 0)) == 8))) continue; any |= part_435(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_437(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // patch_berry_rare
    bool any = false; if (!(r.next_float() < 1.0f / 384.0f)) return any; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(WORLD_SURFACE_WG, p.x, p.z); if (p.y <= l.low) return any; if (!has_feature(l.biome(p), f)) return any; { Pos o = p; for (int n1037 = 96; n1037 > 0; n1037--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 4); p.z += minus(r, 8); if (!((block_in(2, l.block(p)) && l.block(off(p, 0, -1, 0)) == 8))) continue; any |= part_435(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_438(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // simple_block
    return place_simple_block(l, r, p, 19328);
}
MCCUDA_HD_FN bool part_439(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // simple_block
    return place_simple_block(l, r, p, -26);
}
MCCUDA_HD_FN bool part_440(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // sea_pickle
    return place_simple_block(l, r, p, -27);
}
MCCUDA_HD_FN bool part_441(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // no_op
    return true;
}
MCCUDA_HD_FN bool part_442(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // weighted_random_selector
    int w = r.next_int(80); if (w < 20) return part_439(l, r, f, p); if (w < 23) return part_440(l, r, f, p); return part_441(l, r, f, p);
}
MCCUDA_HD_FN bool part_443(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {
    bool any = false; p.y += 1; any |= part_442(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_444(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // simple_block
    return place_simple_block(l, r, p, -29);
}
MCCUDA_HD_FN bool part_445(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {
    bool any = false; if (!(r.next_float() < 0.2f)) return any; p.z += -1; if (!(l.block(p) == 37)) return any; any |= part_444(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_446(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // simple_block
    return place_simple_block(l, r, p, -30);
}
MCCUDA_HD_FN bool part_447(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {
    bool any = false; if (!(r.next_float() < 0.2f)) return any; p.x += 1; if (!(l.block(p) == 37)) return any; any |= part_446(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_448(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // simple_block
    return place_simple_block(l, r, p, -31);
}
MCCUDA_HD_FN bool part_449(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {
    bool any = false; if (!(r.next_float() < 0.2f)) return any; p.z += 1; if (!(l.block(p) == 37)) return any; any |= part_448(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_450(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // simple_block
    return place_simple_block(l, r, p, -32);
}
MCCUDA_HD_FN bool part_451(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {
    bool any = false; if (!(r.next_float() < 0.2f)) return any; p.x += -1; if (!(l.block(p) == 37)) return any; any |= part_450(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_452(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // coral/block_decoration
    bool any = false; any |= part_443(l, r, f, p); any |= part_445(l, r, f, p); any |= part_447(l, r, f, p); any |= part_449(l, r, f, p); any |= part_451(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_453(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // coral/tube_block
    bool any = false; any |= part_438(l, r, f, p); any |= part_452(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_454(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {
    bool any = false; if (!(((l.block(p) == 37 || block_in(36, l.block(p))) && l.block(off(p, 0, 1, 0)) == 37))) return any; any |= part_453(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_455(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // coral_tree
    return place_coral_tree(r, p, [&](Pos p) { return part_454(l, r, f, p); });
}
MCCUDA_HD_FN bool part_456(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // coral_claw
    return place_coral_claw(r, p, [&](Pos p) { return part_454(l, r, f, p); });
}
MCCUDA_HD_FN bool part_457(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {
    bool any = false; p.y += r.between(-3, -1); { Pos o = p; int high = r.between(4, 6), wide = r.between(4, 6), deep = r.between(4, 6); for (int x = 0; x < wide; x++) for (int y = 0; y < high; y++) for (int z = 0; z < deep; z++) { Pos p = o; bool fx = x == 0 || x == wide - 1, fy = y == 0 || y == high - 1, fz = z == 0 || z == deep - 1; if (!(false || ((!fx || !fy) && (!fz || !fy) && (!fx || !fz))) || !(false || fx || fy || fz)) continue; p = off(p, x, y, z); if (!(r.next_float() < 0.9f)) continue; if (!(((l.block(p) == 37 || block_in(36, l.block(p))) && l.block(off(p, 0, 1, 0)) == 37))) continue; any |= part_453(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_458(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // simple_block
    return place_simple_block(l, r, p, 19329);
}
MCCUDA_HD_FN bool part_459(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // coral/brain_block
    bool any = false; any |= part_458(l, r, f, p); any |= part_452(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_460(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {
    bool any = false; if (!(((l.block(p) == 37 || block_in(36, l.block(p))) && l.block(off(p, 0, 1, 0)) == 37))) return any; any |= part_459(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_461(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // coral_tree
    return place_coral_tree(r, p, [&](Pos p) { return part_460(l, r, f, p); });
}
MCCUDA_HD_FN bool part_462(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // coral_claw
    return place_coral_claw(r, p, [&](Pos p) { return part_460(l, r, f, p); });
}
MCCUDA_HD_FN bool part_463(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {
    bool any = false; p.y += r.between(-3, -1); { Pos o = p; int high = r.between(4, 6), wide = r.between(4, 6), deep = r.between(4, 6); for (int x = 0; x < wide; x++) for (int y = 0; y < high; y++) for (int z = 0; z < deep; z++) { Pos p = o; bool fx = x == 0 || x == wide - 1, fy = y == 0 || y == high - 1, fz = z == 0 || z == deep - 1; if (!(false || ((!fx || !fy) && (!fz || !fy) && (!fx || !fz))) || !(false || fx || fy || fz)) continue; p = off(p, x, y, z); if (!(r.next_float() < 0.9f)) continue; if (!(((l.block(p) == 37 || block_in(36, l.block(p))) && l.block(off(p, 0, 1, 0)) == 37))) continue; any |= part_459(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_464(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // simple_block
    return place_simple_block(l, r, p, 19330);
}
MCCUDA_HD_FN bool part_465(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // coral/bubble_block
    bool any = false; any |= part_464(l, r, f, p); any |= part_452(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_466(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {
    bool any = false; if (!(((l.block(p) == 37 || block_in(36, l.block(p))) && l.block(off(p, 0, 1, 0)) == 37))) return any; any |= part_465(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_467(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // coral_tree
    return place_coral_tree(r, p, [&](Pos p) { return part_466(l, r, f, p); });
}
MCCUDA_HD_FN bool part_468(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // coral_claw
    return place_coral_claw(r, p, [&](Pos p) { return part_466(l, r, f, p); });
}
MCCUDA_HD_FN bool part_469(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {
    bool any = false; p.y += r.between(-3, -1); { Pos o = p; int high = r.between(4, 6), wide = r.between(4, 6), deep = r.between(4, 6); for (int x = 0; x < wide; x++) for (int y = 0; y < high; y++) for (int z = 0; z < deep; z++) { Pos p = o; bool fx = x == 0 || x == wide - 1, fy = y == 0 || y == high - 1, fz = z == 0 || z == deep - 1; if (!(false || ((!fx || !fy) && (!fz || !fy) && (!fx || !fz))) || !(false || fx || fy || fz)) continue; p = off(p, x, y, z); if (!(r.next_float() < 0.9f)) continue; if (!(((l.block(p) == 37 || block_in(36, l.block(p))) && l.block(off(p, 0, 1, 0)) == 37))) continue; any |= part_465(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_470(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // simple_block
    return place_simple_block(l, r, p, 19331);
}
MCCUDA_HD_FN bool part_471(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // coral/fire_block
    bool any = false; any |= part_470(l, r, f, p); any |= part_452(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_472(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {
    bool any = false; if (!(((l.block(p) == 37 || block_in(36, l.block(p))) && l.block(off(p, 0, 1, 0)) == 37))) return any; any |= part_471(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_473(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // coral_tree
    return place_coral_tree(r, p, [&](Pos p) { return part_472(l, r, f, p); });
}
MCCUDA_HD_FN bool part_474(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // coral_claw
    return place_coral_claw(r, p, [&](Pos p) { return part_472(l, r, f, p); });
}
MCCUDA_HD_FN bool part_475(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {
    bool any = false; p.y += r.between(-3, -1); { Pos o = p; int high = r.between(4, 6), wide = r.between(4, 6), deep = r.between(4, 6); for (int x = 0; x < wide; x++) for (int y = 0; y < high; y++) for (int z = 0; z < deep; z++) { Pos p = o; bool fx = x == 0 || x == wide - 1, fy = y == 0 || y == high - 1, fz = z == 0 || z == deep - 1; if (!(false || ((!fx || !fy) && (!fz || !fy) && (!fx || !fz))) || !(false || fx || fy || fz)) continue; p = off(p, x, y, z); if (!(r.next_float() < 0.9f)) continue; if (!(((l.block(p) == 37 || block_in(36, l.block(p))) && l.block(off(p, 0, 1, 0)) == 37))) continue; any |= part_471(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_476(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // simple_block
    return place_simple_block(l, r, p, 19332);
}
MCCUDA_HD_FN bool part_477(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // coral/horn_block
    bool any = false; any |= part_476(l, r, f, p); any |= part_452(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_478(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {
    bool any = false; if (!(((l.block(p) == 37 || block_in(36, l.block(p))) && l.block(off(p, 0, 1, 0)) == 37))) return any; any |= part_477(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_479(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // coral_tree
    return place_coral_tree(r, p, [&](Pos p) { return part_478(l, r, f, p); });
}
MCCUDA_HD_FN bool part_480(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // coral_claw
    return place_coral_claw(r, p, [&](Pos p) { return part_478(l, r, f, p); });
}
MCCUDA_HD_FN bool part_481(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {
    bool any = false; p.y += r.between(-3, -1); { Pos o = p; int high = r.between(4, 6), wide = r.between(4, 6), deep = r.between(4, 6); for (int x = 0; x < wide; x++) for (int y = 0; y < high; y++) for (int z = 0; z < deep; z++) { Pos p = o; bool fx = x == 0 || x == wide - 1, fy = y == 0 || y == high - 1, fz = z == 0 || z == deep - 1; if (!(false || ((!fx || !fy) && (!fz || !fy) && (!fx || !fz))) || !(false || fx || fy || fz)) continue; p = off(p, x, y, z); if (!(r.next_float() < 0.9f)) continue; if (!(((l.block(p) == 37 || block_in(36, l.block(p))) && l.block(off(p, 0, 1, 0)) == 37))) continue; any |= part_477(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_482(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // warm_ocean_vegetation
    switch (r.next_int(15)) { case 0: return part_455(l, r, f, p); case 1: return part_456(l, r, f, p); case 2: return part_457(l, r, f, p); case 3: return part_461(l, r, f, p); case 4: return part_462(l, r, f, p); case 5: return part_463(l, r, f, p); case 6: return part_467(l, r, f, p); case 7: return part_468(l, r, f, p); case 8: return part_469(l, r, f, p); case 9: return part_473(l, r, f, p); case 10: return part_474(l, r, f, p); case 11: return part_475(l, r, f, p); case 12: return part_479(l, r, f, p); case 13: return part_480(l, r, f, p); case 14: return part_481(l, r, f, p); } return false;
}
MCCUDA_HD_FN bool part_483(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // warm_ocean_vegetation
    bool any = false; { Pos o = p; for (int n1078 = ceil_i((l.t->patches.simplex2d(o.x / 400.0, o.z / 400.0) + 0.0) * 20); n1078 > 0; n1078--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(OCEAN_FLOOR_WG, p.x, p.z); if (p.y <= l.low) continue; if (!has_feature(l.biome(p), f)) continue; any |= part_482(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_484(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // seagrass_short
    int w = r.next_int(100); if (w < 30) return part_423(l, r, f, p); return part_424(l, r, f, p);
}
MCCUDA_HD_FN bool part_485(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // seagrass_warm
    bool any = false; p.x += r.next_int(16); p.z += r.next_int(16); { Pos o = p; for (int n1083 = 80; n1083 > 0; n1083--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 1); p.z += minus(r, 8); p.y = l.top(OCEAN_FLOOR, p.x, p.z); if (p.y <= l.low) continue; if (!(l.block(p) == 37)) continue; if (!has_feature(l.biome(p), f)) continue; any |= part_484(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_486(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // sea_pickle
    bool any = false; if (!(r.next_float() < 1.0f / 16.0f)) return any; p.x += r.next_int(16); p.z += r.next_int(16); { Pos o = p; for (int n1090 = 20; n1090 > 0; n1090--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 1); p.z += minus(r, 8); p.y = l.top(OCEAN_FLOOR, p.x, p.z); if (p.y <= l.low) continue; if (!(l.block(p) == 37)) continue; if (!has_feature(l.biome(p), f)) continue; any |= part_440(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_487(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // seagrass_tall
    int w = r.next_int(100); if (w < 80) return part_423(l, r, f, p); return part_424(l, r, f, p);
}
MCCUDA_HD_FN bool part_488(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // seagrass_deep_warm
    bool any = false; p.x += r.next_int(16); p.z += r.next_int(16); { Pos o = p; for (int n1096 = 80; n1096 > 0; n1096--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 1); p.z += minus(r, 8); p.y = l.top(OCEAN_FLOOR, p.x, p.z); if (p.y <= l.low) continue; if (!(l.block(p) == 37)) continue; if (!has_feature(l.biome(p), f)) continue; any |= part_487(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_489(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // kelp
    ColumnLayer c[] = {{number(-1036, r), 19274}, {number(1, r), -33}}; return place_block_column(l, r, p, c, 2, 1, 23, true);
}
MCCUDA_HD_FN bool part_490(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // kelp_warm
    bool any = false; { Pos o = p; for (int n1101 = ceil_i((l.t->patches.simplex2d(o.x / 80.0, o.z / 80.0) + 0.0) * 80); n1101 > 0; n1101--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(OCEAN_FLOOR, p.x, p.z); if (p.y <= l.low) continue; if (!((l.block(p) == 37 && l.block(off(p, 0, 1, 0)) == 37 && sturdy(l, off(p, 0, -1, 0), 1) && !(l.block(off(p, 0, -1, 0)) == 739)))) continue; if (!has_feature(l.biome(p), f)) continue; any |= part_489(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_491(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // seagrass_normal
    bool any = false; p.x += r.next_int(16); p.z += r.next_int(16); { Pos o = p; for (int n1107 = 48; n1107 > 0; n1107--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 1); p.z += minus(r, 8); p.y = l.top(OCEAN_FLOOR, p.x, p.z); if (p.y <= l.low) continue; if (!(l.block(p) == 37)) continue; if (!has_feature(l.biome(p), f)) continue; any |= part_484(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_492(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // seagrass_deep
    bool any = false; p.x += r.next_int(16); p.z += r.next_int(16); { Pos o = p; for (int n1113 = 48; n1113 > 0; n1113--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 1); p.z += minus(r, 8); p.y = l.top(OCEAN_FLOOR, p.x, p.z); if (p.y <= l.low) continue; if (!(l.block(p) == 37)) continue; if (!has_feature(l.biome(p), f)) continue; any |= part_487(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_493(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // seagrass_cold
    bool any = false; p.x += r.next_int(16); p.z += r.next_int(16); { Pos o = p; for (int n1119 = 32; n1119 > 0; n1119--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 1); p.z += minus(r, 8); p.y = l.top(OCEAN_FLOOR, p.x, p.z); if (p.y <= l.low) continue; if (!(l.block(p) == 37)) continue; if (!has_feature(l.biome(p), f)) continue; any |= part_484(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_494(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // seagrass_deep_cold
    bool any = false; p.x += r.next_int(16); p.z += r.next_int(16); { Pos o = p; for (int n1125 = 40; n1125 > 0; n1125--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 1); p.z += minus(r, 8); p.y = l.top(OCEAN_FLOOR, p.x, p.z); if (p.y <= l.low) continue; if (!(l.block(p) == 37)) continue; if (!has_feature(l.biome(p), f)) continue; any |= part_487(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_495(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // kelp_cold
    bool any = false; { Pos o = p; for (int n1130 = ceil_i((l.t->patches.simplex2d(o.x / 80.0, o.z / 80.0) + 0.0) * 120); n1130 > 0; n1130--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(OCEAN_FLOOR, p.x, p.z); if (p.y <= l.low) continue; if (!((l.block(p) == 37 && l.block(off(p, 0, 1, 0)) == 37 && sturdy(l, off(p, 0, -1, 0), 1) && !(l.block(off(p, 0, -1, 0)) == 739)))) continue; if (!has_feature(l.biome(p), f)) continue; any |= part_489(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_496(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // freeze_top_layer
    return place_freeze_top_layer(l, p);
}
MCCUDA_HD_FN bool part_497(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // freeze_top_layer
    bool any = false; if (!has_feature(l.biome(p), f)) return any; any |= part_496(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_498(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // projected_random_patchy_square
    return place_projected_random_patchy_square(l, r, p, -34, 4, 3, 3);
}
MCCUDA_HD_FN bool part_499(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {
    bool any = false; p.y += -1; any |= part_498(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_500(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // simple_block
    return place_simple_block(l, r, p, 9084);
}
MCCUDA_HD_FN bool part_501(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {
    bool any = false; if (!(r.next_float() < 1.0f / 2.0f)) return any; p.x += 1; any |= part_500(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_502(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {
    bool any = false; if (!(r.next_float() < 1.0f / 2.0f)) return any; p.x += -1; any |= part_500(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_503(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {
    bool any = false; if (!(r.next_float() < 1.0f / 2.0f)) return any; p.z += 1; any |= part_500(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_504(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {
    bool any = false; if (!(r.next_float() < 1.0f / 2.0f)) return any; p.z += -1; any |= part_500(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_505(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // overlay
    bool any = false; any |= part_499(l, r, f, p); any |= part_501(l, r, f, p); any |= part_502(l, r, f, p); any |= part_503(l, r, f, p); any |= part_504(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_506(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // single_block_pillar
    return place_single_block_pillar(l, r, p, 9084, 4, 0, 1.0f, [&](Pos p) { part_505(l, r, f, p); });
}
MCCUDA_HD_FN bool part_507(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // single_block_pillar
    return place_single_block_pillar(l, r, p, 9084, 4, 0, 0.9f, [&](Pos p) {  });
}
MCCUDA_HD_FN bool part_508(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {
    bool any = false; p.x += 1; any |= part_507(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_509(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {
    bool any = false; p.x += -1; any |= part_507(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_510(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {
    bool any = false; p.z += 1; any |= part_507(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_511(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {
    bool any = false; p.z += -1; any |= part_507(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_512(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // basalt_pillar
    bool any = false; any |= part_506(l, r, f, p); any |= part_508(l, r, f, p); any |= part_509(l, r, f, p); any |= part_510(l, r, f, p); any |= part_511(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_513(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // basalt_pillar
    bool any = false; { Pos o = p; for (int n1149 = 10; n1149 > 0; n1149--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 0), (l.low + l.height - 1 - 0)); if (!((block_in(2, l.block(p)) && !(block_in(2, l.block(off(p, 0, 1, 0))))))) continue; if (!has_feature(l.biome(p), f)) continue; any |= part_512(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_514(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // delta
    return place_delta_feature(l, r, p, 105, 17655, -1024, -1016);
}
MCCUDA_HD_FN bool part_515(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // delta
    bool any = false; { Pos o = p; for (int n1154 = 0, all = spots_on_layers(l, r, o, 40); n1154 < all; n1154++) { Pos p = o; p = l.work->spots[n1154]; if (!has_feature(l.biome(p), f)) continue; any |= part_514(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_516(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // stepped_column_cluster
    return place_stepped_column_cluster(l, r, p, Columns{9084, 24, 25, 37, 5, 50, 1, -1008});
}
MCCUDA_HD_FN bool part_517(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // stepped_column_cluster
    return place_stepped_column_cluster(l, r, p, Columns{9084, 24, 25, 37, 8, 15, 1, -1008});
}
MCCUDA_HD_FN bool part_518(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // small_basalt_columns
    int w = r.next_int(10); if (w < 9) return part_516(l, r, f, p); return part_517(l, r, f, p);
}
MCCUDA_HD_FN bool part_519(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // small_basalt_columns
    bool any = false; { Pos o = p; for (int n1156 = 0, all = spots_on_layers(l, r, o, 4); n1156 < all; n1156++) { Pos p = o; p = l.work->spots[n1156]; if (!has_feature(l.biome(p), f)) continue; any |= part_518(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_520(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // stepped_column_cluster
    return place_stepped_column_cluster(l, r, p, Columns{9084, 24, 25, 37, 5, 50, -1003, -1038});
}
MCCUDA_HD_FN bool part_521(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // stepped_column_cluster
    return place_stepped_column_cluster(l, r, p, Columns{9084, 24, 25, 37, 8, 15, -1003, -1038});
}
MCCUDA_HD_FN bool part_522(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // large_basalt_columns
    int w = r.next_int(10); if (w < 9) return part_520(l, r, f, p); return part_521(l, r, f, p);
}
MCCUDA_HD_FN bool part_523(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // large_basalt_columns
    bool any = false; { Pos o = p; for (int n1158 = 0, all = spots_on_layers(l, r, o, 2); n1158 < all; n1158++) { Pos p = o; p = l.work->spots[n1158]; if (!has_feature(l.biome(p), f)) continue; any |= part_522(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_524(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // basalt_blobs
    return place_netherrack_replace_blobs(l, r, p, 338, 9084, -1024);
}
MCCUDA_HD_FN bool part_525(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // basalt_blobs
    bool any = false; { Pos o = p; for (int n1160 = 75; n1160 > 0; n1160--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 0), (l.low + l.height - 1 - 0)); if (!has_feature(l.biome(p), f)) continue; any |= part_524(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_526(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // blackstone_blobs
    return place_netherrack_replace_blobs(l, r, p, 338, 26017, -1024);
}
MCCUDA_HD_FN bool part_527(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // blackstone_blobs
    bool any = false; { Pos o = p; for (int n1164 = 25; n1164 > 0; n1164--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 0), (l.low + l.height - 1 - 0)); if (!has_feature(l.biome(p), f)) continue; any |= part_526(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_528(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // spring_lava_nether
    return place_spring_feature(l, p, 105, true, 4, 1, 38);
}
MCCUDA_HD_FN bool part_529(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // spring_delta
    bool any = false; { Pos o = p; for (int n1168 = 16; n1168 > 0; n1168--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 4), (l.low + l.height - 1 - 4)); if (!has_feature(l.biome(p), f)) continue; any |= part_528(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_530(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // spring_nether_open
    return place_spring_feature(l, p, 105, false, 4, 1, 39);
}
MCCUDA_HD_FN bool part_531(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // spring_open
    bool any = false; { Pos o = p; for (int n1172 = 8; n1172 > 0; n1172--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 4), (l.low + l.height - 1 - 4)); if (!has_feature(l.biome(p), f)) continue; any |= part_530(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_532(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // patch_fire
    return place_simple_block(l, r, p, 4962);
}
MCCUDA_HD_FN bool part_533(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // patch_fire
    bool any = false; { Pos o = p; for (int n1176 = r.between(0, 5); n1176 > 0; n1176--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 4), (l.low + l.height - 1 - 4)); if (!has_feature(l.biome(p), f)) continue; { Pos o = p; for (int n1180 = 96; n1180 > 0; n1180--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 4); p.z += minus(r, 8); if (!((block_in(2, l.block(p)) && l.block(off(p, 0, -1, 0)) == 338))) continue; any |= part_532(l, r, f, p); } }} }return any;
}
MCCUDA_HD_FN bool part_534(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // patch_soul_fire
    return place_simple_block(l, r, p, 5443);
}
MCCUDA_HD_FN bool part_535(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // patch_soul_fire
    bool any = false; { Pos o = p; for (int n1183 = r.between(0, 5); n1183 > 0; n1183--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 4), (l.low + l.height - 1 - 4)); if (!has_feature(l.biome(p), f)) continue; { Pos o = p; for (int n1187 = 96; n1187 > 0; n1187--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 4); p.z += minus(r, 8); if (!((block_in(2, l.block(p)) && l.block(off(p, 0, -1, 0)) == 340))) continue; any |= part_534(l, r, f, p); } }} }return any;
}
MCCUDA_HD_FN bool part_536(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // glowstone_extra
    return place_random_neighbor_spread(l, r, p, 9099, 40, 4, [&]() { return 1500; }, [&]() { return minus(r, 8); }, [&]() { return r.between(-11, 0); });
}
MCCUDA_HD_FN bool part_537(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // glowstone_extra
    bool any = false; { Pos o = p; for (int n1190 = (0 + r.next_int(r.next_int(10) + 1)); n1190 > 0; n1190--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 4), (l.low + l.height - 1 - 4)); if (!((block_in(2, l.block(p)) && block_in(41, l.block(off(p, 0, 1, 0)))))) continue; if (!has_feature(l.biome(p), f)) continue; any |= part_536(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_538(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // glowstone
    bool any = false; { Pos o = p; for (int n1195 = 10; n1195 > 0; n1195--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 0), (l.low + l.height - 1 - 0)); if (!((block_in(2, l.block(p)) && block_in(41, l.block(off(p, 0, 1, 0)))))) continue; if (!has_feature(l.biome(p), f)) continue; any |= part_536(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_539(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // crimson_roots
    return place_simple_block(l, r, p, 25217);
}
MCCUDA_HD_FN bool part_540(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // patch_crimson_roots
    bool any = false; p.y = height_uniform(r, (l.low + 0), (l.low + l.height - 1 - 0)); if (!has_feature(l.biome(p), f)) return any; { Pos o = p; for (int n1202 = 96; n1202 > 0; n1202--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 4); p.z += minus(r, 8); if (!(block_in(2, l.block(p)))) continue; any |= part_539(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_541(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // brown_mushroom_nether
    bool any = false; if (!(r.next_float() < 1.0f / 2.0f)) return any; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 0), (l.low + l.height - 1 - 0)); if (!has_feature(l.biome(p), f)) return any; { Pos o = p; for (int n1209 = 96; n1209 > 0; n1209--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 4); p.z += minus(r, 8); if (!(block_in(2, l.block(p)))) continue; any |= part_208(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_542(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // red_mushroom_nether
    bool any = false; if (!(r.next_float() < 1.0f / 2.0f)) return any; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 0), (l.low + l.height - 1 - 0)); if (!has_feature(l.biome(p), f)) return any; { Pos o = p; for (int n1216 = 96; n1216 > 0; n1216--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 4); p.z += minus(r, 8); if (!(block_in(2, l.block(p)))) continue; any |= part_390(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_543(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_magma
    return place_ore(l, r, p, 20, 33, 0.0f);
}
MCCUDA_HD_FN bool part_544(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_magma
    bool any = false; { Pos o = p; for (int n1219 = 4; n1219 > 0; n1219--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, 27, 36); if (!has_feature(l.biome(p), f)) continue; any |= part_543(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_545(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // spring_nether_closed
    return place_spring_feature(l, p, 105, false, 5, 0, 39);
}
MCCUDA_HD_FN bool part_546(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // spring_closed_double
    bool any = false; { Pos o = p; for (int n1223 = 32; n1223 > 0; n1223--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 10), (l.low + l.height - 1 - 10)); if (!has_feature(l.biome(p), f)) continue; any |= part_545(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_547(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_nether_gold
    return place_ore(l, r, p, 21, 10, 0.0f);
}
MCCUDA_HD_FN bool part_548(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_gold_deltas
    bool any = false; { Pos o = p; for (int n1227 = 20; n1227 > 0; n1227--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 10), (l.low + l.height - 1 - 10)); if (!has_feature(l.biome(p), f)) continue; any |= part_547(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_549(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_quartz
    return place_ore(l, r, p, 22, 14, 0.0f);
}
MCCUDA_HD_FN bool part_550(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_quartz_deltas
    bool any = false; { Pos o = p; for (int n1231 = 32; n1231 > 0; n1231--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 10), (l.low + l.height - 1 - 10)); if (!has_feature(l.biome(p), f)) continue; any |= part_549(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_551(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // spring_closed
    bool any = false; { Pos o = p; for (int n1235 = 16; n1235 > 0; n1235--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 10), (l.low + l.height - 1 - 10)); if (!has_feature(l.biome(p), f)) continue; any |= part_545(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_552(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_soul_sand
    return place_ore(l, r, p, 23, 12, 0.0f);
}
MCCUDA_HD_FN bool part_553(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_soul_sand
    bool any = false; { Pos o = p; for (int n1239 = 12; n1239 > 0; n1239--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 0), 31); if (!has_feature(l.biome(p), f)) continue; any |= part_552(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_554(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_gravel_nether
    return place_ore(l, r, p, 24, 33, 0.0f);
}
MCCUDA_HD_FN bool part_555(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_gravel_nether
    bool any = false; { Pos o = p; for (int n1243 = 2; n1243 > 0; n1243--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, 5, 41); if (!has_feature(l.biome(p), f)) continue; any |= part_554(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_556(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_blackstone
    return place_ore(l, r, p, 25, 33, 0.0f);
}
MCCUDA_HD_FN bool part_557(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_blackstone
    bool any = false; { Pos o = p; for (int n1247 = 2; n1247 > 0; n1247--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, 5, 31); if (!has_feature(l.biome(p), f)) continue; any |= part_556(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_558(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_gold_nether
    bool any = false; { Pos o = p; for (int n1251 = 10; n1251 > 0; n1251--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 10), (l.low + l.height - 1 - 10)); if (!has_feature(l.biome(p), f)) continue; any |= part_547(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_559(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_quartz_nether
    bool any = false; { Pos o = p; for (int n1255 = 16; n1255 > 0; n1255--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 10), (l.low + l.height - 1 - 10)); if (!has_feature(l.biome(p), f)) continue; any |= part_549(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_560(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_ancient_debris_large
    return place_scattered_ore(l, r, p, 26, 3, 1.0f);
}
MCCUDA_HD_FN bool part_561(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_ancient_debris_large
    bool any = false; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_trapezoid(r, 8, 24, 0); if (!has_feature(l.biome(p), f)) return any; any |= part_560(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_562(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_ancient_debris_small
    return place_scattered_ore(l, r, p, 26, 2, 1.0f);
}
MCCUDA_HD_FN bool part_563(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_debris_small
    bool any = false; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 8), (l.low + l.height - 1 - 8)); if (!has_feature(l.biome(p), f)) return any; any |= part_562(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_564(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // warped_fungus
    return place_huge_fungus(l, r, p, 966, 25132, 25145, 25162, 26, 128);
}
MCCUDA_HD_FN bool part_565(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // warped_fungi
    bool any = false; { Pos o = p; for (int n1265 = 0, all = spots_on_layers(l, r, o, 8); n1265 < all; n1265++) { Pos p = o; p = l.work->spots[n1265]; if (!has_feature(l.biome(p), f)) continue; any |= part_564(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_566(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // warped_forest_vegetation
    return place_simple_block(l, r, p, -35);
}
MCCUDA_HD_FN bool part_567(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // warped_forest_vegetation
    bool any = false; { Pos o = p; for (int n1267 = 0, all = spots_on_layers(l, r, o, 5); n1267 < all; n1267++) { Pos p = o; p = l.work->spots[n1267]; if (!has_feature(l.biome(p), f)) continue; if (!(block_in(43, l.block(off(p, 0, -1, 0))))) continue; { Pos o = p; for (int n1270 = 64; n1270 > 0; n1270--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 4); p.z += minus(r, 8); if (!(block_in(2, l.block(p)))) continue; any |= part_566(l, r, f, p); } }} }return any;
}
MCCUDA_HD_FN bool part_568(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // nether_sprouts
    return place_simple_block(l, r, p, 25147);
}
MCCUDA_HD_FN bool part_569(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // nether_sprouts
    bool any = false; { Pos o = p; for (int n1273 = 0, all = spots_on_layers(l, r, o, 4); n1273 < all; n1273++) { Pos p = o; p = l.work->spots[n1273]; if (!has_feature(l.biome(p), f)) continue; if (!(block_in(43, l.block(off(p, 0, -1, 0))))) continue; { Pos o = p; for (int n1276 = 64; n1276 > 0; n1276--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 4); p.z += minus(r, 8); if (!(block_in(2, l.block(p)))) continue; any |= part_568(l, r, f, p); } }} }return any;
}
MCCUDA_HD_FN bool part_570(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // twisting_vines
    ColumnLayer c[] = {{number(-1039, r), 25216}, {number(1, r), -36}}; return place_block_column(l, r, p, c, 2, 1, 4, true);
}
MCCUDA_HD_FN bool part_571(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // twisting_vines
    bool any = false; { Pos o = p; for (int n1279 = 10; n1279 > 0; n1279--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 0), (l.low + l.height - 1 - 0)); if (!has_feature(l.biome(p), f)) continue; if (!((block_in(2, l.block(p)) && block_in(44, l.block(off(p, 0, -1, 0)))))) continue; { Pos o = p; for (int n1284 = 64; n1284 > 0; n1284--) { Pos p = o; p.x += r.between(-8, 8); p.y += r.between(-4, 4); p.z += r.between(-8, 8); p.y += -1; if (!scan_for(l, p, 0, 32, 27, -1)) continue; p.y += 1; if (!((block_in(2, l.block(p)) && block_in(44, l.block(off(p, 0, -1, 0)))))) continue; any |= part_570(l, r, f, p); } }} }return any;
}
MCCUDA_HD_FN bool part_572(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // random_neighbor_spread
    return place_random_neighbor_spread(l, r, p, 17656, 45, 4, [&]() { return 200; }, [&]() { return minus(r, 6); }, [&]() { return (-4 + plus(r, 4, 1)); });
}
MCCUDA_HD_FN bool part_573(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // block_column
    ColumnLayer c[] = {{number(-1041, r), 25189}, {number(1, r), -37}}; return place_block_column(l, r, p, c, 2, 0, 4, true);
}
MCCUDA_HD_FN bool part_574(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {
    bool any = false; { Pos o = p; for (int n1290 = 100; n1290 > 0; n1290--) { Pos p = o; p.x += minus(r, 8); p.y += (-4 + plus(r, 4, 1)); p.z += minus(r, 8); if (!((block_in(2, l.block(p)) && block_in(45, l.block(off(p, 0, 1, 0)))))) continue; any |= part_573(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_575(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // weeping_vines
    bool any = false; any |= part_572(l, r, f, p); any |= part_574(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_576(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // weeping_vines
    bool any = false; { Pos o = p; for (int n1293 = 10; n1293 > 0; n1293--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 0), (l.low + l.height - 1 - 0)); if (!has_feature(l.biome(p), f)) continue; if (!((block_in(2, l.block(p)) && block_in(45, l.block(off(p, 0, 1, 0)))))) continue; any |= part_575(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_577(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // crimson_fungus
    return place_huge_fungus(l, r, p, 975, 25149, 17656, 25162, 26, 128);
}
MCCUDA_HD_FN bool part_578(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // crimson_fungi
    bool any = false; { Pos o = p; for (int n1298 = 0, all = spots_on_layers(l, r, o, 8); n1298 < all; n1298++) { Pos p = o; p = l.work->spots[n1298]; if (!has_feature(l.biome(p), f)) continue; any |= part_577(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_579(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // crimson_forest_vegetation
    return place_simple_block(l, r, p, -38);
}
MCCUDA_HD_FN bool part_580(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // crimson_forest_vegetation
    bool any = false; { Pos o = p; for (int n1300 = 0, all = spots_on_layers(l, r, o, 6); n1300 < all; n1300++) { Pos p = o; p = l.work->spots[n1300]; if (!has_feature(l.biome(p), f)) continue; if (!(block_in(43, l.block(off(p, 0, -1, 0))))) continue; { Pos o = p; for (int n1303 = 64; n1303 > 0; n1303--) { Pos p = o; p.x += minus(r, 8); p.y += minus(r, 4); p.z += minus(r, 8); if (!(block_in(2, l.block(p)))) continue; any |= part_579(l, r, f, p); } }} }return any;
}
MCCUDA_HD_FN bool part_581(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // end_island
    return place_end_island(l, r, p);
}
MCCUDA_HD_FN bool part_582(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // end_island_decorated
    bool any = false; if (!(r.next_float() < 1.0f / 14.0f)) return any; { Pos o = p; for (int n1307 = ([&]() -> int { int w = r.next_int(4); return w < 3 ? 1 : 2; }()); n1307 > 0; n1307--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, 55, 70); if (!has_feature(l.biome(p), f)) continue; any |= part_581(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_583(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // end_gateway_return
    return place_end_gateway(l, p);
}
MCCUDA_HD_FN bool part_584(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // end_gateway_return
    bool any = false; if (!(r.next_float() < 1.0f / 700.0f)) return any; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(MOTION_BLOCKING, p.x, p.z); if (p.y <= l.low) return any; p.y += r.between(3, 9); if (!has_feature(l.biome(p), f)) return any; any |= part_583(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_585(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // end_spike
    return place_end_spike(l, r, p);
}
MCCUDA_HD_FN bool part_586(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // end_spike
    bool any = false; if (!has_feature(l.biome(p), f)) return any; any |= part_585(l, r, f, p); return any;
}
MCCUDA_HD_FN bool part_587(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // chorus_plant
    return place_chorus_plant(l, r, p);
}
MCCUDA_HD_FN bool part_588(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // chorus_plant
    bool any = false; { Pos o = p; for (int n1317 = r.between(0, 4); n1317 > 0; n1317--) { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = l.top(MOTION_BLOCKING, p.x, p.z); if (p.y <= l.low) continue; if (!has_feature(l.biome(p), f)) continue; any |= part_587(l, r, f, p); } }return any;
}
MCCUDA_HD_FN bool part_589(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // end_platform
    return place_end_platform(l, p);
}
MCCUDA_HD_FN bool part_590(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // end_platform
    bool any = false; { Pos o = p; for (int n1321 = 0; n1321 < 1; n1321++) { Pos p = o; constexpr Pos at[] = {{100, 49, 0}}; if (at[n1321].x >> 4 != p.x >> 4 || at[n1321].z >> 4 != p.z >> 4) continue; p = at[n1321]; if (!has_feature(l.biome(p), f)) continue; any |= part_589(l, r, f, p); } }return any;
}

MCCUDA_HD_FN void run_feature(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {
    switch (f) {
    case 0: part_1(l, r, f, p); break;
    case 1: part_2(l, r, f, p); break;
    case 3: part_9(l, r, f, p); break;
    case 4: part_11(l, r, f, p); break;
    case 5: part_13(l, r, f, p); break;
    case 6: part_15(l, r, f, p); break;
    case 7: part_17(l, r, f, p); break;
    case 8: part_19(l, r, f, p); break;
    case 9: part_21(l, r, f, p); break;
    case 12: part_23(l, r, f, p); break;
    case 13: part_24(l, r, f, p); break;
    case 14: part_26(l, r, f, p); break;
    case 15: part_28(l, r, f, p); break;
    case 17: part_30(l, r, f, p); break;
    case 18: part_32(l, r, f, p); break;
    case 19: part_34(l, r, f, p); break;
    case 20: part_36(l, r, f, p); break;
    case 21: part_37(l, r, f, p); break;
    case 22: part_39(l, r, f, p); break;
    case 23: part_40(l, r, f, p); break;
    case 24: part_42(l, r, f, p); break;
    case 25: part_43(l, r, f, p); break;
    case 26: part_45(l, r, f, p); break;
    case 27: part_49(l, r, f, p); break;
    case 28: part_52(l, r, f, p); break;
    case 29: part_55(l, r, f, p); break;
    case 30: part_56(l, r, f, p); break;
    case 31: part_59(l, r, f, p); break;
    case 32: part_62(l, r, f, p); break;
    case 33: part_63(l, r, f, p); break;
    case 34: part_66(l, r, f, p); break;
    case 35: part_67(l, r, f, p); break;
    case 36: part_70(l, r, f, p); break;
    case 37: part_73(l, r, f, p); break;
    case 38: part_76(l, r, f, p); break;
    case 39: part_79(l, r, f, p); break;
    case 40: part_82(l, r, f, p); break;
    case 41: part_85(l, r, f, p); break;
    case 42: part_88(l, r, f, p); break;
    case 43: part_90(l, r, f, p); break;
    case 44: part_92(l, r, f, p); break;
    case 45: part_93(l, r, f, p); break;
    case 46: part_95(l, r, f, p); break;
    case 47: part_96(l, r, f, p); break;
    case 48: part_97(l, r, f, p); break;
    case 49: part_98(l, r, f, p); break;
    case 50: part_99(l, r, f, p); break;
    case 51: part_100(l, r, f, p); break;
    case 52: part_101(l, r, f, p); break;
    case 53: part_102(l, r, f, p); break;
    case 54: part_103(l, r, f, p); break;
    case 55: part_104(l, r, f, p); break;
    case 56: part_105(l, r, f, p); break;
    case 57: part_106(l, r, f, p); break;
    case 58: part_107(l, r, f, p); break;
    case 59: part_108(l, r, f, p); break;
    case 60: part_109(l, r, f, p); break;
    case 61: part_110(l, r, f, p); break;
    case 62: part_111(l, r, f, p); break;
    case 63: part_113(l, r, f, p); break;
    case 64: part_114(l, r, f, p); break;
    case 65: part_116(l, r, f, p); break;
    case 66: part_118(l, r, f, p); break;
    case 67: part_120(l, r, f, p); break;
    case 68: part_122(l, r, f, p); break;
    case 69: part_124(l, r, f, p); break;
    case 70: part_126(l, r, f, p); break;
    case 71: part_128(l, r, f, p); break;
    case 72: part_130(l, r, f, p); break;
    case 73: part_132(l, r, f, p); break;
    case 74: part_134(l, r, f, p); break;
    case 75: part_136(l, r, f, p); break;
    case 76: part_138(l, r, f, p); break;
    case 77: part_140(l, r, f, p); break;
    case 78: part_145(l, r, f, p); break;
    case 79: part_147(l, r, f, p); break;
    case 80: part_152(l, r, f, p); break;
    case 81: part_154(l, r, f, p); break;
    case 82: part_159(l, r, f, p); break;
    case 83: part_161(l, r, f, p); break;
    case 84: part_163(l, r, f, p); break;
    case 85: part_165(l, r, f, p); break;
    case 86: part_167(l, r, f, p); break;
    case 87: part_169(l, r, f, p); break;
    case 88: part_177(l, r, f, p); break;
    case 89: part_179(l, r, f, p); break;
    case 90: part_189(l, r, f, p); break;
    case 91: part_195(l, r, f, p); break;
    case 92: part_207(l, r, f, p); break;
    case 93: part_209(l, r, f, p); break;
    case 94: part_211(l, r, f, p); break;
    case 95: part_215(l, r, f, p); break;
    case 96: part_217(l, r, f, p); break;
    case 97: part_219(l, r, f, p); break;
    case 98: part_221(l, r, f, p); break;
    case 99: part_222(l, r, f, p); break;
    case 100: part_224(l, r, f, p); break;
    case 101: part_225(l, r, f, p); break;
    case 102: part_227(l, r, f, p); break;
    case 103: part_235(l, r, f, p); break;
    case 104: part_236(l, r, f, p); break;
    case 105: part_238(l, r, f, p); break;
    case 106: part_239(l, r, f, p); break;
    case 107: part_251(l, r, f, p); break;
    case 108: part_261(l, r, f, p); break;
    case 109: part_269(l, r, f, p); break;
    case 110: part_271(l, r, f, p); break;
    case 111: part_272(l, r, f, p); break;
    case 112: part_274(l, r, f, p); break;
    case 113: part_282(l, r, f, p); break;
    case 114: part_284(l, r, f, p); break;
    case 115: part_292(l, r, f, p); break;
    case 116: part_293(l, r, f, p); break;
    case 117: part_296(l, r, f, p); break;
    case 118: part_298(l, r, f, p); break;
    case 119: part_308(l, r, f, p); break;
    case 120: part_311(l, r, f, p); break;
    case 121: part_314(l, r, f, p); break;
    case 122: part_316(l, r, f, p); break;
    case 123: part_318(l, r, f, p); break;
    case 124: part_320(l, r, f, p); break;
    case 125: part_321(l, r, f, p); break;
    case 126: part_323(l, r, f, p); break;
    case 127: part_329(l, r, f, p); break;
    case 128: part_330(l, r, f, p); break;
    case 129: part_334(l, r, f, p); break;
    case 130: part_336(l, r, f, p); break;
    case 131: part_344(l, r, f, p); break;
    case 132: part_346(l, r, f, p); break;
    case 133: part_348(l, r, f, p); break;
    case 134: part_352(l, r, f, p); break;
    case 135: part_353(l, r, f, p); break;
    case 136: part_355(l, r, f, p); break;
    case 137: part_361(l, r, f, p); break;
    case 138: part_363(l, r, f, p); break;
    case 139: part_365(l, r, f, p); break;
    case 140: part_367(l, r, f, p); break;
    case 141: part_369(l, r, f, p); break;
    case 142: part_373(l, r, f, p); break;
    case 143: part_375(l, r, f, p); break;
    case 144: part_376(l, r, f, p); break;
    case 145: part_378(l, r, f, p); break;
    case 146: part_380(l, r, f, p); break;
    case 147: part_381(l, r, f, p); break;
    case 148: part_383(l, r, f, p); break;
    case 149: part_384(l, r, f, p); break;
    case 150: part_385(l, r, f, p); break;
    case 151: part_386(l, r, f, p); break;
    case 152: part_388(l, r, f, p); break;
    case 153: part_389(l, r, f, p); break;
    case 154: part_391(l, r, f, p); break;
    case 155: part_393(l, r, f, p); break;
    case 156: part_394(l, r, f, p); break;
    case 157: part_395(l, r, f, p); break;
    case 158: part_396(l, r, f, p); break;
    case 159: part_398(l, r, f, p); break;
    case 160: part_399(l, r, f, p); break;
    case 161: part_400(l, r, f, p); break;
    case 162: part_401(l, r, f, p); break;
    case 163: part_402(l, r, f, p); break;
    case 164: part_403(l, r, f, p); break;
    case 165: part_405(l, r, f, p); break;
    case 166: part_406(l, r, f, p); break;
    case 167: part_408(l, r, f, p); break;
    case 168: part_409(l, r, f, p); break;
    case 169: part_411(l, r, f, p); break;
    case 170: part_412(l, r, f, p); break;
    case 171: part_413(l, r, f, p); break;
    case 172: part_415(l, r, f, p); break;
    case 173: part_417(l, r, f, p); break;
    case 174: part_418(l, r, f, p); break;
    case 175: part_420(l, r, f, p); break;
    case 176: part_421(l, r, f, p); break;
    case 177: part_426(l, r, f, p); break;
    case 178: part_427(l, r, f, p); break;
    case 179: part_428(l, r, f, p); break;
    case 180: part_430(l, r, f, p); break;
    case 181: part_431(l, r, f, p); break;
    case 182: part_433(l, r, f, p); break;
    case 183: part_434(l, r, f, p); break;
    case 184: part_436(l, r, f, p); break;
    case 185: part_437(l, r, f, p); break;
    case 186: part_483(l, r, f, p); break;
    case 187: part_485(l, r, f, p); break;
    case 188: part_486(l, r, f, p); break;
    case 189: part_488(l, r, f, p); break;
    case 190: part_490(l, r, f, p); break;
    case 191: part_491(l, r, f, p); break;
    case 192: part_492(l, r, f, p); break;
    case 193: part_493(l, r, f, p); break;
    case 194: part_494(l, r, f, p); break;
    case 195: part_495(l, r, f, p); break;
    case 196: part_497(l, r, f, p); break;
    case 197: part_513(l, r, f, p); break;
    case 198: part_515(l, r, f, p); break;
    case 199: part_519(l, r, f, p); break;
    case 200: part_523(l, r, f, p); break;
    case 201: part_525(l, r, f, p); break;
    case 202: part_527(l, r, f, p); break;
    case 203: part_529(l, r, f, p); break;
    case 204: part_531(l, r, f, p); break;
    case 205: part_533(l, r, f, p); break;
    case 206: part_535(l, r, f, p); break;
    case 207: part_537(l, r, f, p); break;
    case 208: part_538(l, r, f, p); break;
    case 209: part_540(l, r, f, p); break;
    case 210: part_541(l, r, f, p); break;
    case 211: part_542(l, r, f, p); break;
    case 212: part_544(l, r, f, p); break;
    case 213: part_546(l, r, f, p); break;
    case 214: part_548(l, r, f, p); break;
    case 215: part_550(l, r, f, p); break;
    case 216: part_551(l, r, f, p); break;
    case 217: part_553(l, r, f, p); break;
    case 218: part_555(l, r, f, p); break;
    case 219: part_557(l, r, f, p); break;
    case 220: part_558(l, r, f, p); break;
    case 221: part_559(l, r, f, p); break;
    case 222: part_561(l, r, f, p); break;
    case 223: part_563(l, r, f, p); break;
    case 224: part_165(l, r, f, p); break;
    case 225: part_402(l, r, f, p); break;
    case 226: part_403(l, r, f, p); break;
    case 227: part_565(l, r, f, p); break;
    case 228: part_567(l, r, f, p); break;
    case 229: part_569(l, r, f, p); break;
    case 230: part_571(l, r, f, p); break;
    case 231: part_576(l, r, f, p); break;
    case 232: part_578(l, r, f, p); break;
    case 233: part_580(l, r, f, p); break;
    case 234: part_582(l, r, f, p); break;
    case 235: part_584(l, r, f, p); break;
    case 236: part_586(l, r, f, p); break;
    case 237: part_588(l, r, f, p); break;
    case 238: part_590(l, r, f, p); break;
    }
}

} // namespace mccuda
