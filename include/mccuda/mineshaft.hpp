#pragma once
// The pieces of a mineshaft: their boxes and the draws of the dice, as MineshaftPieces of 26.4.1 makes them. The blocks are not placed yet.
// Processor side only for now.
#include "mccuda/features.hpp"
#include "mccuda/templates.hpp"
#include <cstdlib>
#include <vector>

namespace mccuda {

enum ShaftKind : int { SHAFT_ROOM, SHAFT_CORRIDOR, SHAFT_CROSSING, SHAFT_STAIRS };
enum ShaftWay : int { WAY_NORTH, WAY_SOUTH, WAY_WEST, WAY_EAST };
struct ShaftPiece { Box box; int kind, way, depth; bool rails, spiders; };

struct Mineshaft {
    std::vector<ShaftPiece> pieces;     // the room first, then in the order the game adds them
    LegacyRandomSource& r;

    bool free(const Box& b) const { for (const ShaftPiece& p : pieces) if (p.box.meets(b)) return false; return true; }
    static Box box(int x0, int y0, int z0, int x1, int y1, int z1, int x, int y, int z) { return {{x0 + x, y0 + y, z0 + z}, {x1 + x, y1 + y, z1 + z}}; }

    // A piece that starts at (x, y, z) going one way, and everything that grows out of it
    bool grow(int x, int y, int z, int way, int depth) {
        if (depth > 8 || std::abs(x - pieces[0].box.low.x) > 80 || std::abs(z - pieces[0].box.low.z) > 80) return false;
        ShaftPiece p{{}, SHAFT_CORRIDOR, way, depth + 1, false, false};
        int which = r.next_int(100);
        if (which >= 80) {
            int up = r.next_int(4) == 0 ? 6 : 2;
            p.kind = SHAFT_CROSSING;
            p.box = way == WAY_SOUTH ? box(-1, 0, 0, 3, up, 4, x, y, z) : way == WAY_WEST ? box(-4, 0, -1, 0, up, 3, x, y, z)
                  : way == WAY_EAST ? box(0, 0, -1, 4, up, 3, x, y, z) : box(-1, 0, -4, 3, up, 0, x, y, z);
            if (!free(p.box)) return false;
        } else if (which >= 70) {
            p.kind = SHAFT_STAIRS;
            p.box = way == WAY_SOUTH ? box(0, -5, 0, 2, 2, 8, x, y, z) : way == WAY_WEST ? box(-8, -5, 0, 0, 2, 2, x, y, z)
                  : way == WAY_EAST ? box(0, -5, 0, 8, 2, 2, x, y, z) : box(0, -5, -8, 2, 2, 0, x, y, z);
            if (!free(p.box)) return false;
        } else {
            int length = r.next_int(3) + 2;
            for (; length > 0; length--) {
                int n = length * 5;
                p.box = way == WAY_SOUTH ? box(0, 0, 0, 2, 2, n - 1, x, y, z) : way == WAY_WEST ? box(-(n - 1), 0, 0, 0, 2, 2, x, y, z)
                      : way == WAY_EAST ? box(0, 0, 0, n - 1, 2, 2, x, y, z) : box(0, 0, -(n - 1), 2, 2, 0, x, y, z);
                if (free(p.box)) break;
            }
            if (!length) return false;
            p.rails = r.next_int(3) == 0;
            p.spiders = !p.rails && r.next_int(23) == 0;
        }
        pieces.push_back(p);
        children(p);
        return true;
    }

    void children(const ShaftPiece p) {
        const Box& b = p.box;
        int x0 = b.low.x, y0 = b.low.y, z0 = b.low.z, x1 = b.high.x, z1 = b.high.z, depth = p.depth;
        if (p.kind == SHAFT_STAIRS) {
            if (p.way == WAY_NORTH) grow(x0, y0, z0 - 1, WAY_NORTH, depth);
            else if (p.way == WAY_SOUTH) grow(x0, y0, z1 + 1, WAY_SOUTH, depth);
            else if (p.way == WAY_WEST) grow(x0 - 1, y0, z0, WAY_WEST, depth);
            else grow(x1 + 1, y0, z0, WAY_EAST, depth);
        } else if (p.kind == SHAFT_CROSSING) {
            // three of the four ways out: all but the one it came from
            if (p.way != WAY_SOUTH) grow(x0 + 1, y0, z0 - 1, WAY_NORTH, depth);
            if (p.way == WAY_SOUTH) grow(x0 + 1, y0, z1 + 1, WAY_SOUTH, depth);
            if (p.way == WAY_WEST || p.way == WAY_EAST) grow(x0 + 1, y0, z1 + 1, WAY_SOUTH, depth);
            if (p.way != WAY_EAST) grow(x0 - 1, y0, z0 + 1, WAY_WEST, depth);
            if (p.way != WAY_WEST) grow(x1 + 1, y0, z0 + 1, WAY_EAST, depth);
            if (b.high.y - b.low.y + 1 > 3) {
                if (r.next_bits(1)) grow(x0 + 1, y0 + 3 + 1, z0 - 1, WAY_NORTH, depth);
                if (r.next_bits(1)) grow(x0 - 1, y0 + 3 + 1, z0 + 1, WAY_WEST, depth);
                if (r.next_bits(1)) grow(x1 + 1, y0 + 3 + 1, z0 + 1, WAY_EAST, depth);
                if (r.next_bits(1)) grow(x0 + 1, y0 + 3 + 1, z1 + 1, WAY_SOUTH, depth);
            }
        } else {
            int end = r.next_int(4);
            // the draw of the height comes after the piece's x and z are known, and before anything grows
            auto h = [&] { return y0 - 1 + r.next_int(3); };
            if (p.way == WAY_NORTH) {
                if (end <= 1) { int y = h(); grow(x0, y, z0 - 1, p.way, depth); }
                else if (end == 2) { int y = h(); grow(x0 - 1, y, z0, WAY_WEST, depth); }
                else { int y = h(); grow(x1 + 1, y, z0, WAY_EAST, depth); }
            } else if (p.way == WAY_SOUTH) {
                if (end <= 1) { int y = h(); grow(x0, y, z1 + 1, p.way, depth); }
                else if (end == 2) { int y = h(); grow(x0 - 1, y, z1 - 3, WAY_WEST, depth); }
                else { int y = h(); grow(x1 + 1, y, z1 - 3, WAY_EAST, depth); }
            } else if (p.way == WAY_WEST) {
                if (end <= 1) { int y = h(); grow(x0 - 1, y, z0, p.way, depth); }
                else if (end == 2) { int y = h(); grow(x0, y, z0 - 1, WAY_NORTH, depth); }
                else { int y = h(); grow(x0, y, z1 + 1, WAY_SOUTH, depth); }
            } else {
                if (end <= 1) { int y = h(); grow(x1 + 1, y, z0, p.way, depth); }
                else if (end == 2) { int y = h(); grow(x1 - 3, y, z0 - 1, WAY_NORTH, depth); }
                else { int y = h(); grow(x1 - 3, y, z1 + 1, WAY_SOUTH, depth); }
            }
            if (depth < 8) {
                if (p.way == WAY_WEST || p.way == WAY_EAST) {
                    for (int x = x0 + 3; x + 3 <= x1; x += 5) {
                        int s = r.next_int(5);
                        if (s == 0) grow(x, y0, z0 - 1, WAY_NORTH, depth + 1);
                        else if (s == 1) grow(x, y0, z1 + 1, WAY_SOUTH, depth + 1);
                    }
                } else {
                    for (int z = z0 + 3; z + 3 <= z1; z += 5) {
                        int s = r.next_int(5);
                        if (s == 0) grow(x0 - 1, y0, z, WAY_WEST, depth + 1);
                        else if (s == 1) grow(x1 + 1, y0, z, WAY_EAST, depth + 1);
                    }
                }
            }
        }
    }

    // The room at the start, and everything out of its four walls
    void start(int west, int north) {
        int x1 = west + 7 + r.next_int(6), y1 = 54 + r.next_int(6), z1 = north + 7 + r.next_int(6);
        pieces.push_back({{{west, 50, north}, {x1, y1, z1}}, SHAFT_ROOM, WAY_NORTH, 0, false, false});
        int sx = x1 - west + 1, sz = z1 - north + 1, space = y1 - 50 + 1 - 3 - 1;
        if (space <= 0) space = 1;
        for (int way = 0; way < 4; way++) {
            int span = way == WAY_NORTH || way == WAY_SOUTH ? sx : sz;
            for (int pos = 0; pos < span; pos += 4) {
                pos += r.next_int(span);
                if (pos + 3 > span) break;
                int y = 50 + r.next_int(space) + 1;
                if (way == WAY_NORTH) grow(west + pos, y, north - 1, way, 0);
                else if (way == WAY_SOUTH) grow(west + pos, y, z1 + 1, way, 0);
                else if (way == WAY_WEST) grow(west - 1, y, north + pos, way, 0);
                else grow(x1 + 1, y, north + pos, way, 0);
            }
        }
    }

    Box bounds() const { Box b = pieces[0].box; for (const ShaftPiece& p : pieces) b.add(p.box); return b; }
};

} // namespace mccuda
