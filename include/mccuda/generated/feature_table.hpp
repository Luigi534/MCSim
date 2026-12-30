// Made by tools/compile_features.py from the game's data: do not edit
#pragma once
#include "mccuda/features.hpp"

namespace mccuda {

struct PlacedFeature { int index, step; uint64_t biomes[2]; };
constexpr int FEATURES = 239;
MCCUDA_HD int feature_first(int dim) { constexpr int f[] = {0, 197, 234, 239}; return f[dim]; }
MCCUDA_HD_FN PlacedFeature placed_feature(int f) {
    constexpr PlacedFeature t[] = {{0, 1, {0xa7f7bfeffff1f77bull, 0xfull}}, {1, 1, {0xa7f7bfeffff1f77bull, 0xfull}}, {2, 1, {0x80000000000000ull, 0x0ull}}, {3, 1, {0x80000000000000ull, 0x0ull}}, {0, 2, {0x801000ull, 0x0ull}}, {1, 2, {0x801000ull, 0x0ull}}, {2, 2, {0xa7f7bfeffff1ff7bull, 0xfull}}, {3, 2, {0x8000000ull, 0x0ull}}, {4, 2, {0x10000ull, 0x0ull}}, {5, 2, {0x18000000000ull, 0x0ull}}, {0, 3, {0x200000200008000ull, 0x0ull}}, {1, 3, {0x200000200008000ull, 0x0ull}}, {2, 3, {0xa7f7bfeffff1ff7bull, 0xfull}}, {3, 3, {0xa7f7bfeffff1ff7bull, 0xfull}}, {0, 4, {0x10000000ull, 0x0ull}}, {1, 4, {0x10000000ull, 0x0ull}}, {2, 4, {0x8000ull, 0x0ull}}, {3, 4, {0x801000ull, 0x0ull}}, {0, 6, {0xa7f7bfeff7f1ff7bull, 0xfull}}, {1, 6, {0xa7f7bfeff7f1ff7bull, 0xfull}}, {2, 6, {0xa7f7bfeff7f1ff7bull, 0xfull}}, {3, 6, {0xa7f7bfeff7f1ff7bull, 0xfull}}, {4, 6, {0xa7f7bfeff7f1ff7bull, 0xfull}}, {5, 6, {0xa7f7bfeff7f1ff7bull, 0xfull}}, {6, 6, {0xa7f7bfeff7f1ff7bull, 0xfull}}, {7, 6, {0xa7f7bfeff7f1ff7bull, 0xfull}}, {8, 6, {0xa7f7bfeffff1ff7bull, 0xfull}}, {9, 6, {0x8000000ull, 0x0ull}}, {10, 6, {0x8000000ull, 0x0ull}}, {11, 6, {0x8000000ull, 0x0ull}}, {12, 6, {0x8000000ull, 0x0ull}}, {13, 6, {0x8000000ull, 0x0ull}}, {14, 6, {0x8000000ull, 0x0ull}}, {15, 6, {0x8000000ull, 0x0ull}}, {16, 6, {0x8000000ull, 0x0ull}}, {17, 6, {0x8000000ull, 0x0ull}}, {18, 6, {0x8000000ull, 0x0ull}}, {19, 6, {0x8000000ull, 0x0ull}}, {20, 6, {0x8000000ull, 0x0ull}}, {21, 6, {0x8000000ull, 0x0ull}}, {22, 6, {0x8000000ull, 0x0ull}}, {23, 6, {0x8000000ull, 0x0ull}}, {24, 6, {0x8000000ull, 0x0ull}}, {25, 6, {0x8000000ull, 0x0ull}}, {26, 6, {0x8000000ull, 0x0ull}}, {27, 6, {0x8000000ull, 0x0ull}}, {28, 6, {0x8000000ull, 0x0ull}}, {29, 6, {0x8000000ull, 0x0ull}}, {30, 6, {0xa7f7bfeff7f1ff7bull, 0xfull}}, {31, 6, {0xa7f7bfeff7f1ff7bull, 0xfull}}, {32, 6, {0xa7f7bfeff7f1ff7bull, 0xfull}}, {33, 6, {0xa7f7bfeff7f1ff7bull, 0xfull}}, {34, 6, {0xa7f7bfeff7f1ff7bull, 0xfull}}, {35, 6, {0xa7f7bfeff7f1ff7bull, 0xfull}}, {36, 6, {0xa7f7bfeff7f1ff7bull, 0xfull}}, {37, 6, {0xa7f7bfeff7f1ff7bull, 0xfull}}, {38, 6, {0xa7f7bfeff7f1ff7bull, 0xfull}}, {39, 6, {0xa7f7bfeff7f1ff7bull, 0xfull}}, {40, 6, {0xa7f7bfeff7f1ff7bull, 0xfull}}, {41, 6, {0xa7f7bfeff7f1ff7bull, 0xfull}}, {42, 6, {0xa7f7bfeff7f1ff7bull, 0xfull}}, {43, 6, {0xa7f7bfeff7f1ff7bull, 0xfull}}, {44, 6, {0xa7f7bfeff7f1ff7bull, 0xfull}}, {45, 6, {0x10000ull, 0x0ull}}, {46, 6, {0xa7f7bfeff7f0ff7bull, 0xfull}}, {47, 6, {0xa7f7bfeff7f1ff7bull, 0xfull}}, {48, 6, {0x100000000ull, 0x0ull}}, {49, 6, {0x100001ull, 0x8ull}}, {50, 6, {0x200000000ull, 0x0ull}}, {51, 6, {0xa5f7bfedfff1ff7bull, 0xfull}}, {52, 6, {0xa7f7bfeffff1ff7bull, 0xfull}}, {53, 6, {0xa5f7bfedfff1ff7bull, 0xfull}}, {54, 6, {0x8022000425000020ull, 0x3ull}}, {0, 7, {0x8000000ull, 0x0ull}}, {1, 7, {0x8000000ull, 0x0ull}}, {2, 7, {0x8000000ull, 0x0ull}}, {3, 7, {0x8000000ull, 0x0ull}}, {4, 7, {0x800ull, 0x0ull}}, {5, 7, {0x800ull, 0x0ull}}, {6, 7, {0x80000000000000ull, 0x0ull}}, {7, 7, {0x80000000000000ull, 0x0ull}}, {8, 7, {0x10000ull, 0x0ull}}, {9, 7, {0x10000ull, 0x0ull}}, {10, 7, {0x8022000425000020ull, 0x3ull}}, {0, 8, {0xa7f7bfeffff1f77bull, 0xfull}}, {1, 8, {0xa7f7bfeffff1f77bull, 0xfull}}, {2, 8, {0x2000025000000ull, 0x0ull}}, {0, 9, {0xa7f7bfeff7f1ff7bull, 0xfull}}, {1, 9, {0x0ull, 0x4ull}}, {2, 9, {0x2ull, 0x0ull}}, {3, 9, {0x2ull, 0x0ull}}, {4, 9, {0x10000000000000ull, 0x0ull}}, {5, 9, {0x100ull, 0x0ull}}, {6, 9, {0x100ull, 0x0ull}}, {7, 9, {0x100ull, 0x0ull}}, {8, 9, {0x0ull, 0x8ull}}, {9, 9, {0x40000000ull, 0x0ull}}, {10, 9, {0x40000000ull, 0x0ull}}, {11, 9, {0x300000000000ull, 0x0ull}}, {12, 9, {0x300000000000ull, 0x0ull}}, {13, 9, {0x10300040000002ull, 0x0ull}}, {14, 9, {0x10000040000002ull, 0x0ull}}, {15, 9, {0x300000000000ull, 0x0ull}}, {16, 9, {0x20000000000ull, 0x0ull}}, {17, 9, {0x20000000000ull, 0x0ull}}, {18, 9, {0x20000000000ull, 0x0ull}}, {19, 9, {0x20000000000ull, 0x0ull}}, {20, 9, {0x200ull, 0x0ull}}, {21, 9, {0x200000ull, 0x0ull}}, {22, 9, {0x200000ull, 0x0ull}}, {23, 9, {0x200000ull, 0x0ull}}, {24, 9, {0x4000400210ull, 0x0ull}}, {25, 9, {0x4000000010ull, 0x0ull}}, {26, 9, {0x4000000000ull, 0x0ull}}, {27, 9, {0x10ull, 0x0ull}}, {28, 9, {0x400000ull, 0x0ull}}, {29, 9, {0x180040500010820ull, 0x0ull}}, {30, 9, {0x100000000ull, 0x0ull}}, {31, 9, {0x100000000ull, 0x0ull}}, {32, 9, {0x100000000ull, 0x0ull}}, {33, 9, {0x100000000ull, 0x0ull}}, {34, 9, {0x100000000ull, 0x0ull}}, {35, 9, {0x100000000ull, 0x0ull}}, {36, 9, {0x100000000ull, 0x0ull}}, {37, 9, {0x100000000000000ull, 0x0ull}}, {38, 9, {0x400000000ull, 0x0ull}}, {39, 9, {0x400000000ull, 0x0ull}}, {40, 9, {0x400000000ull, 0x0ull}}, {41, 9, {0x400000000ull, 0x0ull}}, {42, 9, {0x8000000000000000ull, 0x0ull}}, {43, 9, {0x404018000000000ull, 0x0ull}}, {44, 9, {0x8000000000ull, 0x0ull}}, {45, 9, {0x10000000000ull, 0x0ull}}, {46, 9, {0x404000000000000ull, 0x0ull}}, {47, 9, {0x4000000ull, 0x0ull}}, {48, 9, {0x0ull, 0x3ull}}, {49, 9, {0x1000010000000ull, 0x0ull}}, {50, 9, {0x200000000ull, 0x0ull}}, {51, 9, {0x200000000000000ull, 0x0ull}}, {52, 9, {0x200000000000000ull, 0x0ull}}, {53, 9, {0x2000082082807440ull, 0x0ull}}, {54, 9, {0x80000c4002400010ull, 0x3ull}}, {55, 9, {0x100040000010800ull, 0x0ull}}, {56, 9, {0x100040000010800ull, 0x0ull}}, {57, 9, {0x100040000010820ull, 0x0ull}}, {58, 9, {0x20ull, 0x0ull}}, {59, 9, {0x20ull, 0x0ull}}, {60, 9, {0xa44589e092c0f658ull, 0x7ull}}, {61, 9, {0x18000000000ull, 0x0ull}}, {62, 9, {0x24000400310ull, 0x0ull}}, {63, 9, {0x404000000000000ull, 0x0ull}}, {64, 9, {0x200000200000000ull, 0x4ull}}, {65, 9, {0x200018200000000ull, 0x0ull}}, {66, 9, {0x18000000000ull, 0x0ull}}, {67, 9, {0x18000000000ull, 0x0ull}}, {68, 9, {0x200000200000000ull, 0x0ull}}, {69, 9, {0x200000000000000ull, 0x0ull}}, {70, 9, {0x200000000000000ull, 0x0ull}}, {71, 9, {0xa041882092b0f449ull, 0xbull}}, {72, 9, {0x8000ull, 0x0ull}}, {73, 9, {0x8000ull, 0x0ull}}, {74, 9, {0x100001ull, 0x8ull}}, {75, 9, {0x100001ull, 0x8ull}}, {76, 9, {0xe351bdf0d2f1fedbull, 0xfull}}, {77, 9, {0xe351bdf0d2f1fedbull, 0xfull}}, {78, 9, {0x8000ull, 0x0ull}}, {79, 9, {0x100001ull, 0x8ull}}, {80, 9, {0x200ull, 0x0ull}}, {81, 9, {0x200000000000000ull, 0x0ull}}, {82, 9, {0x800000000ull, 0x0ull}}, {83, 9, {0x404000800000000ull, 0x0ull}}, {84, 9, {0x404000800000000ull, 0x0ull}}, {85, 9, {0xa757bfe0d6f1fe5bull, 0xfull}}, {86, 9, {0x8000ull, 0x0ull}}, {87, 9, {0x100001ull, 0x8ull}}, {88, 9, {0x200000000000000ull, 0x0ull}}, {89, 9, {0x200000000000000ull, 0x0ull}}, {90, 9, {0x200000200000000ull, 0x0ull}}, {91, 9, {0xa555bfe8d2e0765aull, 0x7ull}}, {92, 9, {0xa555bfead2f0765bull, 0xfull}}, {93, 9, {0x80000000000ull, 0x0ull}}, {94, 9, {0x10000040000002ull, 0x0ull}}, {95, 9, {0x10000000000000ull, 0x0ull}}, {96, 9, {0x40000002ull, 0x0ull}}, {97, 9, {0x400018000000000ull, 0x0ull}}, {98, 9, {0x4000000000000ull, 0x0ull}}, {99, 9, {0x2000000000000000ull, 0x0ull}}, {100, 9, {0x2000000080000000ull, 0x0ull}}, {101, 9, {0x2000000000000000ull, 0x0ull}}, {102, 9, {0x2000ull, 0x0ull}}, {103, 9, {0x80002000ull, 0x0ull}}, {104, 9, {0x2000000000ull, 0x0ull}}, {105, 9, {0x4000ull, 0x0ull}}, {106, 9, {0x40ull, 0x0ull}}, {107, 9, {0x400ull, 0x0ull}}, {108, 9, {0x2000004440ull, 0x0ull}}, {0, 10, {0xa7f7bfeffff1ff7bull, 0xfull}}, {0, 2, {0x8000000000000ull, 0x0ull}}, {0, 4, {0x4ull, 0x0ull}}, {1, 4, {0x4ull, 0x0ull}}, {2, 4, {0x4ull, 0x0ull}}, {0, 7, {0x4ull, 0x0ull}}, {1, 7, {0x4ull, 0x0ull}}, {2, 7, {0x4ull, 0x0ull}}, {3, 7, {0x4008001000000080ull, 0x0ull}}, {4, 7, {0x4008001000000084ull, 0x0ull}}, {5, 7, {0x4008001000000004ull, 0x0ull}}, {6, 7, {0x4008001000000084ull, 0x0ull}}, {7, 7, {0x4008001000000084ull, 0x0ull}}, {8, 7, {0x8000000000000ull, 0x0ull}}, {9, 7, {0x1000000004ull, 0x0ull}}, {10, 7, {0x1000000004ull, 0x0ull}}, {11, 7, {0x4008001000000084ull, 0x0ull}}, {12, 7, {0x4ull, 0x0ull}}, {13, 7, {0x4ull, 0x0ull}}, {14, 7, {0x4ull, 0x0ull}}, {15, 7, {0x4008001000000080ull, 0x0ull}}, {16, 7, {0x8000000000000ull, 0x0ull}}, {17, 7, {0x4008001000000080ull, 0x0ull}}, {18, 7, {0x4008001000000080ull, 0x0ull}}, {19, 7, {0x4008001000000080ull, 0x0ull}}, {20, 7, {0x4008001000000080ull, 0x0ull}}, {21, 7, {0x4008001000000084ull, 0x0ull}}, {22, 7, {0x4008001000000084ull, 0x0ull}}, {0, 9, {0x4008001000000080ull, 0x0ull}}, {1, 9, {0xe351bdf0d2f1fedbull, 0xfull}}, {2, 9, {0xe351bdf0d2f1fedbull, 0xfull}}, {3, 9, {0x4000000000000000ull, 0x0ull}}, {4, 9, {0x4000000000000000ull, 0x0ull}}, {5, 9, {0x4000000000000000ull, 0x0ull}}, {6, 9, {0x4000000000000000ull, 0x0ull}}, {7, 9, {0x80ull, 0x0ull}}, {8, 9, {0x80ull, 0x0ull}}, {9, 9, {0x80ull, 0x0ull}}, {0, 0, {0x400000000000ull, 0x0ull}}, {0, 4, {0x40000ull, 0x0ull}}, {1, 4, {0x800000000000000ull, 0x0ull}}, {0, 9, {0x40000ull, 0x0ull}}, {0, 10, {0x800000000000000ull, 0x0ull}}};
    return t[f];
}
MCCUDA_HD bool has_feature(int biome, int f) { PlacedFeature p = placed_feature(f); return p.biomes[biome >> 6] >> (biome & 63) & 1; }
inline const char* feature_name(int f) { static const char* n[] = {"lake_lava_underground", "lake_lava_surface", "rooted_sulfur_spring", "sulfur_pool", "iceberg_packed", "iceberg_blue", "amethyst_geode", "large_icicle", "large_dripstone", "forest_rock", "fossil_upper", "fossil_lower", "monster_room", "monster_room_deep", "ice_spike", "ice_patch", "desert_well", "blue_ice", "ore_dirt", "ore_gravel", "ore_granite_upper", "ore_granite_lower", "ore_diorite_upper", "ore_diorite_lower", "ore_andesite_upper", "ore_andesite_lower", "ore_tuff", "ice_cave_ore_coal_upper", "ice_cave_ore_coal_lower", "ice_cave_ore_iron_upper", "ice_cave_ore_iron_middle", "ice_cave_ore_iron_small", "ice_cave_ore_gold", "ice_cave_ore_gold_lower", "ice_cave_ore_redstone", "ice_cave_ore_redstone_lower", "ice_cave_ore_diamond", "ice_cave_ore_diamond_medium", "ice_cave_ore_diamond_large", "ice_cave_ore_diamond_buried", "ice_cave_ore_lapis", "ice_cave_ore_lapis_buried", "ice_cave_ore_copper", "ice_cave_ore_gravel", "ice_cave_ore_diorite_upper", "ice_cave_ore_diorite_lower", "ice_cave_ore_andesite_upper", "ice_cave_ore_andesite_lower", "ore_coal_upper", "ore_coal_lower", "ore_iron_upper", "ore_iron_middle", "ore_iron_small", "ore_gold", "ore_gold_lower", "ore_redstone", "ore_redstone_lower", "ore_diamond", "ore_diamond_medium", "ore_diamond_large", "ore_diamond_buried", "ore_lapis", "ore_lapis_buried", "ore_copper_large", "ore_copper", "underwater_magma", "ore_clay", "ore_gold_extra", "disk_grass", "disk_sand", "disk_clay", "disk_gravel", "ore_emerald", "snow_layers", "ice_crystals", "icicle_cluster", "ice_crevasse", "sculk_vein", "sculk_patch_deep_dark", "sulfur_spike_cluster", "sulfur_spike", "dripstone_cluster", "pointed_dripstone", "ore_infested", "spring_water", "spring_lava", "spring_lava_frozen", "glow_lichen", "trees_windswept_savanna", "bamboo", "bamboo_vegetation", "trees_sparse_jungle", "trees_dappled_forest", "brown_mushroom_dappled_forest", "patch_red_shrub", "trees_badlands", "bamboo_light", "trees_jungle", "patch_tall_grass", "trees_savanna", "flower_warm", "patch_grass_jungle", "patch_grass_savanna", "pale_garden_vegetation", "pale_moss_patch", "pale_garden_flowers", "flower_pale_garden", "dark_forest_vegetation", "flower_forest_flowers", "trees_flower_forest", "flower_flower_forest", "forest_flowers", "wildflowers_birch_forest", "birch_tall", "trees_birch", "trees_birch_and_oak_leaf_litter", "patch_tall_grass_2", "lush_caves_ceiling_vegetation", "cave_vines", "lush_caves_clay", "lush_caves_vegetation", "rooted_azalea_tree", "spore_blossom", "classic_vines_cave_feature", "patch_sunflower", "patch_grass_meadow", "flower_meadow", "trees_meadow", "wildflowers_meadow", "trees_windswept_forest", "patch_large_fern", "trees_old_growth_pine_taiga", "trees_old_growth_spruce_taiga", "trees_taiga", "trees_grove", "trees_windswept_hills", "trees_snowy", "trees_mangrove", "trees_swamp", "flower_swamp", "trees_water", "patch_bush", "trees_plains", "flower_plains", "patch_grass_plain", "flower_cherry", "trees_cherry", "flower_default", "patch_grass_taiga", "patch_grass_forest", "patch_grass_taiga_2", "patch_grass_normal", "patch_dead_bush", "brown_mushroom_old_growth", "red_mushroom_old_growth", "patch_waterlily", "brown_mushroom_swamp", "red_mushroom_swamp", "patch_grass_badlands", "patch_dry_grass_desert", "patch_dead_bush_2", "patch_dry_grass_badlands", "patch_dead_bush_badlands", "brown_mushroom_normal", "red_mushroom_normal", "patch_sugar_cane_desert", "patch_sugar_cane_badlands", "patch_leaf_litter", "patch_sugar_cane_swamp", "mushroom_island_vegetation", "brown_mushroom_taiga", "red_mushroom_taiga", "patch_pumpkin", "patch_cactus_desert", "patch_cactus_decorated", "patch_firefly_bush_swamp", "patch_firefly_bush_near_water_swamp", "seagrass_swamp", "patch_sugar_cane", "patch_firefly_bush_near_water", "seagrass_river", "vines", "patch_melon_sparse", "patch_melon", "patch_berry_common", "patch_berry_rare", "warm_ocean_vegetation", "seagrass_warm", "sea_pickle", "seagrass_deep_warm", "kelp_warm", "seagrass_normal", "seagrass_deep", "seagrass_cold", "seagrass_deep_cold", "kelp_cold", "freeze_top_layer", "basalt_pillar", "delta", "small_basalt_columns", "large_basalt_columns", "basalt_blobs", "blackstone_blobs", "spring_delta", "spring_open", "patch_fire", "patch_soul_fire", "glowstone_extra", "glowstone", "patch_crimson_roots", "brown_mushroom_nether", "red_mushroom_nether", "ore_magma", "spring_closed_double", "ore_gold_deltas", "ore_quartz_deltas", "spring_closed", "ore_soul_sand", "ore_gravel_nether", "ore_blackstone", "ore_gold_nether", "ore_quartz_nether", "ore_ancient_debris_large", "ore_debris_small", "spring_lava", "brown_mushroom_normal", "red_mushroom_normal", "warped_fungi", "warped_forest_vegetation", "nether_sprouts", "twisting_vines", "weeping_vines", "crimson_fungi", "crimson_forest_vegetation", "end_island_decorated", "end_gateway_return", "end_spike", "chorus_plant", "end_platform"}; return f < FEATURES ? n[f] : nullptr; }
inline bool feature_written(int f) { constexpr bool w[] = {false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, false, true, true, false, false, false, false, true, false, false, false, false, false, false, false, false, false, false, true, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false, true, false, true, true, false, true, true, true, true, true, true, true, false, false, false, false, false, false, false, false, false, false, false, false, false, false, false}; return w[f]; }

template <int SET> MCCUDA_HD bool block_in(uint16_t b);
template <> MCCUDA_HD bool block_in<0>(uint16_t b) { constexpr uint64_t s[] = {0x56ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x2000000000000000ull, 0x0ull, 0x0ull, 0x4000000000000ull, 0x0ull}; return s[b >> 6] >> (b & 63) & 1; }
template <> MCCUDA_HD bool block_in<1>(uint16_t b) { constexpr uint64_t s[] = {0x56ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull}; return s[b >> 6] >> (b & 63) & 1; }
template <> MCCUDA_HD bool block_in<2>(uint16_t b) { constexpr uint64_t s[] = {0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x4000000000ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x4000000000ull, 0x0ull, 0x0ull, 0x0ull}; return s[b >> 6] >> (b & 63) & 1; }
template <> MCCUDA_HD bool block_in<3>(uint16_t b) { constexpr uint64_t s[] = {0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x240000ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x1ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull}; return s[b >> 6] >> (b & 63) & 1; }
template <> MCCUDA_HD bool block_in<4>(uint16_t b) { constexpr uint64_t s[] = {0x1ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0xc000000000000000ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull}; return s[b >> 6] >> (b & 63) & 1; }
template <> MCCUDA_HD bool block_in<5>(uint16_t b) { constexpr uint64_t s[] = {0x6000000000ull, 0x0ull, 0x180000ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0xc00ull, 0x1ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull, 0x0ull}; return s[b >> 6] >> (b & 63) & 1; }
template <> MCCUDA_HD bool block_in<6>(uint16_t b) { constexpr uint64_t s[] = {0xffffff9003fffffeull, 0xffffffffffffffffull, 0xffffffffffe004ffull, 0x37bc3ffffe0000ffull, 0xfffbffffff001200ull, 0xfffffffee87f5fc3ull, 0xdfbfef80ffffffffull, 0x3fcf3ull, 0xfffffffff7fbf000ull, 0xfffc0ff0000fff7full, 0xffffffffffffffffull, 0xffffff7fa1f1ffffull, 0xffffffffffffffffull, 0x1607c1f07ffff3ffull, 0xfffffdfffffffffeull, 0x87ffe19fff82f97dull, 0xff7fffe0000f7fffull, 0xffefffffffffffffull, 0xffffffffffffffffull, 0xffff0803ffc03fffull, 0xbee7ffull}; return s[b >> 6] >> (b & 63) & 1; }
template <> MCCUDA_HD bool block_in<7>(uint16_t b) { constexpr uint64_t s[] = {0xffffff9003fffffeull, 0xfffff0003fffffffull, 0xffffffffffe004ffull, 0x37bc3ffffe0000ffull, 0xfffbffffff001200ull, 0xfffffffee87f5fc3ull, 0xdfbfef80ffffffffull, 0x3fcf3ull, 0xfffffffff7fbf000ull, 0xfffc0ff0000fff7full, 0xffffffffffffffffull, 0xffffff7fa1f1ffffull, 0xffffffffffffffffull, 0x1607c1f07ffff3ffull, 0xfffffdfffffffffeull, 0x87ffe19fff82f97dull, 0xff7fffe0000f7fffull, 0xffefffffffffffffull, 0xffffffffffffffffull, 0xffff0803ffc03fffull, 0xbee7ffull}; return s[b >> 6] >> (b & 63) & 1; }

MCCUDA_HD_FN int ore_target(int list, uint16_t b, int y) {
    switch (list) {
    case 0: if (block_in<0>(b)) return 9; break;
    case 1: if (block_in<0>(b)) return 42; break;
    case 2: if (block_in<0>(b)) return 2; break;
    case 3: if (block_in<0>(b)) return 4; break;
    case 4: if (block_in<0>(b)) return 6; break;
    case 5: if (block_in<0>(b)) return 1085; break;
    case 6: if (block_in<1>(b)) return 1; if (b == 1266) return 1266; if (((y >= 4 && y <= 2031) && (b == 1085 || block_in<2>(b)))) return 1; if ((b == 1085 || block_in<2>(b))) return 1266; break;
    case 7: if (block_in<1>(b)) return 48; if (b == 1266) return 49; if (((y >= 4 && y <= 2031) && b == 1085)) return 48; if (b == 1085) return 49; break;
    case 8: if (block_in<1>(b)) return 46; if (b == 1266) return 47; if (((y >= 4 && y <= 2031) && b == 1085)) return 46; if (b == 1085) return 47; break;
    case 9: if (block_in<1>(b)) return 44; if (b == 1266) return 45; if (((y >= 4 && y <= 2031) && b == 1085)) return 44; if (b == 1085) return 45; break;
    case 10: if (block_in<1>(b)) return 320; if (b == 1266) return 321; if (((y >= 4 && y <= 2031) && b == 1085)) return 320; if (b == 1085) return 321; break;
    case 11: if (block_in<1>(b)) return 247; if (b == 1266) return 248; if (((y >= 4 && y <= 2031) && b == 1085)) return 247; if (b == 1085) return 248; break;
    case 12: if (block_in<1>(b)) return 111; if (b == 1266) return 112; if (((y >= 4 && y <= 2031) && b == 1085)) return 111; if (b == 1085) return 112; break;
    case 13: if (block_in<1>(b)) return 1156; if (b == 1266) return 1157; if (((y >= 4 && y <= 2031) && b == 1085)) return 1156; if (b == 1085) return 1157; break;
    case 14: if ((block_in<0>(b) || block_in<2>(b))) return 42; break;
    case 15: if ((block_in<0>(b) || block_in<2>(b))) return 4; break;
    case 16: if ((block_in<0>(b) || block_in<2>(b))) return 6; break;
    case 17: if (block_in<0>(b)) return 334; break;
    case 18: if (block_in<1>(b)) return 453; if (b == 1266) return 454; if (((y >= 4 && y <= 2031) && b == 1085)) return 453; if (b == 1085) return 454; break;
    case 19: if (block_in<1>(b)) return 386; if (b == 1266) return 1286; if (((y >= 4 && y <= 2031) && b == 1085)) return 386; if (b == 1085) return 1286; break;
    case 20: if (b == 338) return 739; break;
    case 21: if (b == 338) return 50; break;
    case 22: if (b == 338) return 533; break;
    case 23: if (b == 338) return 339; break;
    case 24: if (b == 338) return 42; break;
    case 25: if (b == 338) return 1024; break;
    case 26: if (block_in<3>(b)) return 1016; break;
    }
    return NO_BLOCK;
}

MCCUDA_HD int height_kinds(uint16_t b) {
    if (block_in<4>(b)) return 0;
    int kinds = 1 << WORLD_SURFACE_WG | 1 << WORLD_SURFACE;
    bool wet = block_in<5>(b);
    if (block_in<6>(b)) kinds |= 1 << OCEAN_FLOOR_WG | 1 << OCEAN_FLOOR | 1 << MOTION_BLOCKING;
    if (block_in<7>(b)) kinds |= 1 << MOTION_BLOCKING_NO_LEAVES;
    if (wet) kinds |= 1 << MOTION_BLOCKING | 1 << MOTION_BLOCKING_NO_LEAVES;
    return kinds;
}

MCCUDA_HD_FN void feature_18(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_dirt
    for (int n11 = 7; n11 > 0; n11--) { Pos o = p; { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, 0, 160); if (!has_feature(l.biome(p), f)) continue; { place_ore(l, r, p, 0, 33, 0.0f); } } }
}
MCCUDA_HD_FN void feature_19(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_gravel
    for (int n12 = 14; n12 > 0; n12--) { Pos o = p; { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 0), (l.low + l.height - 1 - 0)); if (!has_feature(l.biome(p), f)) continue; { place_ore(l, r, p, 1, 33, 0.0f); } } }
}
MCCUDA_HD_FN void feature_20(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_granite_upper
    if (!(r.next_float() < 1.0f / 6.0f)) return; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, 64, 128); if (!has_feature(l.biome(p), f)) return; { place_ore(l, r, p, 2, 64, 0.0f); } 
}
MCCUDA_HD_FN void feature_21(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_granite_lower
    for (int n13 = 2; n13 > 0; n13--) { Pos o = p; { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, 0, 60); if (!has_feature(l.biome(p), f)) continue; { place_ore(l, r, p, 2, 64, 0.0f); } } }
}
MCCUDA_HD_FN void feature_22(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_diorite_upper
    if (!(r.next_float() < 1.0f / 6.0f)) return; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, 64, 128); if (!has_feature(l.biome(p), f)) return; { place_ore(l, r, p, 3, 64, 0.0f); } 
}
MCCUDA_HD_FN void feature_23(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_diorite_lower
    for (int n14 = 2; n14 > 0; n14--) { Pos o = p; { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, 0, 60); if (!has_feature(l.biome(p), f)) continue; { place_ore(l, r, p, 3, 64, 0.0f); } } }
}
MCCUDA_HD_FN void feature_24(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_andesite_upper
    if (!(r.next_float() < 1.0f / 6.0f)) return; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, 64, 128); if (!has_feature(l.biome(p), f)) return; { place_ore(l, r, p, 4, 64, 0.0f); } 
}
MCCUDA_HD_FN void feature_25(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_andesite_lower
    for (int n15 = 2; n15 > 0; n15--) { Pos o = p; { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, 0, 60); if (!has_feature(l.biome(p), f)) continue; { place_ore(l, r, p, 4, 64, 0.0f); } } }
}
MCCUDA_HD_FN void feature_26(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_tuff
    for (int n16 = 2; n16 > 0; n16--) { Pos o = p; { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 0), 0); if (!has_feature(l.biome(p), f)) continue; { place_ore(l, r, p, 5, 64, 0.0f); } } }
}
MCCUDA_HD_FN void feature_27(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_coal_upper
    for (int n17 = 30; n17 > 0; n17--) { Pos o = p; { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, 136, (l.low + l.height - 1 - 0)); if (!has_feature(l.biome(p), f)) continue; { (place_ore(l, r, p, 6, 20, 0.0f) && place_ore(l, r, p, 7, 17, 0.0f)); } } }
}
MCCUDA_HD_FN void feature_28(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_coal_lower
    for (int n18 = 20; n18 > 0; n18--) { Pos o = p; { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_trapezoid(r, 0, 192, 0); if (!has_feature(l.biome(p), f)) continue; { (place_ore(l, r, p, 6, 20, 0.0f) && place_ore(l, r, p, 7, 17, 0.5f)); } } }
}
MCCUDA_HD_FN void feature_29(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_iron_upper
    for (int n19 = 90; n19 > 0; n19--) { Pos o = p; { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_trapezoid(r, 80, 384, 0); if (!has_feature(l.biome(p), f)) continue; { (place_ore(l, r, p, 6, 20, 0.0f) && place_ore(l, r, p, 8, 9, 0.0f)); } } }
}
MCCUDA_HD_FN void feature_30(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_iron_middle
    for (int n20 = 10; n20 > 0; n20--) { Pos o = p; { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_trapezoid(r, -24, 56, 0); if (!has_feature(l.biome(p), f)) continue; { (place_ore(l, r, p, 6, 20, 0.0f) && place_ore(l, r, p, 8, 9, 0.0f)); } } }
}
MCCUDA_HD_FN void feature_31(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_iron_small
    for (int n21 = 10; n21 > 0; n21--) { Pos o = p; { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 0), 72); if (!has_feature(l.biome(p), f)) continue; { (place_ore(l, r, p, 6, 20, 0.0f) && place_ore(l, r, p, 8, 4, 0.0f)); } } }
}
MCCUDA_HD_FN void feature_32(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_gold
    for (int n22 = 4; n22 > 0; n22--) { Pos o = p; { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_trapezoid(r, -64, 32, 0); if (!has_feature(l.biome(p), f)) continue; { (place_ore(l, r, p, 6, 20, 0.0f) && place_ore(l, r, p, 9, 9, 0.5f)); } } }
}
MCCUDA_HD_FN void feature_33(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_gold_lower
    for (int n23 = r.between(0, 1); n23 > 0; n23--) { Pos o = p; { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, -64, -48); if (!has_feature(l.biome(p), f)) continue; { (place_ore(l, r, p, 6, 20, 0.0f) && place_ore(l, r, p, 9, 9, 0.5f)); } } }
}
MCCUDA_HD_FN void feature_34(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_redstone
    for (int n24 = 4; n24 > 0; n24--) { Pos o = p; { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 0), 15); if (!has_feature(l.biome(p), f)) continue; { (place_ore(l, r, p, 6, 20, 0.0f) && place_ore(l, r, p, 10, 8, 0.0f)); } } }
}
MCCUDA_HD_FN void feature_35(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_redstone_lower
    for (int n25 = 8; n25 > 0; n25--) { Pos o = p; { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_trapezoid(r, (l.low + -32), (l.low + 32), 0); if (!has_feature(l.biome(p), f)) continue; { (place_ore(l, r, p, 6, 20, 0.0f) && place_ore(l, r, p, 10, 8, 0.0f)); } } }
}
MCCUDA_HD_FN void feature_36(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_diamond
    for (int n26 = 7; n26 > 0; n26--) { Pos o = p; { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_trapezoid(r, (l.low + -80), (l.low + 80), 0); if (!has_feature(l.biome(p), f)) continue; { (place_ore(l, r, p, 6, 20, 0.0f) && place_ore(l, r, p, 11, 4, 0.5f)); } } }
}
MCCUDA_HD_FN void feature_37(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_diamond_medium
    for (int n27 = 2; n27 > 0; n27--) { Pos o = p; { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, -64, -4); if (!has_feature(l.biome(p), f)) continue; { (place_ore(l, r, p, 6, 20, 0.0f) && place_ore(l, r, p, 11, 8, 0.5f)); } } }
}
MCCUDA_HD_FN void feature_38(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_diamond_large
    if (!(r.next_float() < 1.0f / 9.0f)) return; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_trapezoid(r, (l.low + -80), (l.low + 80), 0); if (!has_feature(l.biome(p), f)) return; { (place_ore(l, r, p, 6, 20, 0.0f) && place_ore(l, r, p, 11, 12, 0.7f)); } 
}
MCCUDA_HD_FN void feature_39(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_diamond_buried
    for (int n28 = 4; n28 > 0; n28--) { Pos o = p; { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_trapezoid(r, (l.low + -80), (l.low + 80), 0); if (!has_feature(l.biome(p), f)) continue; { (place_ore(l, r, p, 6, 20, 0.0f) && place_ore(l, r, p, 11, 8, 1.0f)); } } }
}
MCCUDA_HD_FN void feature_40(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_lapis
    for (int n29 = 2; n29 > 0; n29--) { Pos o = p; { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_trapezoid(r, -32, 32, 0); if (!has_feature(l.biome(p), f)) continue; { (place_ore(l, r, p, 6, 20, 0.0f) && place_ore(l, r, p, 12, 7, 0.0f)); } } }
}
MCCUDA_HD_FN void feature_41(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_lapis_buried
    for (int n30 = 4; n30 > 0; n30--) { Pos o = p; { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 0), 64); if (!has_feature(l.biome(p), f)) continue; { (place_ore(l, r, p, 6, 20, 0.0f) && place_ore(l, r, p, 12, 7, 1.0f)); } } }
}
MCCUDA_HD_FN void feature_42(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_copper
    for (int n31 = 16; n31 > 0; n31--) { Pos o = p; { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_trapezoid(r, -16, 112, 0); if (!has_feature(l.biome(p), f)) continue; { (place_ore(l, r, p, 6, 20, 0.0f) && place_ore(l, r, p, 13, 10, 0.0f)); } } }
}
MCCUDA_HD_FN void feature_43(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_gravel
    for (int n32 = 14; n32 > 0; n32--) { Pos o = p; { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 0), (l.low + l.height - 1 - 0)); if (!has_feature(l.biome(p), f)) continue; { place_ore(l, r, p, 14, 33, 0.0f); } } }
}
MCCUDA_HD_FN void feature_44(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_diorite_upper
    if (!(r.next_float() < 1.0f / 6.0f)) return; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, 64, 128); if (!has_feature(l.biome(p), f)) return; { place_ore(l, r, p, 15, 64, 0.0f); } 
}
MCCUDA_HD_FN void feature_45(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_diorite_lower
    for (int n33 = 2; n33 > 0; n33--) { Pos o = p; { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, 0, 60); if (!has_feature(l.biome(p), f)) continue; { place_ore(l, r, p, 15, 64, 0.0f); } } }
}
MCCUDA_HD_FN void feature_46(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_andesite_upper
    if (!(r.next_float() < 1.0f / 6.0f)) return; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, 64, 128); if (!has_feature(l.biome(p), f)) return; { place_ore(l, r, p, 16, 64, 0.0f); } 
}
MCCUDA_HD_FN void feature_47(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ice_cave_ore_andesite_lower
    for (int n34 = 2; n34 > 0; n34--) { Pos o = p; { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, 0, 60); if (!has_feature(l.biome(p), f)) continue; { place_ore(l, r, p, 16, 64, 0.0f); } } }
}
MCCUDA_HD_FN void feature_48(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_coal_upper
    for (int n35 = 30; n35 > 0; n35--) { Pos o = p; { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, 136, (l.low + l.height - 1 - 0)); if (!has_feature(l.biome(p), f)) continue; { place_ore(l, r, p, 7, 17, 0.0f); } } }
}
MCCUDA_HD_FN void feature_49(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_coal_lower
    for (int n36 = 20; n36 > 0; n36--) { Pos o = p; { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_trapezoid(r, 0, 192, 0); if (!has_feature(l.biome(p), f)) continue; { place_ore(l, r, p, 7, 17, 0.5f); } } }
}
MCCUDA_HD_FN void feature_50(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_iron_upper
    for (int n37 = 90; n37 > 0; n37--) { Pos o = p; { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_trapezoid(r, 80, 384, 0); if (!has_feature(l.biome(p), f)) continue; { place_ore(l, r, p, 8, 9, 0.0f); } } }
}
MCCUDA_HD_FN void feature_51(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_iron_middle
    for (int n38 = 10; n38 > 0; n38--) { Pos o = p; { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_trapezoid(r, -24, 56, 0); if (!has_feature(l.biome(p), f)) continue; { place_ore(l, r, p, 8, 9, 0.0f); } } }
}
MCCUDA_HD_FN void feature_52(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_iron_small
    for (int n39 = 10; n39 > 0; n39--) { Pos o = p; { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 0), 72); if (!has_feature(l.biome(p), f)) continue; { place_ore(l, r, p, 8, 4, 0.0f); } } }
}
MCCUDA_HD_FN void feature_53(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_gold
    for (int n40 = 4; n40 > 0; n40--) { Pos o = p; { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_trapezoid(r, -64, 32, 0); if (!has_feature(l.biome(p), f)) continue; { place_ore(l, r, p, 9, 9, 0.5f); } } }
}
MCCUDA_HD_FN void feature_54(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_gold_lower
    for (int n41 = r.between(0, 1); n41 > 0; n41--) { Pos o = p; { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, -64, -48); if (!has_feature(l.biome(p), f)) continue; { place_ore(l, r, p, 9, 9, 0.5f); } } }
}
MCCUDA_HD_FN void feature_55(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_redstone
    for (int n42 = 4; n42 > 0; n42--) { Pos o = p; { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 0), 15); if (!has_feature(l.biome(p), f)) continue; { place_ore(l, r, p, 10, 8, 0.0f); } } }
}
MCCUDA_HD_FN void feature_56(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_redstone_lower
    for (int n43 = 8; n43 > 0; n43--) { Pos o = p; { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_trapezoid(r, (l.low + -32), (l.low + 32), 0); if (!has_feature(l.biome(p), f)) continue; { place_ore(l, r, p, 10, 8, 0.0f); } } }
}
MCCUDA_HD_FN void feature_57(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_diamond
    for (int n44 = 7; n44 > 0; n44--) { Pos o = p; { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_trapezoid(r, (l.low + -80), (l.low + 80), 0); if (!has_feature(l.biome(p), f)) continue; { place_ore(l, r, p, 11, 4, 0.5f); } } }
}
MCCUDA_HD_FN void feature_58(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_diamond_medium
    for (int n45 = 2; n45 > 0; n45--) { Pos o = p; { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, -64, -4); if (!has_feature(l.biome(p), f)) continue; { place_ore(l, r, p, 11, 8, 0.5f); } } }
}
MCCUDA_HD_FN void feature_59(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_diamond_large
    if (!(r.next_float() < 1.0f / 9.0f)) return; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_trapezoid(r, (l.low + -80), (l.low + 80), 0); if (!has_feature(l.biome(p), f)) return; { place_ore(l, r, p, 11, 12, 0.7f); } 
}
MCCUDA_HD_FN void feature_60(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_diamond_buried
    for (int n46 = 4; n46 > 0; n46--) { Pos o = p; { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_trapezoid(r, (l.low + -80), (l.low + 80), 0); if (!has_feature(l.biome(p), f)) continue; { place_ore(l, r, p, 11, 8, 1.0f); } } }
}
MCCUDA_HD_FN void feature_61(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_lapis
    for (int n47 = 2; n47 > 0; n47--) { Pos o = p; { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_trapezoid(r, -32, 32, 0); if (!has_feature(l.biome(p), f)) continue; { place_ore(l, r, p, 12, 7, 0.0f); } } }
}
MCCUDA_HD_FN void feature_62(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_lapis_buried
    for (int n48 = 4; n48 > 0; n48--) { Pos o = p; { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 0), 64); if (!has_feature(l.biome(p), f)) continue; { place_ore(l, r, p, 12, 7, 1.0f); } } }
}
MCCUDA_HD_FN void feature_63(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_copper_large
    for (int n49 = 16; n49 > 0; n49--) { Pos o = p; { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_trapezoid(r, -16, 112, 0); if (!has_feature(l.biome(p), f)) continue; { place_ore(l, r, p, 13, 20, 0.0f); } } }
}
MCCUDA_HD_FN void feature_64(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_copper
    for (int n50 = 16; n50 > 0; n50--) { Pos o = p; { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_trapezoid(r, -16, 112, 0); if (!has_feature(l.biome(p), f)) continue; { place_ore(l, r, p, 13, 10, 0.0f); } } }
}
MCCUDA_HD_FN void feature_66(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_clay
    for (int n52 = 46; n52 > 0; n52--) { Pos o = p; { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 0), 256); if (!has_feature(l.biome(p), f)) continue; { place_ore(l, r, p, 17, 33, 0.0f); } } }
}
MCCUDA_HD_FN void feature_67(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_gold_extra
    for (int n53 = 50; n53 > 0; n53--) { Pos o = p; { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, 32, 256); if (!has_feature(l.biome(p), f)) continue; { place_ore(l, r, p, 9, 9, 0.0f); } } }
}
MCCUDA_HD_FN void feature_72(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_emerald
    for (int n56 = 100; n56 > 0; n56--) { Pos o = p; { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_trapezoid(r, -16, 480, 0); if (!has_feature(l.biome(p), f)) continue; { place_ore(l, r, p, 18, 3, 0.0f); } } }
}
MCCUDA_HD_FN void feature_83(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_infested
    for (int n71 = 14; n71 > 0; n71--) { Pos o = p; { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 0), 63); if (!has_feature(l.biome(p), f)) continue; { place_ore(l, r, p, 19, 9, 0.0f); } } }
}
MCCUDA_HD_FN void feature_212(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_magma
    for (int n197 = 4; n197 > 0; n197--) { Pos o = p; { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, 27, 36); if (!has_feature(l.biome(p), f)) continue; { place_ore(l, r, p, 20, 33, 0.0f); } } }
}
MCCUDA_HD_FN void feature_214(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_gold_deltas
    for (int n199 = 20; n199 > 0; n199--) { Pos o = p; { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 10), (l.low + l.height - 1 - 10)); if (!has_feature(l.biome(p), f)) continue; { place_ore(l, r, p, 21, 10, 0.0f); } } }
}
MCCUDA_HD_FN void feature_215(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_quartz_deltas
    for (int n200 = 32; n200 > 0; n200--) { Pos o = p; { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 10), (l.low + l.height - 1 - 10)); if (!has_feature(l.biome(p), f)) continue; { place_ore(l, r, p, 22, 14, 0.0f); } } }
}
MCCUDA_HD_FN void feature_217(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_soul_sand
    for (int n202 = 12; n202 > 0; n202--) { Pos o = p; { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 0), 31); if (!has_feature(l.biome(p), f)) continue; { place_ore(l, r, p, 23, 12, 0.0f); } } }
}
MCCUDA_HD_FN void feature_218(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_gravel_nether
    for (int n203 = 2; n203 > 0; n203--) { Pos o = p; { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, 5, 41); if (!has_feature(l.biome(p), f)) continue; { place_ore(l, r, p, 24, 33, 0.0f); } } }
}
MCCUDA_HD_FN void feature_219(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_blackstone
    for (int n204 = 2; n204 > 0; n204--) { Pos o = p; { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, 5, 31); if (!has_feature(l.biome(p), f)) continue; { place_ore(l, r, p, 25, 33, 0.0f); } } }
}
MCCUDA_HD_FN void feature_220(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_gold_nether
    for (int n205 = 10; n205 > 0; n205--) { Pos o = p; { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 10), (l.low + l.height - 1 - 10)); if (!has_feature(l.biome(p), f)) continue; { place_ore(l, r, p, 21, 10, 0.0f); } } }
}
MCCUDA_HD_FN void feature_221(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_quartz_nether
    for (int n206 = 16; n206 > 0; n206--) { Pos o = p; { Pos p = o; p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 10), (l.low + l.height - 1 - 10)); if (!has_feature(l.biome(p), f)) continue; { place_ore(l, r, p, 22, 14, 0.0f); } } }
}
MCCUDA_HD_FN void feature_222(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_ancient_debris_large
    p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_trapezoid(r, 8, 24, 0); if (!has_feature(l.biome(p), f)) return; { place_scattered_ore(l, r, p, 26, 3, 1.0f); } 
}
MCCUDA_HD_FN void feature_223(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {   // ore_debris_small
    p.x += r.next_int(16); p.z += r.next_int(16); p.y = height_uniform(r, (l.low + 8), (l.low + l.height - 1 - 8)); if (!has_feature(l.biome(p), f)) return; { place_scattered_ore(l, r, p, 26, 2, 1.0f); } 
}

MCCUDA_HD_FN void run_feature(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {
    switch (f) {
    case 18: feature_18(l, r, f, p); break;
    case 19: feature_19(l, r, f, p); break;
    case 20: feature_20(l, r, f, p); break;
    case 21: feature_21(l, r, f, p); break;
    case 22: feature_22(l, r, f, p); break;
    case 23: feature_23(l, r, f, p); break;
    case 24: feature_24(l, r, f, p); break;
    case 25: feature_25(l, r, f, p); break;
    case 26: feature_26(l, r, f, p); break;
    case 27: feature_27(l, r, f, p); break;
    case 28: feature_28(l, r, f, p); break;
    case 29: feature_29(l, r, f, p); break;
    case 30: feature_30(l, r, f, p); break;
    case 31: feature_31(l, r, f, p); break;
    case 32: feature_32(l, r, f, p); break;
    case 33: feature_33(l, r, f, p); break;
    case 34: feature_34(l, r, f, p); break;
    case 35: feature_35(l, r, f, p); break;
    case 36: feature_36(l, r, f, p); break;
    case 37: feature_37(l, r, f, p); break;
    case 38: feature_38(l, r, f, p); break;
    case 39: feature_39(l, r, f, p); break;
    case 40: feature_40(l, r, f, p); break;
    case 41: feature_41(l, r, f, p); break;
    case 42: feature_42(l, r, f, p); break;
    case 43: feature_43(l, r, f, p); break;
    case 44: feature_44(l, r, f, p); break;
    case 45: feature_45(l, r, f, p); break;
    case 46: feature_46(l, r, f, p); break;
    case 47: feature_47(l, r, f, p); break;
    case 48: feature_48(l, r, f, p); break;
    case 49: feature_49(l, r, f, p); break;
    case 50: feature_50(l, r, f, p); break;
    case 51: feature_51(l, r, f, p); break;
    case 52: feature_52(l, r, f, p); break;
    case 53: feature_53(l, r, f, p); break;
    case 54: feature_54(l, r, f, p); break;
    case 55: feature_55(l, r, f, p); break;
    case 56: feature_56(l, r, f, p); break;
    case 57: feature_57(l, r, f, p); break;
    case 58: feature_58(l, r, f, p); break;
    case 59: feature_59(l, r, f, p); break;
    case 60: feature_60(l, r, f, p); break;
    case 61: feature_61(l, r, f, p); break;
    case 62: feature_62(l, r, f, p); break;
    case 63: feature_63(l, r, f, p); break;
    case 64: feature_64(l, r, f, p); break;
    case 66: feature_66(l, r, f, p); break;
    case 67: feature_67(l, r, f, p); break;
    case 72: feature_72(l, r, f, p); break;
    case 83: feature_83(l, r, f, p); break;
    case 212: feature_212(l, r, f, p); break;
    case 214: feature_214(l, r, f, p); break;
    case 215: feature_215(l, r, f, p); break;
    case 217: feature_217(l, r, f, p); break;
    case 218: feature_218(l, r, f, p); break;
    case 219: feature_219(l, r, f, p); break;
    case 220: feature_220(l, r, f, p); break;
    case 221: feature_221(l, r, f, p); break;
    case 222: feature_222(l, r, f, p); break;
    case 223: feature_223(l, r, f, p); break;
    }
}

} // namespace mccuda
