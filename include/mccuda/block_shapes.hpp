#pragma once
// The collision boxes of a block where it stands: what it is, its state, and the neighbours it joins (fences, walls, panes, corners of stairs).
// Boxes are relative to the block. Shapes that need no neighbour come from the game itself (generated/shapes.hpp).
#include "mccuda/math_utils.hpp"
#include "mccuda/world.hpp"
#include "mccuda/generated/shapes.hpp"

namespace mccuda {

MCCUDA_HD int side_x(int d) { return d == 0 ? 1 : d == 1 ? -1 : 0; } // 0 east, 1 west, 2 south, 3 north
MCCUDA_HD int side_z(int d) { return d == 2 ? 1 : d == 3 ? -1 : 0; }
MCCUDA_HD int side_left(int d) { return d == 0 ? 3 : d == 1 ? 2 : d == 2 ? 0 : 1; } // Direction.getCounterClockWise

struct BlockShapes {
    const BaseWorldPool& pool; const WorldDeltaView& delta; const RegistryTables& reg;
    struct Other { int x, y, z; uint16_t id; uint8_t meta; };
    const Other* swapped; // as if this block were there
    MCCUDA_HD BlockShapes(const BaseWorldPool& p, const WorldDeltaView& d, const RegistryTables& r, const Other* o = nullptr) : pool(p), delta(d), reg(r), swapped(o) {}
    MCCUDA_HD uint16_t at(int x, int y, int z, uint8_t* m) const {
        if (swapped && swapped->x == x && swapped->y == y && swapped->z == z) { *m = swapped->meta; return swapped->id; }
        return world_get_block_and_meta(pool, delta, x, y, z, m);
    }
    MCCUDA_HD uint8_t kind(uint16_t id) const { return reg.blocks[id].shape_kind; }

    // BlockState.isFaceSturdy for the sides, seen from the block that joins; d: from that block to this one
    MCCUDA_HD bool sturdy(uint16_t id, uint8_t m, int d) const {
        const BlockProps& b = reg.blocks[id];
        switch (b.shape_kind) {
            case KIND_STAIR: return (m & 3) == (d ^ 1); // its back
            case KIND_SLAB: return (m & 3) == 2;
            case KIND_SNOW: return (m & 7) == 7;
            default: return (b.flags & BF_FULL_CUBE) || id == BlockId::SOUL_SAND || id == BlockId::MUD;
        }
    }
    MCCUDA_HD bool refuses(uint16_t id) const { // Block.isExceptionForConnection
        return (reg.blocks[id].flags & BF_LEAVES) || id == BlockId::BARRIER || id == BlockId::CARVED_PUMPKIN || id == BlockId::JACK_O_LANTERN ||
               id == BlockId::MELON || id == BlockId::PUMPKIN || id == BlockId::SHULKER_BOX || (id >= BlockId::WHITE_SHULKER_BOX && id <= BlockId::BLACK_SHULKER_BOX);
    }
    MCCUDA_HD bool joins(uint8_t me, int x, int y, int z, int d) const {
        uint8_t m = 0;
        const uint16_t id = at(x + side_x(d), y, z + side_z(d), &m);
        if (id == BlockId::AIR) return false;
        const uint8_t k = kind(id);
        if (k == KIND_GATE && me != KIND_PANE) return ((m & 3) < 2) != (d < 2);
        if (me == KIND_FENCE || me == KIND_NETHER_FENCE) { if (k == me) return true; }
        else if (k == KIND_WALL || k == KIND_PANE) return true;
        return !refuses(id) && sturdy(id, m, d);
    }
    // the bottom of a block covers the middle, or one arm (0..3), of the one below: WallBlock.isCovered
    MCCUDA_HD static bool covers(const AABB* b, int n, int arm) {
        for (int step = arm < 0 || arm > 3 ? 8 : 0; step < 9; ++step) { // a sixteenth at a time, from the edge to the middle: more than one box may do it
            float x0 = 0.4375f, x1 = 0.5625f, z0 = 0.4375f, z1 = 0.5625f;
            const float t0 = step == 8 ? 0.4375f : step * 0.0625f, t1 = step == 8 ? 0.5625f : t0 + 0.0625f;
            if (arm == 1) { x0 = t0; x1 = t1; } else if (arm == 0) { x0 = 1 - t1; x1 = 1 - t0; } else if (arm == 3) { z0 = t0; z1 = t1; } else if (arm == 2) { z0 = 1 - t1; z1 = 1 - t0; }
            bool full = false;
            for (int i = 0; i < n; ++i) full |= b[i].min_y <= 0 && b[i].min_x <= x0 && b[i].max_x >= x1 && b[i].min_z <= z0 && b[i].max_z >= z1;
            if (!full) return false;
        }
        return true;
    }
    // WallBlock.shouldRaisePost: a wall under a wall with a post has one too, so a pile of walls is settled from its top down
    MCCUDA_HD_FN bool post(int x, int y, int z) const {
        uint8_t m = 0;
        int walls = 0; // on top of this one
        uint16_t up = at(x, y + 1, z, &m);
        while (up != BlockId::AIR && kind(up) == KIND_WALL && walls < 24) up = at(x, y + ++walls + 1, z, &m);
        bool raised = false;
        for (int i = walls; i >= 0; --i) {
            if (raised) return true;
            bool arm[4], high[4];
            for (int d = 0; d < 4; ++d) arm[d] = joins(KIND_WALL, x, y + i, z, d);
            if (arm[0] != arm[1] || arm[2] != arm[3] || !(arm[0] || arm[2])) { raised = true; continue; }
            up = at(x, y + i + 1, z, &m);
            if (up == BlockId::AIR) continue;
            AABB b[MAX_BOXES];
            const int n = boxes(up, m & 0x7F, x, y + i + 1, z, b, false); // a wall there has no post, or this one would be raised already
            for (int d = 0; d < 4; ++d) high[d] = arm[d] && covers(b, n, d);
            if (!(high[0] && high[1]) && !(high[2] && high[3])) raised = covers(b, n, 4);
        }
        return raised;
    }

    MCCUDA_HD_FN int boxes(int x, int y, int z, AABB* o) const {
        uint8_t m = 0;
        const uint16_t id = at(x, y, z, &m);
        return id == BlockId::AIR ? 0 : boxes(id, m & 0x7F, x, y, z, o);
    }
    MCCUDA_HD_FN int boxes(uint16_t id, uint8_t m, int x, int y, int z, AABB* o) const { return boxes(id, m, x, y, z, o, kind(id) == KIND_WALL && post(x, y, z)); }
    MCCUDA_HD_FN int boxes(uint16_t id, uint8_t m, int x, int y, int z, AABB* o, bool raised) const {
        const BlockProps& b = reg.blocks[id];
        const uint8_t k = b.shape_kind;
        switch (k) {
            case KIND_BOX:
                if (!(b.flags & BF_HAS_COLLISION)) return 0;
                o[0] = {b.bb_min_x, b.bb_min_y, b.bb_min_z, b.bb_max_x, b.bb_max_y, b.bb_max_z};
                return 1;
            case KIND_TABLE: case KIND_SCAFFOLD: return table_boxes(id, m, o); // scaffolding: only from above, see player_body.hpp
            case KIND_BAMBOO: case KIND_SPIKE: { // BlockState.getOffset; the boxes are those of the block at 0, 0
                const float most = k == KIND_BAMBOO ? 0.25f : 0.125f;
                int64_t s = static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(x) * 3129871u)) ^ (z * 116129781LL);
                s = static_cast<int64_t>(static_cast<uint64_t>(s) * static_cast<uint64_t>(s) * 42317861ULL + static_cast<uint64_t>(s) * 11ULL) >> 16;
                const float dx = clampf(((s & 15) / 15.0f - 0.5f) * 0.5f, -most, most) + most, dz = clampf(((s >> 8 & 15) / 15.0f - 0.5f) * 0.5f, -most, most) + most;
                if (k == KIND_SPIKE) table_boxes(id, m, o); else o[0] = {b.bb_min_x, b.bb_min_y, b.bb_min_z, b.bb_max_x, b.bb_max_y, b.bb_max_z};
                o[0] = o[0].move(dx, 0, dz);
                return 1;
            }
            case KIND_POWDER: return 0; // a floor only to some: see player_body.hpp
            case KIND_SNOW:
                o[0] = {0, 0, 0, 1, (m & 7) * 0.125f, 1};
                return (m & 7) ? 1 : 0;
            case KIND_SLAB:
                o[0] = {0, (m & 3) == 1 ? 0.5f : 0.0f, 0, 1, (m & 3) == 0 ? 0.5f : 1.0f, 1};
                return 1;
            case KIND_GATE: { // meta: facing, 4 open
                if (m & 4) return 0;
                if ((m & 3) < 2) o[0] = {0.375f, 0, 0, 0.625f, 1.5f, 1}; else o[0] = {0, 0, 0.375f, 1, 1.5f, 0.625f};
                return 1;
            }
            case KIND_STAIR: {
                const int f = m & 3;
                const bool top = (m & 4) != 0;
                auto stair = [&](int d, int& facing) {
                    uint8_t q = 0;
                    const uint16_t i = at(x + side_x(d), y, z + side_z(d), &q);
                    facing = q & 3;
                    return i != BlockId::AIR && kind(i) == KIND_STAIR && ((q & 4) != 0) == top;
                };
                int g, h, shape = 0; // 1 outer, 2 inner
                bool left = false;
                if (stair(f, g) && (g < 2) != (f < 2) && !(stair(g ^ 1, h) && h == f)) { shape = 1; left = g == side_left(f); }
                else if (stair(f ^ 1, g) && (g < 2) != (f < 2) && !(stair(g, h) && h == f)) { shape = 2; left = g == side_left(f); }
                const float y0 = top ? 0.0f : 0.5f, y1 = y0 + 0.5f;
                o[0] = {0, 0.5f - y0, 0, 1, 1.0f - y0, 1};
                auto half = [&](int d) { return AABB{d == 0 ? 0.5f : 0.0f, y0, d == 2 ? 0.5f : 0.0f, d == 1 ? 0.5f : 1.0f, y1, d == 3 ? 0.5f : 1.0f}; };
                const int side = left ? side_left(f) : side_left(f) ^ 1;
                const AABB a = half(f), c = half(side);
                const AABB both = {fmaxf(a.min_x, c.min_x), y0, fmaxf(a.min_z, c.min_z), fminf(a.max_x, c.max_x), y1, fminf(a.max_z, c.max_z)};
                o[1] = shape == 1 ? both : a;
                if (shape != 2) return 2;
                const AABB back = half(f ^ 1);
                o[2] = {fmaxf(back.min_x, c.min_x), y0, fmaxf(back.min_z, c.min_z), fminf(back.max_x, c.max_x), y1, fminf(back.max_z, c.max_z)};
                return 3;
            }
            default: { // fences, walls, panes: a post and arms
                bool arm[4];
                for (int d = 0; d < 4; ++d) arm[d] = joins(k, x, y, z, d);
                const bool wall = k == KIND_WALL;
                const float half = wall ? 0.1875f : k == KIND_PANE ? 0.0625f : 0.125f, thick = wall ? 0.25f : half, high = k == KIND_PANE ? 1.0f : 1.5f;
                // cut into boxes the way BitSetDiscreteVoxelShape.forAllBoxes does: a body inside the shape stops at their edges
                int n = 0;
                const float a0 = 0.5f - half, a1 = 0.5f + half;
                const bool fat = wall && raised;
                const float p0 = fat ? 0.5f - thick : a0, p1 = fat ? 0.5f + thick : a1;
                if (fat || !wall || arm[0] || arm[1] || arm[2] || arm[3]) {
                    if (arm[1]) {
                        o[n++] = {0, 0, a0, arm[0] ? 1.0f : p1, high, a1};
                        if (fat) { o[n++] = {p0, 0, p0, p1, high, a0}; o[n++] = {p0, 0, a1, p1, high, p1}; }
                        if (arm[3]) o[n++] = {a0, 0, 0, a1, high, p0};
                        if (arm[2]) o[n++] = {a0, 0, p1, a1, high, 1};
                    } else if (fat) {
                        o[n++] = {p0, 0, p0, p1, high, p1};
                        if (arm[3]) o[n++] = {a0, 0, 0, a1, high, p0};
                        if (arm[2]) o[n++] = {a0, 0, p1, a1, high, 1};
                        if (arm[0]) o[n++] = {p1, 0, a0, 1, high, a1};
                    } else if (arm[0] && !arm[2] && !arm[3]) o[n++] = {a0, 0, a0, 1, high, a1};
                    else {
                        o[n++] = {a0, 0, arm[3] ? 0.0f : a0, a1, high, arm[2] ? 1.0f : a1};
                        if (arm[0]) o[n++] = {a1, 0, a0, 1, high, a1};
                    }
                }
                return n;
            }
        }
    }
};

} // namespace mccuda
