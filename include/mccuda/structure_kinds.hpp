#pragma once
// What the tables of buildings are made of (generated/structure_rules.hpp)
#include "mccuda/math_utils.hpp"
#include <cstdint>

namespace mccuda {

enum BuildingKind : uint8_t {
    BUILD_JIGSAW, BUILD_BURIED_TREASURE, BUILD_DESERT_PYRAMID, BUILD_END_CITY, BUILD_FORTRESS, BUILD_IGLOO, BUILD_JUNGLE_TEMPLE, BUILD_WOODLAND_MANSION, BUILD_MINESHAFT,
    BUILD_OCEAN_MONUMENT, BUILD_NETHER_FOSSIL, BUILD_OCEAN_RUIN, BUILD_RUINED_PORTAL, BUILD_SHIPWRECK, BUILD_STRONGHOLD, BUILD_SWAMP_HUT
};
enum Adaptation : uint8_t { ADAPT_NONE, ADAPT_BURY, ADAPT_BEARD_THIN, ADAPT_BEARD_BOX, ADAPT_ENCAPSULATE };     // of the ground to a building

struct StructureRule {
    BuildingKind kind;
    uint8_t step, index;                        // when it is placed: the step of the decorations, and its number in it
    Adaptation adapt;
    uint64_t biomes[2];
    int16_t pool, anchor, depth, low, high, reach, padding;     // of those made of jigsaws: anchor -1: none
    bool on_surface, grows, dry, aliases;
    int8_t first, variant;                      // the set-ups of a portal and how many; else 1: mesa, warm, beached
    float large, cluster;
};
struct SetRule {
    bool ring, triangular;
    uint8_t thinned;                            // how some of the places are left out
    int8_t avoids, avoided;                     // another set, and how many chunks away
    int16_t spacing, separation;
    int32_t salt;
    float frequency;
    int16_t first, count;                       // its structures
    uint8_t dims;                               // a bit for each dimension it may be in
};
struct SetEntry { int16_t structure, weight; };
enum PortalPlace : uint8_t { PORTAL_ON_LAND, PORTAL_PARTLY_BURIED, PORTAL_ON_OCEAN_FLOOR, PORTAL_IN_MOUNTAIN, PORTAL_UNDERGROUND, PORTAL_IN_NETHER };
struct PortalSetup { PortalPlace place; float air_pocket, moss; bool overgrown, vines, can_be_cold, blackstone; float weight; };

} // namespace mccuda
