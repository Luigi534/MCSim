#pragma once
// The pieces buildings are made of, as tools/compile_structures.py converted them from the game: a view of one block of memory, the same on
// the processor and on the card.
#include "mccuda/math_utils.hpp"
#include <cstdint>

namespace mccuda {

struct PieceInfo { int32_t size[3], first_block, blocks, palettes, first_joint, joints, first_mark, marks; };
struct PieceCell { uint8_t x, y, z, kind; uint16_t state; };                            // in the order the game places them
enum PieceCellKind : uint8_t { CELL_HAS_NBT = 1, CELL_IS_JIGSAW = 2, CELL_IS_MARK = 4 };
struct PieceJoint {                                                                     // a jigsaw block
    uint8_t x, y, z, front, top, rollable, unused[2];
    uint16_t name, target, pool, final_state;
    int16_t placement_priority, selection_priority;
};
struct PieceMark { uint8_t x, y, z, kind; };                                            // a structure block that asks for something
struct PoolInfo { int32_t first, count, fallback, tallest; };                           // count -1: a name no pool has
enum PoolElementKind { ELEMENT_EMPTY, ELEMENT_PIECES, ELEMENT_FEATURE };
struct PoolElement { int32_t kind, rigid, first, parts; };                              // first: a part, or the number of the feature
struct PoolPart { uint16_t piece; int16_t processors; uint16_t legacy; };

struct StructureData {
    const PieceInfo* pieces = nullptr;
    const PieceCell* cells;
    const PieceJoint* joints;
    const PieceMark* marks;
    const PoolInfo* pools;
    const uint16_t* weighted;                                                           // each element as many times as it weighs
    const PoolElement* elements;
    const PoolPart* parts;

    static constexpr int32_t MAGIC = 0x4D435354;
    // base: the file, wherever it now is; head: its first bytes, where they can be read
    static bool view(StructureData& d, const char* base, const int32_t* head) {
        if (head[0] != MAGIC) return false;
        auto at = [&](int i) { return base + head[2 + i]; };
        d.pieces = reinterpret_cast<const PieceInfo*>(at(0)); d.cells = reinterpret_cast<const PieceCell*>(at(1));
        d.joints = reinterpret_cast<const PieceJoint*>(at(2)); d.marks = reinterpret_cast<const PieceMark*>(at(3));
        d.pools = reinterpret_cast<const PoolInfo*>(at(4)); d.weighted = reinterpret_cast<const uint16_t*>(at(5));
        d.elements = reinterpret_cast<const PoolElement*>(at(6)); d.parts = reinterpret_cast<const PoolPart*>(at(7));
        return true;
    }
};
static_assert(sizeof(PieceCell) == 6 && sizeof(PieceJoint) == 20 && sizeof(PoolPart) == 6 && sizeof(PieceInfo) == 40, "as tools/compile_structures.py writes them");

} // namespace mccuda
