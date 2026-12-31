// Made by tools/compile_structures.py from the game's data: do not edit
#pragma once
#include "mccuda/structure_starts.hpp"

namespace mccuda {

enum StartKind : int { START_JIGSAW = 0, START_DESERT_PYRAMID = 1, START_JUNGLE_TEMPLE = 2, START_SWAMP_HUT = 3, START_IGLOO = 4, START_OCEAN_RUIN = 5, START_SHIPWRECK = 6, START_BURIED_TREASURE = 7, START_OCEAN_MONUMENT = 8, START_WOODLAND_MANSION = 9, START_MINESHAFT = 10, START_FORTRESS = 11, START_NETHER_FOSSIL = 12, START_END_CITY = 13, START_STRONGHOLD = 14, START_RUINED_PORTAL = 15 };

inline const int SHIPS_BEACHED[11] = {620, 612, 610, 608, 606, 604, 602, 621, 607, 605, 603};
inline const int SHIPS_OCEAN[20] = {620, 618, 616, 614, 612, 610, 608, 606, 604, 602, 621, 619, 617, 615, 613, 611, 609, 607, 605, 603};
inline const int IGLOO_PIECES[3] = {563, 562, 561};

enum PortalPlace : int { PORTAL_ON_LAND_SURFACE = 0, PORTAL_PARTLY_BURIED = 1, PORTAL_ON_OCEAN_FLOOR = 2, PORTAL_IN_MOUNTAIN = 3, PORTAL_UNDERGROUND = 4, PORTAL_IN_NETHER = 5 };
inline const int PORTAL_PIECES[13] = {592, 594, 595, 596, 597, 598, 599, 600, 601, 593, 589, 590, 591};       // ten, then the three giants
constexpr int PORTAL_SETUPS = 9;
inline const PortalSetup PORTAL_SETUP[PORTAL_SETUPS] = {
    {34, 4, 1.0f, 0.5f},
    {34, 0, 0.0f, 0.5f},
    {35, 1, 0.0f, 1.0f},
    {36, 0, 0.0f, 1.0f},
    {37, 3, 1.0f, 0.5f},
    {37, 0, 0.0f, 0.5f},
    {38, 5, 0.0f, 1.0f},
    {39, 2, 0.0f, 1.0f},
    {40, 2, 0.0f, 1.0f},
};

constexpr int STRUCTURES = 52;
inline const StructureInfo STRUCTURE_INFO[STRUCTURES] = {
    {"abandoned_camp_bamboo_jungle", START_JIGSAW, {0x2ull, 0x0ull}, 18, -1, 0, 1, 1, 0, 4, 0},
    {"abandoned_camp_birch_forest", START_JIGSAW, {0x10ull, 0x0ull}, 19, -1, 0, 1, 1, 0, 4, 1},
    {"abandoned_camp_cherry_grove", START_JIGSAW, {0x20ull, 0x0ull}, 20, -1, 0, 1, 1, 0, 4, 2},
    {"abandoned_camp_dappled_forest", START_JIGSAW, {0x100ull, 0x0ull}, 21, -1, 0, 1, 1, 0, 4, 3},
    {"abandoned_camp_flower_forest", START_JIGSAW, {0x200000ull, 0x0ull}, 22, -1, 0, 1, 1, 0, 4, 4},
    {"abandoned_camp_forest", START_JIGSAW, {0x400000ull, 0x0ull}, 23, -1, 0, 1, 1, 0, 4, 5},
    {"abandoned_camp_meadow", START_JIGSAW, {0x400000000ull, 0x0ull}, 24, -1, 0, 1, 1, 0, 4, 6},
    {"abandoned_camp_old_growth_birch_forest", START_JIGSAW, {0x4000000000ull, 0x0ull}, 25, -1, 0, 1, 1, 0, 4, 7},
    {"abandoned_camp_old_growth_pine_taiga", START_JIGSAW, {0x8000000000ull, 0x0ull}, 26, -1, 0, 1, 1, 0, 4, 8},
    {"abandoned_camp_old_growth_spruce_taiga", START_JIGSAW, {0x10000000000ull, 0x0ull}, 27, -1, 0, 1, 1, 0, 4, 9},
    {"abandoned_camp_pale_garden", START_JIGSAW, {0x20000000000ull, 0x0ull}, 28, -1, 0, 1, 1, 0, 4, 10},
    {"abandoned_camp_savanna", START_JIGSAW, {0x100000000000ull, 0x0ull}, 29, -1, 0, 1, 1, 0, 4, 11},
    {"abandoned_camp_snowy_taiga", START_JIGSAW, {0x4000000000000ull, 0x0ull}, 30, -1, 0, 1, 1, 0, 4, 12},
    {"abandoned_camp_sparse_jungle", START_JIGSAW, {0x10000000000000ull, 0x0ull}, 31, -1, 0, 1, 1, 0, 4, 13},
    {"abandoned_camp_swamp", START_JIGSAW, {0x200000000000000ull, 0x0ull}, 32, -1, 0, 1, 1, 0, 4, 14},
    {"abandoned_camp_taiga", START_JIGSAW, {0x400000000000000ull, 0x0ull}, 33, -1, 0, 1, 1, 0, 4, 15},
    {"abandoned_camp_windswept_forest", START_JIGSAW, {0x8000000000000000ull, 0x0ull}, 34, -1, 0, 1, 1, 0, 4, 16},
    {"abandoned_camp_wooded_badlands", START_JIGSAW, {0x0ull, 0x8ull}, 35, -1, 0, 1, 1, 0, 4, 17},
    {"ancient_city", START_JIGSAW, {0x800ull, 0x0ull}, 58, 12, -27, 1, 0, 0, 7, 0},
    {"bastion_remnant", START_JIGSAW, {0x4008001000000080ull, 0x0ull}, 88, -1, 33, 1, 0, 0, 4, 18},
    {"buried_treasure", START_BURIED_TREASURE, {0x800000000008ull, 0x0ull}, -1, -1, 0, 1, 0, 0, 3, 0},
    {"desert_pyramid", START_DESERT_PYRAMID, {0x8000ull, 0x0ull}, -1, -1, 0, 1, 0, 0, 4, 19},
    {"end_city", START_END_CITY, {0xc0000ull, 0x0ull}, -1, -1, 0, 1, 0, 0, 4, 20},
    {"fortress", START_FORTRESS, {0x4008001000000084ull, 0x0ull}, -1, -1, 0, 1, 0, 0, 7, 1},
    {"igloo", START_IGLOO, {0x7000000000000ull, 0x0ull}, -1, -1, 0, 1, 0, 0, 4, 21},
    {"jungle_pyramid", START_JUNGLE_TEMPLE, {0x40000002ull, 0x0ull}, -1, -1, 0, 1, 0, 0, 4, 22},
    {"mansion", START_WOODLAND_MANSION, {0x20000000200ull, 0x0ull}, -1, -1, 0, 1, 0, 0, 4, 23},
    {"mineshaft", START_MINESHAFT, {0xa7f7bfefffe1f77aull, 0x7ull}, -1, -1, 0, 1, 0, 0, 3, 1},
    {"mineshaft_mesa", START_MINESHAFT, {0x100001ull, 0x8ull}, -1, -1, 0, 1, 0, 1, 3, 2},
    {"monument", START_OCEAN_MONUMENT, {0x7400ull, 0x0ull}, -1, -1, 0, 1, 0, 0, 4, 24},
    {"nether_fossil", START_NETHER_FOSSIL, {0x8000000000000ull, 0x0ull}, -1, -1, 0, 1, 0, 0, 7, 2},
    {"ocean_ruin_cold", START_OCEAN_RUIN, {0x2000805440ull, 0x0ull}, -1, -1, 0, 1, 0, 0, 4, 25},
    {"ocean_ruin_warm", START_OCEAN_RUIN, {0x2000000080002000ull, 0x0ull}, -1, -1, 0, 1, 0, 0, 4, 26},
    {"pillager_outpost", START_JIGSAW, {0x423140425008020ull, 0x0ull}, 125, -1, 0, 1, 1, 0, 4, 27},
    {"ruined_portal", START_RUINED_PORTAL, {0x5859fc91e610318ull, 0x0ull}, -1, -1, 0, 1, 0, 0, 4, 28},
    {"ruined_portal_desert", START_RUINED_PORTAL, {0x8000ull, 0x0ull}, -1, -1, 0, 1, 0, 0, 4, 29},
    {"ruined_portal_jungle", START_RUINED_PORTAL, {0x10000040000002ull, 0x0ull}, -1, -1, 0, 1, 0, 0, 4, 30},
    {"ruined_portal_mountain", START_RUINED_PORTAL, {0x8062200421100021ull, 0xfull}, -1, -1, 0, 1, 0, 0, 4, 31},
    {"ruined_portal_nether", START_RUINED_PORTAL, {0x4008001000000084ull, 0x0ull}, -1, -1, 0, 1, 0, 0, 4, 32},
    {"ruined_portal_ocean", START_RUINED_PORTAL, {0x2000002080807440ull, 0x0ull}, -1, -1, 0, 1, 0, 0, 4, 33},
    {"ruined_portal_swamp", START_RUINED_PORTAL, {0x200000200000000ull, 0x0ull}, -1, -1, 0, 1, 0, 0, 4, 34},
    {"shipwreck", START_SHIPWRECK, {0x2000002080807440ull, 0x0ull}, -1, -1, 0, 1, 0, 0, 4, 35},
    {"shipwreck_beached", START_SHIPWRECK, {0x800000000008ull, 0x0ull}, -1, -1, 0, 1, 0, 1, 4, 36},
    {"stronghold", START_STRONGHOLD, {0xa7f7bfeffff1ff7bull, 0xfull}, -1, -1, 0, 1, 0, 0, 4, 37},
    {"swamp_hut", START_SWAMP_HUT, {0x200000000000000ull, 0x0ull}, -1, -1, 0, 1, 0, 0, 4, 38},
    {"trail_ruins", START_JIGSAW, {0x40401c040000000ull, 0x0ull}, 133, -1, -15, 1, 1, 0, 3, 3},
    {"trial_chambers", START_JIGSAW, {0xa7f7bfeffff1f77bull, 0xfull}, 139, -1, -40, 21, 0, 0, 3, 4},
    {"village_desert", START_JIGSAW, {0x8000ull, 0x0ull}, 194, -1, 0, 1, 1, 0, 4, 39},
    {"village_plains", START_JIGSAW, {0x40400000000ull, 0x0ull}, 205, -1, 0, 1, 1, 0, 4, 40},
    {"village_savanna", START_JIGSAW, {0x100000000000ull, 0x0ull}, 216, -1, 0, 1, 1, 0, 4, 41},
    {"village_snowy", START_JIGSAW, {0x1000000000000ull, 0x0ull}, 228, -1, 0, 1, 1, 0, 4, 42},
    {"village_taiga", START_JIGSAW, {0x400000000000000ull, 0x0ull}, 239, -1, 0, 1, 1, 0, 4, 43},
};
inline const BiomeMask MONUMENT_SURROUNDING = {0x2000082082807440ull, 0x0ull};

// The sets in alphabetical order, which is that of StructureSetKind except that the strongholds are among them
struct StructureSetInfo { const char* name; int count; int member[18]; int weight[18]; };
constexpr int STRUCTURE_SET_COUNT = 21;
inline const StructureSetInfo STRUCTURE_SET_INFO[STRUCTURE_SET_COUNT] = {
    {"abandoned_camp", 18, {0, 1, 2, 3, 4, 5, 6, 8, 7, 9, 10, 11, 12, 13, 14, 15, 16, 17}, {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}},
    {"ancient_cities", 1, {18}, {1}},
    {"buried_treasures", 1, {20}, {1}},
    {"desert_pyramids", 1, {21}, {1}},
    {"end_cities", 1, {22}, {1}},
    {"igloos", 1, {24}, {1}},
    {"jungle_temples", 1, {25}, {1}},
    {"mineshafts", 2, {27, 28}, {1, 1}},
    {"nether_complexes", 2, {23, 19}, {2, 3}},
    {"nether_fossils", 1, {30}, {1}},
    {"ocean_monuments", 1, {29}, {1}},
    {"ocean_ruins", 2, {31, 32}, {1, 1}},
    {"pillager_outposts", 1, {33}, {1}},
    {"ruined_portals", 7, {34, 35, 36, 40, 37, 39, 38}, {1, 1, 1, 1, 1, 1, 1}},
    {"shipwrecks", 2, {41, 42}, {1, 1}},
    {"strongholds", 1, {43}, {1}},
    {"swamp_huts", 1, {44}, {1}},
    {"trail_ruins", 1, {45}, {1}},
    {"trial_chambers", 1, {46}, {1}},
    {"villages", 5, {48, 47, 49, 50, 51}, {1, 1, 1, 1, 1}},
    {"woodland_mansions", 1, {26}, {1}},
};

} // namespace mccuda
