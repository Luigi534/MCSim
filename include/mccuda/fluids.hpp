#pragma once
// Water and lava that flow, and the news of a change that goes round the blocks: FlowingFluid, WaterFluid, LavaFluid, LiquidBlock, CollectingNeighborUpdater.
#include "mccuda/block_shapes.hpp"
#include "mccuda/state.hpp"

namespace mccuda {

struct Fluid {
    uint8_t type, amount; // 0 none, 1 water, 2 lava; amount 1..8
    bool source;
    MCCUDA_HD bool falling() const { return type && !source && amount == 8; }
    MCCUDA_HD bool operator==(const Fluid& o) const { return type == o.type && amount == o.amount && source == o.source; }
    MCCUDA_HD uint8_t meta() const { return source ? 0 : static_cast<uint8_t>(8 - amount + (falling() ? 8 : 0)); } // FlowingFluid.getLegacyLevel
};

struct Cell { uint16_t id; uint8_t meta; };

struct Fluids {
    const BaseWorldPool& pool; const WorldDeltaView& delta; const RegistryTables& reg;
    const bool fast_lava;
    struct News { int32_t x, y, z; Cell was, now; uint8_t step; }; // steps 0..5 neighborChanged, 6..11 updateShape
    static constexpr int DEEP = 48;
    News news[DEEP];
    int told = 0;

    MCCUDA_HD Fluids(const BaseWorldPool& p, const WorldDeltaView& d, const RegistryTables& r) : pool(p), delta(d), reg(r), fast_lava(d.dimension == mc::DIM_NETHER) {}

    // ---- what is there
    MCCUDA_HD Cell at(int x, int y, int z) const {
        Cell c{0, 0};
        c.id = world_get_block_and_meta(pool, delta, x, y, z, &c.meta);
        return c;
    }
    MCCUDA_HD static bool same(const Cell& a, const Cell& b) { return a.id == b.id && a.meta == b.meta; }
    MCCUDA_HD static bool liquid(uint16_t id) { return id == BlockId::WATER || id == BlockId::LAVA; } // LiquidBlock
    MCCUDA_HD Fluid fluid(const Cell& c) const {
        if (c.id == BlockId::AIR) return {0, 0, false};
        if (liquid(c.id)) {
            const uint8_t l = c.meta & 15, type = c.id == BlockId::WATER ? 1 : 2;
            return {type, static_cast<uint8_t>(l == 0 || l >= 8 ? 8 : 8 - l), l == 0};
        }
        if (block_is_waterlogged(reg.blocks[c.id], c.meta)) return {1, 8, true};
        return {0, 0, false};
    }
    MCCUDA_HD static Cell block_of(const Fluid& f) { return f.type == 0 ? Cell{BlockId::AIR, 0} : Cell{f.type == 1 ? BlockId::WATER : BlockId::LAVA, f.meta()}; }
    MCCUDA_HD int delay(int type) const { return type == 1 ? 5 : fast_lava ? 10 : 30; }
    MCCUDA_HD int loss(int type) const { return type == 1 || fast_lava ? 1 : 2; }
    MCCUDA_HD int reach(int type) const { return type == 1 || fast_lava ? 4 : 2; }
    MCCUDA_HD void ask(int x, int y, int z, int type, int wait) const { world_schedule_tick(delta, x, y, z, static_cast<uint16_t>(wait), type == 1 ? BTICK_FLUID : BTICK_LAVA); }

    // ---- a block changes, and its neighbours hear of it
    // LiquidBlock.shouldSpreadLiquid: what this fluid turns into where it stands, or air
    MCCUDA_HD uint16_t turns_into(int x, int y, int z, const Cell& c) const {
        if (c.id == BlockId::LAVA) {
            const bool soul = at(x, y - 1, z).id == BlockId::SOUL_SOIL;
            const int dx[5] = {0, 0, 0, -1, 1}, dy[5] = {1, 0, 0, 0, 0}, dz[5] = {0, -1, 1, 0, 0};
            for (int i = 0; i < 5; ++i) {
                const Cell n = at(x + dx[i], y + dy[i], z + dz[i]);
                if (fluid(n).type == 1) return c.meta == 0 ? BlockId::OBSIDIAN : BlockId::COBBLESTONE;
                if (soul && n.id == BlockId::BLUE_ICE) return BlockId::BASALT;
            }
        } else if (c.id == BlockId::WATER) {
            for (int d = 0; d < 4; ++d) if (at(x + side_x(d), y, z + side_z(d)).id == BlockId::BLUE_ICE) return BlockId::BRITTLE_ICE;
        }
        return BlockId::AIR;
    }
    // LiquidBlock.onPlace, and neighborChanged: true when it became something else
    MCCUDA_HD_FN bool settle(int x, int y, int z, const Cell& c) {
        const uint16_t to = turns_into(x, y, z, c);
        if (to == BlockId::AIR) { ask(x, y, z, c.id == BlockId::WATER ? 1 : 2, delay(c.id == BlockId::WATER ? 1 : 2)); return false; }
        world_set_block(pool, delta, x, y, z, to, 0);
        tell(x, y, z, c, {to, 0});
        return true;
    }
    MCCUDA_HD void tell(int x, int y, int z, const Cell& was, const Cell& now, uint8_t step = 0) { if (told < DEEP) news[told++] = {x, y, z, was, now, step}; }
    // Level.setBlockAndUpdate, inside a run of news
    MCCUDA_HD_FN void put(int x, int y, int z, const Cell& c) {
        const Cell was = at(x, y, z);
        if (!world_in_bounds(pool, x, y, z) || same(was, c)) return;
        world_set_block(pool, delta, x, y, z, c.id, c.meta);
        if (liquid(c.id) && settle(x, y, z, c)) return;
        tell(x, y, z, was, c);
    }
    // a fence, wall, pane or stair takes another state when `m` changes next to it
    MCCUDA_HD_FN bool rejoins(int x, int y, int z, const Cell& c, const News& m) const {
        const uint8_t k = reg.blocks[c.id].shape_kind;
        const bool above = m.y > y;
        if (k == KIND_WALL ? m.y < y : (k != KIND_STAIR && k != KIND_FENCE && k != KIND_NETHER_FENCE && k != KIND_PANE) || m.y != y) return false;
        if (same(m.was, m.now)) return false;
        const BlockShapes::Other before{m.x, m.y, m.z, m.was.id, m.was.meta};
        const BlockShapes a{pool, delta, reg}, b{pool, delta, reg, &before};
        AABB p[MAX_BOXES], q[MAX_BOXES];
        const int n = a.boxes(x, y, z, p);
        if (n != b.boxes(x, y, z, q)) return true;
        for (int i = 0; i < n; ++i) if (p[i].min_x != q[i].min_x || p[i].min_z != q[i].min_z || p[i].max_x != q[i].max_x || p[i].max_z != q[i].max_z || p[i].min_y != q[i].min_y) return true;
        if (!above) return false;
        const int u = a.boxes(x, y + 1, z, p), v = b.boxes(x, y + 1, z, q); // an arm under a block is a tall one
        for (int d = 0; d < 4; ++d) if (a.joins(KIND_WALL, x, y, z, d) && BlockShapes::covers(p, u, d) != BlockShapes::covers(q, v, d)) return true;
        return false;
    }
    MCCUDA_HD_FN void run() { // the last one told is heard first
        const int dx[12] = {-1, 1, 0, 0, 0, 0, -1, 1, 0, 0, 0, 0}, dy[12] = {0, 0, -1, 1, 0, 0, 0, 0, 0, 0, -1, 1}, dz[12] = {0, 0, 0, 0, -1, 1, 0, 0, -1, 1, 0, 0};
        while (told > 0) {
            News& m = news[told - 1];
            if (m.step == 12) { --told; continue; }
            const int s = m.step++, x = m.x + dx[s], y = m.y + dy[s], z = m.z + dz[s];
            const News heard = m;
            const Cell now = m.now, c = at(x, y, z);
            if (c.id == BlockId::AIR || !world_in_bounds(pool, x, y, z)) continue;
            if (s < 6) { if (liquid(c.id)) settle(x, y, z, c); else hears(x, y, z, c); }
            else {
                const Fluid f = fluid(c);
                if (f.type && (!liquid(c.id) || f.source || fluid(now).source)) ask(x, y, z, f.type, delay(f.type));
                if (reg.blocks[c.id].behavior_class == BEHAVIOR_FALLING) world_schedule_tick(delta, x, y, z, 2, BTICK_FALLING);
                if (rejoins(x, y, z, c, heard)) tell(x, y, z, c, c, 6);
            }
        }
    }
    MCCUDA_HD void change(int x, int y, int z, const Cell& c) { put(x, y, z, c); run(); }
    MCCUDA_HD void hears(int x, int y, int z, const Cell& c) const {
        const uint8_t b = reg.blocks[c.id].behavior_class;
        if (b == BEHAVIOR_FIRE) world_schedule_tick(delta, x, y, z, 30, BTICK_FIRE);
        else if (b == BEHAVIOR_REDSTONE_WIRE || b == BEHAVIOR_REDSTONE_TORCH || b == BEHAVIOR_TNT || b == BEHAVIOR_DOOR || b == BEHAVIOR_TRAPDOOR ||
                 c.id == BlockId::REPEATER || c.id == BlockId::COMPARATOR || c.id == BlockId::PISTON || c.id == BlockId::STICKY_PISTON ||
                 c.id == BlockId::REDSTONE_LAMP || c.id == BlockId::DISPENSER || c.id == BlockId::DROPPER || c.id == BlockId::OBSERVER)
            world_schedule_tick(delta, x, y, z, 1, BTICK_REDSTONE);
    }

    // ---- where a fluid can go
    // a side of a block's collision shape, 16 x 16; d: 0 east 1 west 2 south 3 north 4 up 5 down. False when it is a whole block.
    MCCUDA_HD_FN bool side(int x, int y, int z, const Cell& c, int d, uint16_t* rows) const {
        AABB b[MAX_BOXES];
        const int n = c.id == BlockId::AIR ? 0 : BlockShapes{pool, delta, reg}.boxes(c.id, c.meta & 0x7F, x, y, z, b);
        float edge = 0;
        for (int i = 0; i < n; ++i) {
            if (b[i].min_x <= 0 && b[i].min_y <= 0 && b[i].min_z <= 0 && b[i].max_x == 1 && b[i].max_y == 1 && b[i].max_z == 1) return false;
            if (d == 4 && b[i].max_y > edge) edge = b[i].max_y;
        }
        if (d == 4 && edge != 1) return true; // a fence reaches past the top of its block: no face there
        for (int i = 0; i < n; ++i) {
            const AABB& a = b[i];
            const bool on = d == 0 ? a.max_x == 1 : d == 1 ? a.min_x == 0 : d == 2 ? a.max_z == 1 : d == 3 ? a.min_z == 0 : d == 4 ? a.max_y == 1 : a.min_y == 0;
            if (!on) continue;
            const float u0 = d < 2 ? a.min_z : a.min_x, u1 = d < 2 ? a.max_z : a.max_x, v0 = d < 4 ? a.min_y : a.min_z, v1 = d < 4 ? a.max_y : a.max_z;
            const int p = clampi(static_cast<int>(ceilf(u0 * 16 - 1e-3f)), 0, 16), q = clampi(static_cast<int>(floorf(u1 * 16 + 1e-3f)), 0, 16);
            const int r = clampi(static_cast<int>(ceilf(v0 * 16 - 1e-3f)), 0, 16), s = clampi(static_cast<int>(floorf(v1 * 16 + 1e-3f)), 0, 16);
            const uint16_t bits = q > p ? static_cast<uint16_t>(((1u << (q - p)) - 1u) << p) : 0;
            for (int v = r; v < s; ++v) rows[v] |= bits;
        }
        return true;
    }
    // FlowingFluid.canPassThroughWall, from a block to its neighbour on side d
    MCCUDA_HD_FN bool open(int d, int x, int y, int z, const Cell& from, int tx, int ty, int tz, const Cell& to) const {
        const bool a = from.id != BlockId::AIR && (reg.blocks[from.id].flags & BF_HAS_COLLISION), b = to.id != BlockId::AIR && (reg.blocks[to.id].flags & BF_HAS_COLLISION);
        if (!a && !b && reg.blocks[from.id].shape_kind == KIND_BOX && reg.blocks[to.id].shape_kind == KIND_BOX) return true;
        uint16_t rows[16] = {};
        if (!side(tx, ty, tz, to, d ^ 1, rows) || !side(x, y, z, from, d, rows)) return false;
        for (int v = 0; v < 16; ++v) if (rows[v] != 0xFFFF) return true;
        return false;
    }
    MCCUDA_HD bool holds_any(const Cell& c) const { return c.id == BlockId::AIR || (reg.blocks[c.id].flags & (BF_WASHED | BF_WATERLOGS | BF_KEEPS_DRY)); }
    MCCUDA_HD bool holds(const Cell& c, const Fluid& f) const {
        const uint32_t k = c.id == BlockId::AIR ? 0 : reg.blocks[c.id].flags;
        if (k & BF_KEEPS_DRY) return false;
        if (!(k & BF_WATERLOGS)) return true;
        return f.type == 1 && f.source && !(reg.blocks[c.id].shape_kind == KIND_SLAB && (c.meta & 3) == 2);
    }
    MCCUDA_HD bool maybe(int type, int d, int x, int y, int z, const Cell& from, int tx, int ty, int tz, const Cell& to) const { // canMaybePassThrough
        const Fluid f = fluid(to);
        return !(f.type == type && f.source) && holds_any(to) && open(d, x, y, z, from, tx, ty, tz, to);
    }
    MCCUDA_HD bool hole(int type, int x, int y, int z, const Cell& c) const { // isWaterHole
        const Cell below = at(x, y - 1, z);
        if (!(fluid(below).type == type || (holds_any(below) && holds(below, {static_cast<uint8_t>(type), 8, false})))) return false;
        return open(5, x, y, z, c, x, y - 1, z, below);
    }
    MCCUDA_HD bool firm(const Cell& c) const {
        if (c.id == BlockId::AIR) return false;
        return reg.blocks[c.id].flags & BF_FIRM;
    }
    MCCUDA_HD_FN Fluid next(int type, int x, int y, int z, const Cell& c) const { // getNewLiquid
        int most = 0, sources = 0;
        for (int d = 0; d < 4; ++d) {
            const int nx = x + side_x(d), nz = z + side_z(d);
            const Cell n = at(nx, y, nz);
            const Fluid f = fluid(n);
            if (f.type != type || !open(d, x, y, z, c, nx, y, nz, n)) continue;
            sources += f.source;
            if (f.amount > most) most = f.amount;
        }
        const uint8_t me = static_cast<uint8_t>(type);
        if (sources >= 2 && type == 1) {
            const Cell below = at(x, y - 1, z);
            const Fluid f = fluid(below);
            if (firm(below) || (f.type == type && f.source)) return {me, 8, true};
        }
        const Cell above = at(x, y + 1, z);
        if (fluid(above).type == type && open(4, x, y, z, c, x, y + 1, z, above)) return {me, 8, false};
        const int amount = most - loss(type);
        return amount <= 0 ? Fluid{0, 0, false} : Fluid{me, static_cast<uint8_t>(amount), false};
    }
    MCCUDA_HD bool gives_way(int x, int y, int z, const Fluid& was, const Fluid& to, bool down) const { // canBeReplacedWith
        if (was.type == 0) return true;
        if (was.type == 1) return down && to.type != 1;
        return to.type == 1 && (was.amount >= 4 || fluid(at(x, y + 1, z)).type == 2);
    }
    MCCUDA_HD_FN void enter(int x, int y, int z, bool down, const Fluid& f) { // spreadTo
        const Cell c = at(x, y, z);
        if (f.type == 2 && down && fluid(c).type == 1) { if (liquid(c.id)) change(x, y, z, {BlockId::STONE, 0}); return; }
        const uint32_t k = c.id == BlockId::AIR ? 0 : reg.blocks[c.id].flags;
        if (k & BF_KEEPS_DRY) return;
        if (k & BF_WATERLOGS) {
            if (!(c.meta & 0x80) && f.type == 1 && f.source) { change(x, y, z, {c.id, static_cast<uint8_t>(c.meta | 0x80)}); ask(x, y, z, 1, delay(1)); }
            return;
        }
        if (c.id != BlockId::AIR && !liquid(c.id)) change(x, y, z, {BlockId::AIR, 0});
        change(x, y, z, block_of(f));
    }
    // steps from (x, y, z), next to where the fluid is, to the nearest way down: getSlopeDistance, which ends up with the shortest path
    MCCUDA_HD_FN int slope(int type, int x, int y, int z) const {
        constexpr int R = 5, W = 2 * R + 1;
        uint8_t seen[W * W] = {}, line[W * W];
        int head = 0, tail = 0;
        line[tail++] = R * W + R;
        seen[R * W + R] = 1;
        const Fluid full{static_cast<uint8_t>(type), 8, false};
        for (int pass = 1; pass <= reach(type); ++pass) {
            for (const int end = tail; head < end; ++head) {
                const int q = line[head], cx = x + q % W - R, cz = z + q / W - R;
                const Cell c = at(cx, y, cz);
                for (int d = 0; d < 4; ++d) {
                    const int nx = cx + side_x(d), nz = cz + side_z(d), i = q + side_x(d) + W * side_z(d);
                    if (seen[i]) continue;
                    const Cell n = at(nx, y, nz);
                    if (!holds(n, full) || !maybe(type, d, cx, y, cz, c, nx, y, nz, n)) continue;
                    if (hole(type, nx, y, nz, n)) return pass;
                    seen[i] = 1;
                    line[tail++] = static_cast<uint8_t>(i);
                }
            }
        }
        return 1000;
    }
    MCCUDA_HD_FN void sideways(int type, int x, int y, int z, const Cell& c, const Fluid& f) { // spreadToSides
        if ((f.falling() ? 7 : f.amount - loss(type)) <= 0) return;
        const int order[4] = {3, 0, 2, 1}; // north east south west
        Fluid to[4];
        bool goes[4] = {};
        int lowest = 1000;
        for (int i = 0; i < 4; ++i) {
            const int d = order[i], nx = x + side_x(d), nz = z + side_z(d);
            const Cell n = at(nx, y, nz);
            if (!maybe(type, d, x, y, z, c, nx, y, nz, n)) continue;
            const Fluid g = next(type, nx, y, nz, n);
            if (!holds(n, g)) continue;
            const int far = hole(type, nx, y, nz, n) ? 0 : slope(type, nx, y, nz);
            if (far < lowest) for (int k = 0; k < 4; ++k) goes[k] = false;
            if (far <= lowest) {
                if (gives_way(nx, y, nz, fluid(n), g, false)) { goes[d] = true; to[d] = g; }
                lowest = far;
            }
        }
        const int turn[4] = {3, 2, 1, 0}; // north south west east
        for (int i = 0; i < 4; ++i) if (goes[turn[i]]) enter(x + side_x(turn[i]), y, z + side_z(turn[i]), false, to[turn[i]]);
    }
    MCCUDA_HD_FN void spread(int type, int x, int y, int z, const Cell& c, const Fluid& f) {
        const Cell below = at(x, y - 1, z);
        if (y > 0 && maybe(type, 5, x, y, z, c, x, y - 1, z, below)) {
            const Fluid g = next(type, x, y - 1, z, below);
            if (gives_way(x, y - 1, z, fluid(below), g, true) && holds(below, g)) {
                enter(x, y - 1, z, true, g);
                int sources = 0;
                for (int d = 0; d < 4; ++d) { const Fluid n = fluid(at(x + side_x(d), y, z + side_z(d))); sources += n.type == type && n.source; }
                if (sources >= 3) sideways(type, x, y, z, c, f);
                return;
            }
        }
        if (f.source || !hole(type, x, y, z, c)) sideways(type, x, y, z, c, f);
    }
    MCCUDA_HD_FN void tick(EnvState& env, int x, int y, int z, int type) {
        Cell c = at(x, y, z);
        Fluid f = fluid(c);
        if (f.type != type) return;
        if (!f.source) {
            const Fluid g = next(type, x, y, z, c);
            int wait = delay(type);
            if (type == 2 && g.type && !f.falling() && !g.falling() && env.rng.next_int(4) != 0) { // LavaFluid.getSpreadDelay: lava rises slowly
                const bool covered = fluid(at(x, y + 1, z)).type == 2;
                if (!covered && g.amount > f.amount) wait *= 4;
            }
            if (!g.type) { f = g; c = {BlockId::AIR, 0}; change(x, y, z, c); }
            else if (!(g == f)) { f = g; c = block_of(g); change(x, y, z, c); ask(x, y, z, type, wait); }
        }
        if (f.type) spread(type, x, y, z, c, f);
    }
};

MCCUDA_HD_FN void world_notify_neighbors(const BaseWorldPool& pool, const WorldDeltaView& delta, const RegistryTables& reg, int x, int y, int z) {
    Fluids w(pool, delta, reg);
    const Cell c = w.at(x, y, z);
    if (c.id != BlockId::AIR) {
        if (Fluids::liquid(c.id)) { if (w.settle(x, y, z, c)) { w.run(); return; } }
        else if (reg.blocks[c.id].behavior_class == BEHAVIOR_FALLING) world_schedule_tick(delta, x, y, z, 2, BTICK_FALLING);
        else w.hears(x, y, z, c);
    }
    w.tell(x, y, z, c, c);
    w.run();
}

} // namespace mccuda
