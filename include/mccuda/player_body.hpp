#pragma once
// The player's body, tick by tick, in the order and the precision (double) of Minecraft 26.4.1:
//   Player.tick > LivingEntity.baseTick > LocalPlayer.aiStep > LivingEntity.aiStep > travel > Entity.move > effects of blocks > pose.
// Included by physics.hpp, after its block shapes and damage_player. Checked against the real game by verify/scenes.py.

namespace mccuda {
namespace body {

struct D3 { double x, y, z; };
struct Box {
    double x0, y0, z0, x1, y1, z1;
    MCCUDA_HD Box move(double x, double y, double z) const { return {x0 + x, y0 + y, z0 + z, x1 + x, y1 + y, z1 + z}; }
    MCCUDA_HD Box grow(double d) const { return {x0 - d, y0 - d, z0 - d, x1 + d, y1 + d, z1 + d}; }
    MCCUDA_HD Box expand(double x, double y, double z) const {
        return {x < 0 ? x0 + x : x0, y < 0 ? y0 + y : y0, z < 0 ? z0 + z : z0, x > 0 ? x1 + x : x1, y > 0 ? y1 + y : y1, z > 0 ? z1 + z : z1};
    }
    MCCUDA_HD bool meets(const Box& o) const { return x0 < o.x1 && x1 > o.x0 && y0 < o.y1 && y1 > o.y0 && z0 < o.z1 && z1 > o.z0; }
};
enum Pose : uint8_t { STANDING = 0, CROUCHING = 1, FLAT = 2 };

// Mth.sin / Mth.cos: a table of 65536 floats
MCCUDA_HD float table(int64_t i) {
    i &= 65535;
    if ((i & 16383) == 0) return i == 16384 ? 1.0f : i == 49152 ? -1.0f : 0.0f; // the quarters are exact in the game's table
    return static_cast<float>(sin(static_cast<double>(i) / 10430.378350470453));
}
MCCUDA_HD float msin(double r) {
    if (r < 0) return -table(static_cast<int64_t>(-r * 10430.378350470453 + 0.5));
    return table(static_cast<int64_t>(r * 10430.378350470453 + 0.5));
}
MCCUDA_HD float mcos(double r) { return table(static_cast<int64_t>((r < 0 ? -r : r) * 10430.378350470453 + 16384.0 + 0.5)); }

MCCUDA_HD float height_of(uint8_t pose) { return pose == STANDING ? 1.8f : pose == CROUCHING ? 1.5f : 0.6f; }
MCCUDA_HD float eye_of(uint8_t pose) { return pose == STANDING ? 1.62f : pose == CROUCHING ? 1.27f : 0.4f; }
MCCUDA_HD Box box_at(double x, double y, double z, uint8_t pose) {
    constexpr float half = 0.6f / 2.0f;
    return {x - half, y, z - half, x + half, y + height_of(pose), z + half};
}

// Where the body is and what it asks of the blocks it meets
struct World {
    const BaseWorldPool& pool; const WorldDeltaView& delta; const RegistryTables& reg;
    double feet; double fall; bool boots, shift; // powder snow is a floor to some

    MCCUDA_HD uint16_t at(int x, int y, int z, uint8_t* meta) const { return world_get_block_and_meta(pool, delta, x, y, z, meta); }
    MCCUDA_HD uint16_t at(int x, int y, int z) const { return world_get_block(pool, delta, x, y, z); }
    MCCUDA_HD const BlockProps& props(int x, int y, int z) const { return reg.blocks[at(x, y, z)]; }

    MCCUDA_HD int shapes(int x, int y, int z, Box* out) const {
        uint8_t meta = 0;
        const uint16_t id = at(x, y, z, &meta);
        if (id == BlockId::AIR) return 0;
        const BlockProps& b = reg.blocks[id];
        if (b.behavior_class == BEHAVIOR_POWDER_SNOW) {
            const double top = fall > 2.5 ? 0.9f : (boots && !shift && feet > y + 1.0 - 1e-5f) ? 1.0 : 0.0;
            out[0] = {double(x), double(y), double(z), x + 1.0, y + top, z + 1.0};
            return top > 0 ? 1 : 0;
        }
        if (b.shape_kind == KIND_SCAFFOLD && (shift || !(feet > y + 1.0 - 1e-5f))) return 0;
        AABB local[MAX_BOXES];
        const int n = BlockShapes{pool, delta, reg}.boxes(id, meta & 0x7Fu, x, y, z, local); // around 0: nothing lost to the size of the world
        for (int i = 0; i < n; ++i)
            out[i] = {x + double(local[i].min_x), y + double(local[i].min_y), z + double(local[i].min_z),
                      x + double(local[i].max_x), y + double(local[i].max_y), z + double(local[i].max_z)};
        return n;
    }

    // every box that meets `area`: f(box, x, y, z), until it says true
    template <class F> MCCUDA_HD bool each(const Box& area, F&& f) const {
        const int x0 = fast_floor_d(area.x0), x1 = fast_floor_d(area.x1), z0 = fast_floor_d(area.z0), z1 = fast_floor_d(area.z1);
        const int y0 = fast_floor_d(area.y0) - 1, y1 = fast_floor_d(area.y1); // fences reach up out of their block
        Box b[MAX_BOXES];
        for (int y = y0; y <= y1; ++y) for (int z = z0; z <= z1; ++z) for (int x = x0; x <= x1; ++x) {
            const int n = shapes(x, y, z, b);
            for (int i = 0; i < n; ++i) if (area.meets(b[i]) && f(b[i], x, y, z)) return true;
        }
        return false;
    }
    MCCUDA_HD bool free_of_blocks(const Box& a) const { return !each(a, [](const Box&, int, int, int) { return true; }); }

    // Shapes.collide on one axis (0 x, 1 y, 2 z). A body already inside a shape stops at the next edge of any of its boxes: VoxelShape.collideX
    MCCUDA_HD double slide(int axis, const Box& m, const Box& area, double d) const {
        constexpr double E = 1e-7;
        auto low = [axis](const Box& b) { return axis == 0 ? b.x0 : axis == 1 ? b.y0 : b.z0; };
        auto top = [axis](const Box& b) { return axis == 0 ? b.x1 : axis == 1 ? b.y1 : b.z1; };
        const double a = low(m), c = top(m);
        const int x0 = fast_floor_d(area.x0), x1 = fast_floor_d(area.x1), z0 = fast_floor_d(area.z0), z1 = fast_floor_d(area.z1);
        const int y0 = fast_floor_d(area.y0) - 1, y1 = fast_floor_d(area.y1);
        Box s[MAX_BOXES];
        for (int y = y0; y <= y1; ++y) for (int z = z0; z <= z1; ++z) for (int x = x0; x <= x1; ++x) {
            const int n = shapes(x, y, z, s);
            for (int i = 0; i < n; ++i) {
                const Box& b = s[i];
                if (!area.meets(b)) continue;
                if (fabs(d) < E) return 0;
                if (!((axis == 0 || (m.x0 + E < b.x1 && m.x1 - E >= b.x0)) && (axis == 1 || (m.y0 + E < b.y1 && m.y1 - E >= b.y0)) &&
                      (axis == 2 || (m.z0 + E < b.z1 && m.z1 - E >= b.z0)))) continue;
                const double lo = low(b), hi = top(b);
                for (int k = 0; k < 2 * n; ++k) {
                    const double g = k & 1 ? top(s[k >> 1]) : low(s[k >> 1]);
                    if (d > 0 && g >= lo && g < hi && g > c - E) d = fmin(d, g - c);
                    else if (d < 0 && g > lo && g <= hi && g <= a + E) d = fmax(d, g - a);
                }
            }
        }
        return d;
    }
    // Entity.collideWithShapes: y, then the longer of x and z
    MCCUDA_HD D3 slide(const D3& v, const Box& b, const Box& area) const {
        D3 r{0, 0, 0};
        if (v.y != 0) r.y = slide(1, b, area, v.y);
        const bool z_first = fabs(v.x) < fabs(v.z);
        for (int i = 0; i < 2; ++i) {
            if ((i == 0) == z_first) { if (v.z != 0) r.z = slide(2, b.move(r.x, r.y, r.z), area, v.z); }
            else if (v.x != 0) r.x = slide(0, b.move(r.x, r.y, r.z), area, v.x);
        }
        return r;
    }
    // Entity.collide, with the step up
    MCCUDA_HD D3 collide(const D3& v, const Box& b, bool on_ground, float step) const {
        if (v.x * v.x + v.y * v.y + v.z * v.z == 0) return v;
        const D3 r = slide(v, b, b.expand(v.x, v.y, v.z));
        const bool landed = v.y != r.y && v.y < 0;
        if (step <= 0 || !(landed || on_ground) || (v.x == r.x && v.z == r.z)) return r;
        const Box from = landed ? b.move(0, r.y, 0) : b;
        Box area = from.expand(v.x, step, v.z);
        if (!landed) area.y0 -= 1e-5f;
        const float skip = static_cast<float>(r.y);
        const double flat = r.x * r.x + r.z * r.z;
        float last = -1;
        for (;;) { // the heights worth trying, lowest first
            float next = 1e9f;
            each(area, [&](const Box& s, int, int, int) {
                for (int k = 0; k < 2; ++k) {
                    const float h = static_cast<float>((k ? s.y1 : s.y0) - from.y0);
                    if (h >= 0 && h != skip && h <= step && h > last && h < next) next = h;
                }
                return false;
            });
            if (next > step) return r;
            const D3 up = slide({v.x, next, v.z}, from, area);
            if (up.x * up.x + up.z * up.z > flat) return {up.x, up.y - (b.y0 - from.y0), up.z};
            last = next;
        }
    }

    // ---- fluids: kind 1 water, 2 lava, 0 none; amount of 8
    MCCUDA_HD int fluid(int x, int y, int z, int& amount, bool& falling) const {
        uint8_t meta = 0;
        const uint16_t id = at(x, y, z, &meta);
        amount = 0; falling = false;
        if (id == BlockId::AIR) return 0;
        const BlockProps& b = reg.blocks[id];
        const bool lava = b.behavior_class == BEHAVIOR_LAVA;
        if (!lava && !block_is_waterlogged(b, meta)) return 0;
        amount = 8;
        if (lava || b.behavior_class == BEHAVIOR_WATER) {
            falling = (meta & 8) != 0;
            if (!falling) amount = 8 - (meta & 7);
        }
        return lava ? 2 : 1;
    }
    MCCUDA_HD int fluid(int x, int y, int z) const { int a; bool f; return fluid(x, y, z, a, f); }
    MCCUDA_HD float surface(int x, int y, int z, int kind, int amount) const { return fluid(x, y + 1, z) == kind ? 1.0f : amount / 9.0f; }

    // FlowingFluid.getFlow
    MCCUDA_HD D3 flow(int x, int y, int z, int kind, int amount, bool falling) const {
        const float own = amount / 9.0f;
        double fx = 0, fz = 0;
        for (int i = 0; i < 4; ++i) {
            const int dx = i == 3 ? 1 : i == 2 ? -1 : 0, dz = i == 0 ? -1 : i == 1 ? 1 : 0;
            int a; bool f;
            const int k = fluid(x + dx, y, z + dz, a, f);
            if (k && k != kind) continue;
            float d = 0;
            if (!k) {
                if (!(props(x + dx, y, z + dz).flags & BF_HAS_COLLISION)) {
                    const int u = fluid(x + dx, y - 1, z + dz, a, f);
                    if (u == kind) d = own - (a / 9.0f - 0.8888889f);
                }
            } else d = own - a / 9.0f;
            fx += dx * d; fz += dz * d;
        }
        double fy = 0;
        if (falling) for (int i = 0; i < 4; ++i) {
            const int dx = i == 3 ? 1 : i == 2 ? -1 : 0, dz = i == 0 ? -1 : i == 1 ? 1 : 0;
            bool wall = false;
            for (int u = 0; u < 2; ++u) {
                const BlockProps& b = props(x + dx, y + u, z + dz);
                wall |= fluid(x + dx, y + u, z + dz) != kind && (b.flags & BF_FULL_CUBE) && b.behavior_class != BEHAVIOR_ICE;
            }
            if (!wall) continue;
            const double l = sqrt(fx * fx + fz * fz);
            if (l < 1e-5f) fx = fz = 0; else { fx /= l; fz /= l; }
            fy = -6;
            break;
        }
        const double l = sqrt(fx * fx + fy * fy + fz * fz);
        if (l < 1e-5f) return {0, 0, 0};
        return {fx / l, fy / l, fz / l};
    }
    MCCUDA_HD bool any_fluid(const Box& b) const {
        for (int y = fast_floor_d(b.y0); y < ceil(b.y1); ++y) for (int z = fast_floor_d(b.z0); z < ceil(b.z1); ++z)
            for (int x = fast_floor_d(b.x0); x < ceil(b.x1); ++x) if (fluid(x, y, z)) return true;
        return false;
    }
};

MCCUDA_HD bool chokes(uint16_t, const BlockProps& b) { return (b.flags & BF_CHOKES) != 0; }

struct Inside { bool web, berry, powder, honey, cactus, fire, lava, water, reset; float campfire; };

} // namespace body

MCCUDA_HD_FN void step_player_body(EnvState& env, const BaseWorldPool& pool, const WorldDeltaView& delta, const RegistryTables& reg,
                                   const SimConfig& cfg, const ActionInput& act)
{
    using namespace body;
    PlayerState& p = env.player;
    const bool shift_was = p.held_shift != 0, jump_was = p.held_jump != 0, shift = act.sneak != 0, jump = act.jump != 0;
    const bool boots = p.armor[3].count > 0 && p.armor[3].item_id == ItemId::LEATHER_BOOTS;
    World w{pool, delta, reg, p.y, p.fall_distance, boots, shift_was};
    auto bx = [&] { return fast_floor_d(p.x); };
    auto by = [&] { return fast_floor_d(p.y); };
    auto bz = [&] { return fast_floor_d(p.z); };
    auto fits = [&](uint8_t pose) { return w.free_of_blocks(box_at(p.x, p.y, p.z, pose).grow(-1e-7)); };

    // Entity.getOnPos: the block that carries the body, rather than the one under its middle
    auto on_pos = [&](float down, int& x, int& y, int& z) {
        if (p.has_support) {
            x = p.support_x; y = p.support_y; z = p.support_z;
            const uint16_t id = w.at(x, y, z);
            const BlockProps& b = reg.blocks[id];
            const bool wall = b.shape_kind == KIND_WALL || b.shape_kind == KIND_GATE; // fences keep their block down to 0.5; walls and gates always
            const bool tall = b.shape_kind == KIND_FENCE || b.shape_kind == KIND_NETHER_FENCE;
            if (!((tall && down <= 0.5f) || wall)) y = fast_floor_d(p.y - down);
        } else { x = bx(); y = fast_floor_d(p.y - down); z = bz(); }
    };
    auto below = [&]() -> uint16_t { int x, y, z; on_pos(0.500001f, x, y, z); return w.at(x, y, z); };
    // LivingEntity.onChangedBlock: Soul Speed and Frost Walker look at the ground when the body enters another block, or lands
    const int soul_level = p.armor[3].count > 0 ? get_enchant(p.armor[3], ENCH_SOUL_SPEED) : 0, frost = p.armor[3].count > 0 ? get_enchant(p.armor[3], ENCH_FROST_WALKER) : 0;
    auto changed_block = [&] {
        const uint16_t under = below();
        p.soul_speed_on = soul_level > 0 && p.riding_vehicle == 0 && !p.elytra_gliding &&
                          (under == BlockId::SOUL_SAND || under == BlockId::SOUL_SOIL || (p.soul_speed_on && !p.on_ground));
        if (frost > 0 && p.on_ground && p.riding_vehicle == 0) {
            const int r = frost + 2 < 16 ? frost + 2 : 16, y = by() - 1;
            for (int z = bz() - r; z <= bz() + r; ++z) for (int x = bx() - r; x <= bx() + r; ++x) {
                const double dx = x + 0.5 - p.x, dz = z + 0.5 - p.z;
                uint8_t m = 0;
                if (dx * dx + dz * dz < r * r && w.at(x, y, z, &m) == BlockId::WATER && (m & 0x7F) == 0 && w.at(x, y + 1, z) == BlockId::AIR)
                    world_set_block(pool, delta, x, y, z, BlockId::FROSTED_ICE, 0);
            }
        }
    };

    // ---------------------------------------------------------------- Entity.baseTick: fluids and their currents, swimming
    const bool underwater_was = p.eyes_in_water != 0;
    const bool powder_was = p.in_powder_snow != 0;
    p.in_powder_snow = 0;
    double depth[3] = {0, 0, 0};
    bool eyes[3] = {false, false, false};
    {
        const Box b = box_at(p.x, p.y, p.z, p.pose).grow(-0.001);
        const double eye = p.y + eye_of(p.pose);
        D3 sum[3] = {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}};
        int count[3] = {0, 0, 0};
        const int x1 = static_cast<int>(ceil(b.x1)) - 1, y1 = static_cast<int>(ceil(b.y1)) - 1, z1 = static_cast<int>(ceil(b.z1)) - 1;
        for (int x = fast_floor_d(b.x0); x <= x1; ++x) for (int y = fast_floor_d(b.y0); y <= y1; ++y) for (int z = fast_floor_d(b.z0); z <= z1; ++z) {
            int amount; bool falling;
            const int k = w.fluid(x, y, z, amount, falling);
            if (!k) continue;
            const float high = w.surface(x, y, z, k, amount);
            const double top = double(y) + high;
            if (top < b.y0) continue;
            if (x == bx() && z == bz() && eye >= y) {
                const bool lid = amount == 8 && !falling && (w.props(x, y + 1, z).flags & BF_FULL_CUBE);
                if (eye <= y + double(lid ? 1.0f : high)) eyes[k] = true;
            }
            depth[k] = fmax(top - p.y, depth[k]);
            D3 f = w.flow(x, y, z, k, amount, falling);
            if (depth[k] < 0.4) { f.x *= depth[k]; f.y *= depth[k]; f.z *= depth[k]; }
            sum[k].x += f.x; sum[k].y += f.y; sum[k].z += f.z; count[k]++;
        }
        D3 push{0, 0, 0};
        for (int k = 1; k <= 2; ++k) {
            const D3& s = sum[k];
            if (!count[k] || s.x * s.x + s.y * s.y + s.z * s.z < 1e-5f) continue;
            const double scale = (k == 1 ? 0.014 : p.dimension == 1 ? 0.007 : 0.0023333333333333335);
            const double one = 1.0 / count[k];
            push.x += s.x * one * scale; push.y += s.y * one * scale; push.z += s.z * one * scale;
        }
        const double l = sqrt(push.x * push.x + push.y * push.y + push.z * push.z), hx = p.vx + push.x, hz = p.vz + push.z;
        if (hx * hx + hz * hz < 9.0E-6 && l > 1e-5f && l < 0.0045000000000000005) {
            const double s = 0.0045000000000000005 / l;
            push.x *= s; push.y *= s; push.z *= s;
        }
        p.vx += push.x; p.vy += push.y; p.vz += push.z;
    }
    const bool in_water = depth[1] > 0, in_lava = depth[2] > 0;
    p.in_water = in_water; p.in_lava = in_lava; p.eyes_in_water = eyes[1];
    const bool riding = p.riding_vehicle != 0;
    if (p.swimming) p.swimming = p.sprinting && in_water && !riding;
    else p.swimming = p.sprinting && eyes[1] && !riding && w.fluid(bx(), by(), bz()) == 1;

    // ---------------------------------------------------------------- LivingEntity.baseTick: fire, walls, air
    if (p.fire_ticks > 0) {
        if (p.fire_ticks % 20 == 0 && !in_lava) damage_player(env, reg, 1.0f, true, true, false, mc::DMG_FIRE);
        p.fire_ticks--;
    }
    if (p.y < -64.0) damage_player(env, reg, 4.0f, true, false, false, mc::DMG_VOID);
    {
        const double ey = p.y + eye_of(p.pose);
        constexpr double half = static_cast<double>(0.6f * 0.8f) / 2;
        const Box eye{p.x - half, ey - 5e-7, p.z - half, p.x + half, ey + 5e-7, p.z + half};
        bool wall = false;
        for (int y = fast_floor_d(eye.y0); y <= fast_floor_d(eye.y1); ++y) for (int z = fast_floor_d(eye.z0); z <= fast_floor_d(eye.z1); ++z)
            for (int x = fast_floor_d(eye.x0); x <= fast_floor_d(eye.x1); ++x) {
                const uint16_t id = w.at(x, y, z);
                if (id == BlockId::AIR || !chokes(id, reg.blocks[id])) continue;
                Box s[MAX_BOXES];
                const int n = w.shapes(x, y, z, s);
                for (int i = 0; i < n; ++i) wall |= s[i].meets(eye);
            }
        if (wall) damage_player(env, reg, 1.0f, true, false, false, mc::DMG_SUFFOCATE);
    }
    if (eyes[1]) {
        if (p.effect_ticks[mc::EFF_WATER_BREATH] == 0) {
            const int resp = p.armor[0].count > 0 ? get_enchant(p.armor[0], ENCH_RESPIRATION) : 0;
            if (resp == 0 || env.rng.next_int(resp + 1) == 0) p.air_supply--;
            if (p.air_supply <= -20) {
                p.air_supply = 0;
                damage_player(env, reg, 2.0f, true, false, false, mc::DMG_DROWN);
            }
        } else p.air_supply = clampi(p.air_supply + 4, 0, mc::MAX_AIR_SUPPLY);
    } else if (p.air_supply < mc::MAX_AIR_SUPPLY) p.air_supply = clampi(p.air_supply + 4, -20, mc::MAX_AIR_SUPPLY);
    if (soul_level + frost > 0 || p.soul_speed_on) {
        if (p.last_x != bx() || p.last_y != by() || p.last_z != bz()) { p.last_x = bx(); p.last_y = by(); p.last_z = bz(); changed_block(); }
    }
    if (p.hurt_time > 0) p.hurt_time--;
    if (p.invuln_time > 0) p.invuln_time--;
    tick_effects(env, reg);
    if (p.health <= 0.0f) return;

    // ---------------------------------------------------------------- LocalPlayer.aiStep: what the keys may do
    p.sneaking = !p.swimming && !riding && fits(CROUCHING) && (shift_was || !fits(STANDING));
    p.held_shift = shift; p.held_jump = jump;
    w.shift = shift;
    {
        constexpr double side = static_cast<double>(0.6f) * 0.35;
        const double cx[4] = {-side, -side, side, side}, cz[4] = {side, -side, -side, side};
        for (int i = 0; i < 4 && !riding; ++i) { // moveTowardsClosestSpace
            const double x = p.x + cx[i], z = p.z + cz[i];
            const int ix = fast_floor_d(x), iz = fast_floor_d(z);
            auto stuck = [&](int qx, int qz) {
                const Box a = Box{double(qx), p.y, double(qz), qx + 1.0, p.y + height_of(p.pose), qz + 1.0}.grow(-1e-7);
                return w.each(a, [&](const Box&, int ax, int ay, int az) { const uint16_t id = w.at(ax, ay, az); return chokes(id, reg.blocks[id]); });
            };
            if (!stuck(ix, iz)) continue;
            const double fx = x - ix, fz = z - iz, far[4] = {fx, 1 - fx, fz, 1 - fz};
            const int dx[4] = {-1, 1, 0, 0}, dz[4] = {0, 0, -1, 1};
            int to = -1;
            for (int d = 0; d < 4; ++d) if ((to < 0 || far[d] < far[to]) && !stuck(ix + dx[d], iz + dz[d])) to = d;
            if (to >= 0) { if (dx[to]) p.vx = 0.1 * dx[to]; else p.vz = 0.1 * dz[to]; }
        }
    }
    const bool slowly = p.sneaking || (p.pose == FLAT && !p.elytra_gliding && !in_water);
    const bool fed = !cfg.enable_hunger || p.food_level > mc::SPRINT_MIN_FOOD, shallow = in_water && !underwater_was;
    if (!p.sprinting && act.forward > 0 && fed && !shallow && p.use_mode == 0 && (!p.elytra_gliding || eyes[1]) && (!slowly || eyes[1]) && act.sprint) p.sprinting = 1;
    if (p.sprinting) {
        if (p.swimming) { if (!fed || !in_water || (act.forward <= 0 && !p.on_ground && !shift)) p.sprinting = 0; }
        else if (!fed || shallow || act.forward <= 0 || (p.horizontal_collision && !p.minor_collision)) p.sprinting = 0;
    }
    auto climbable = [&] { return (w.props(bx(), by(), bz()).flags & BF_CLIMBABLE) != 0; };
    const bool wings = p.armor[1].count > 0 && p.armor[1].item_id == ItemId::ELYTRA && p.armor[1].damage < 431 && p.effect_ticks[mc::EFF_LEVITATION] == 0 && !riding;
    if (jump && !jump_was && !climbable() && !p.elytra_gliding && wings && !p.on_ground && !in_water && !in_lava) p.elytra_gliding = 1;
    if (in_water && shift) p.vy += -0.04f;

    // ---------------------------------------------------------------- LivingEntity.aiStep: input, jump
    if (p.no_jump_delay > 0) p.no_jump_delay--;
    if (p.vx * p.vx + p.vz * p.vz < 9.0E-6) p.vx = p.vz = 0;
    if (fabs(p.vy) < 0.003) p.vy = 0;

    float xxa = static_cast<float>(clampi(act.strafe, -1, 1)), zza = static_cast<float>(clampi(act.forward, -1, 1));
    if (xxa != 0 || zza != 0) {
        float l = sqrtf(xxa * xxa + zza * zza);
        float m = 0.98f;
        xxa = xxa / l * m; zza = zza / l * m;
        if (p.use_mode != 0) { xxa *= mc::ITEM_USE_SPEED_MULT; zza *= mc::ITEM_USE_SPEED_MULT; }
        if (slowly) {
            const int ss = p.armor[2].count > 0 ? get_enchant(p.armor[2], ENCH_SWIFT_SNEAK) : 0;
            const float s = fminf(static_cast<float>(0.3 + 0.15f * static_cast<double>(ss)), 1.0f);
            xxa *= s; zza *= s;
        }
        l = sqrtf(xxa * xxa + zza * zza); // modifyInputSpeedForSquareMovement
        const float ux = xxa * (1.0f / l), uz = zza * (1.0f / l), ax = fabsf(ux), az = fabsf(uz), t = az > ax ? ax / az : az / ax;
        const float go = fminf(l * sqrtf(1.0f + t * t), 1.0f);
        xxa = ux * go; zza = uz * go;
    }

    const float rad = p.yaw * static_cast<float>(3.14159265358979323846 / 180.0);
    const float sin_yaw = msin(rad), cos_yaw = mcos(rad);

    if (jump) {
        const double enough = p.on_ground ? 0.4 : 0.0;
        if (depth[1] > enough || depth[2] > enough) p.vy += 0.04f;
        else if (p.on_ground && p.no_jump_delay == 0) {
            const float here = w.props(bx(), by(), bz()).jump_factor, under = reg.blocks[below()].jump_factor;
            const float boost = p.effect_ticks[mc::EFF_JUMP_BOOST] > 0 ? 0.1f * (p.effect_amp[mc::EFF_JUMP_BOOST] + 1.0f) : 0.0f;
            const float power = 0.42f * (here == 1.0f ? under : here) + boost;
            if (power > 1e-5f) {
                p.vy = fmax(static_cast<double>(power), p.vy);
                if (p.sprinting) { p.vx += -sin_yaw * 0.2; p.vz += cos_yaw * 0.2; }
                p.exhaustion = clampf(p.exhaustion + (p.sprinting ? 0.2f : 0.05f), 0.0f, mc::MAX_EXHAUSTION);
            }
            p.no_jump_delay = 10;
        }
    } else p.no_jump_delay = 0;
    if (p.elytra_gliding && (!wings || p.on_ground)) p.elytra_gliding = 0;
    if (p.effect_ticks[mc::EFF_SLOW_FALLING] > 0 || p.effect_ticks[mc::EFF_LEVITATION] > 0) p.fall_distance = 0;

    // ---------------------------------------------------------------- speed (attributes)
    const uint16_t floor_id = below();
    double attribute = 0.1f;
    if (p.freeze_ticks > 0) attribute += static_cast<double>(-0.05f * (fminf(p.freeze_ticks, 140.0f) / 140.0f));
    if (p.soul_speed_on) attribute += 0.0405f + 0.0105f * (soul_level - 1);
    if (p.effect_ticks[mc::EFF_SPEED] > 0) attribute *= 1.0 + static_cast<double>(0.2f) * (p.effect_amp[mc::EFF_SPEED] + 1);
    if (p.effect_ticks[mc::EFF_SLOWNESS] > 0) attribute *= 1.0 + static_cast<double>(-0.15f) * (p.effect_amp[mc::EFF_SLOWNESS] + 1);
    if (p.sprinting) attribute *= 1.0 + static_cast<double>(0.3f);
    float speed = static_cast<float>(fmax(attribute, 0.0));
    if (p.riding_vehicle == 1) speed *= (in_water || reg.blocks[floor_id].behavior_class == BEHAVIOR_ICE) ? 1.85f : 0.45f;
    else if (p.riding_vehicle == 2) {
        const uint16_t rail = w.at(bx(), by(), bz());
        if (rail == BlockId::POWERED_RAIL || rail == BlockId::RAIL) speed *= 1.8f;
    }
    // ---------------------------------------------------------------- Entity.move
    const double from_x = p.x, from_y = p.y, from_z = p.z;
    D3 asked{0, 0, 0};
    double moved_y = 0;
    auto gravity = [&] { return p.effect_ticks[mc::EFF_SLOW_FALLING] > 0 && p.vy <= 0 ? 0.01 : 0.08; };
    auto accelerate = [&](float s) { // Entity.moveRelative
        double x = xxa, z = zza;
        const double l = x * x + z * z;
        if (l < 1e-7) return;
        if (l > 1.0) { const double r = sqrt(l); x /= r; z /= r; }
        x *= s; z *= s;
        p.vx += x * cos_yaw - z * sin_yaw;
        p.vz += z * cos_yaw + x * sin_yaw;
    };
    auto drops = [&](double dx, double dz, double h) { // Player.canFallAtLeast
        const Box b = box_at(p.x, p.y, p.z, p.pose);
        return w.free_of_blocks({b.x0 + 1e-7 + dx, b.y0 - h - 1e-7, b.z0 + 1e-7 + dz, b.x1 - 1e-7 + dx, b.y0, b.z1 - 1e-7 + dz});
    };
    auto move = [&] {
        w.feet = p.y; w.fall = p.fall_distance;
        D3 v{p.vx, p.vy, p.vz};
        if (p.stuck_x * p.stuck_x + p.stuck_y * p.stuck_y + p.stuck_z * p.stuck_z > 1e-7) {
            v.x *= p.stuck_x; v.y *= p.stuck_y; v.z *= p.stuck_z;
            p.stuck_x = p.stuck_y = p.stuck_z = 0;
            p.vx = p.vy = p.vz = 0;
        }
        constexpr float STEP = 0.6f;
        if (!(v.y > 0) && shift && (p.on_ground || (p.fall_distance < STEP && !drops(0, 0, STEP - p.fall_distance)))) { // maybeBackOffFromEdge
            const double sx = v.x > 0 ? 0.05 : -0.05, sz = v.z > 0 ? 0.05 : -0.05;
            while (v.x != 0 && drops(v.x, 0, STEP)) { if (fabs(v.x) <= 0.05) { v.x = 0; break; } v.x -= sx; }
            while (v.z != 0 && drops(0, v.z, STEP)) { if (fabs(v.z) <= 0.05) { v.z = 0; break; } v.z -= sz; }
            while (v.x != 0 && v.z != 0 && drops(v.x, v.z, STEP)) {
                if (fabs(v.x) <= 0.05) v.x = 0; else v.x -= sx;
                if (fabs(v.z) <= 0.05) v.z = 0; else v.z -= sz;
            }
        }
        asked = v;
        const D3 r = w.collide(v, box_at(p.x, p.y, p.z, p.pose), p.on_ground != 0, STEP);
        const double l = r.x * r.x + r.y * r.y + r.z * r.z;
        if (l > 1e-7 || v.x * v.x + v.y * v.y + v.z * v.z - l < 1e-7) { p.x += r.x; p.y += r.y; p.z += r.z; moved_y = r.y; }
        const bool hx = !(fabs(r.x - v.x) < 1e-5f), hz = !(fabs(r.z - v.z) < 1e-5f);
        p.horizontal_collision = hx || hz;
        p.vertical_collision = v.y != r.y;
        p.on_ground = p.vertical_collision && v.y < 0;
        w.feet = p.y;
        // checkSupportingBlock
        const bool lone = p.support_none != 0;
        if (p.on_ground) {
            Box t = box_at(p.x, p.y, p.z, p.pose);
            t.y1 = t.y0; t.y0 -= 1.0E-6;
            auto find = [&](const Box& a) {
                double best = 1e300; bool any = false; int sx = 0, sy = 0, sz = 0;
                w.each(a, [&](const Box&, int x, int y, int z) {
                    const double dx = x + 0.5 - p.x, dy = y + 0.5 - p.y, dz = z + 0.5 - p.z, d = dx * dx + dy * dy + dz * dz;
                    if (!any || d < best || (d == best && (sy != y ? sy < y : sz != z ? sz < z : sx < x))) { any = true; best = d; sx = x; sy = y; sz = z; }
                    return false;
                });
                p.has_support = any; p.support_x = sx; p.support_y = sy; p.support_z = sz;
                return any;
            };
            bool any = find(t);
            if (!any && !lone) any = find(t.move(-r.x, 0, -r.z));
            p.support_none = !any;
        } else { p.support_none = 0; p.has_support = 0; }
        // LocalPlayer.isHorizontalCollisionMinor
        p.minor_collision = 0;
        if (p.horizontal_collision) {
            const double ax = xxa * double(cos_yaw) - zza * double(sin_yaw), az = zza * double(cos_yaw) + xxa * double(sin_yaw);
            const double la = ax * ax + az * az, lr = r.x * r.x + r.z * r.z;
            if (!(la < 1e-5f) && !(lr < 1e-5f)) p.minor_collision = acos((ax * r.x + az * r.z) / sqrt(la * lr)) < 0.13962634f;
        }
        // restituteMovementAfterCollisions
        if (p.vertical_collision || p.horizontal_collision) {
            const double was = p.vy;
            if (hx) p.vx = 0;
            if (hz) p.vz = 0;
            if (p.vertical_collision) {
                int x, y, z;
                on_pos(0.2f, x, y, z);
                const uint8_t kind = w.props(x, y, z).behavior_class;
                double bounce = 0;
                if (p.on_ground && !(-was <= gravity()) && !shift) bounce = kind == BEHAVIOR_SLIME ? 1.0 : kind == BEHAVIOR_BED ? 0.75 : 0.0;
                if (bounce > 0) {
                    const double part = r.y / was;
                    p.vy = (part * gravity() - was) * (1.0 + part * (static_cast<double>(0.98f) - 1.0)) * bounce;
                } else p.vy = 0;
            }
        }
        // getBlockSpeedFactor
        const uint16_t here = w.at(bx(), by(), bz());
        float f = reg.blocks[here].speed_factor;
        if (here != BlockId::WATER && f == 1.0f) f = reg.blocks[below()].speed_factor;
        if (p.soul_speed_on || p.elytra_gliding) f = 1.0f;
        p.vx *= f; p.vz *= f;
    };

    // ---------------------------------------------------------------- travel
    const float pitch = p.pitch * static_cast<float>(3.14159265358979323846 / 180.0);
    const float look_x = msin(-rad) * mcos(pitch), look_y = -msin(pitch), look_z = mcos(-rad) * mcos(pitch);
    if (p.swimming) {
        const double lift = look_y < -0.2 ? 0.085 : 0.06;
        if (look_y <= 0 || jump || w.fluid(bx(), fast_floor_d(p.y + 1.0 - 0.1), bz())) p.vy += (look_y - p.vy) * lift;
    }
    auto in_air = [&] {
        const float slip = p.on_ground ? reg.blocks[below()].friction : 1.0f;
        accelerate(p.on_ground ? (slip > 0.6 ? speed * (0.21600002f / (slip * slip * slip)) : speed) : p.sprinting ? 0.025999999f : 0.02f);
        if (climbable()) {
            p.fall_distance = 0;
            p.vx = fmax(-double(0.15f), fmin(p.vx, double(0.15f)));
            p.vz = fmax(-double(0.15f), fmin(p.vz, double(0.15f)));
            p.vy = fmax(p.vy, -double(0.15f));
            if (p.vy < 0 && shift && w.at(bx(), by(), bz()) != BlockId::SCAFFOLDING) p.vy = 0;
        }
        move();
        const double g = gravity(); // weighed before the climb
        if ((p.horizontal_collision || jump) && (climbable() || (powder_was && boots))) p.vy = 0.2;
        if (p.effect_ticks[mc::EFF_LEVITATION] > 0) p.vy += (0.05 * (p.effect_amp[mc::EFF_LEVITATION] + 1) - p.vy) * 0.2;
        else p.vy -= g;
        const float drag = slip * 0.91f;
        p.vx *= drag; p.vy *= 0.98f; p.vz *= drag;
    };
    if (in_water || in_lava) {
        const bool falling = p.vy <= 0;
        const double old_y = p.y, g = gravity();
        auto sink = [&] { // getFluidFallingAdjustedMovement
            if (p.sprinting) return;
            p.vy = falling && fabs(p.vy - 0.005) >= 0.003 && fabs(p.vy - g / 16.0) < 0.003 ? -0.003 : p.vy - g / 16.0;
        };
        if (in_water) {
            float slow = p.sprinting ? 0.9f : 0.8f, push = 0.02f;
            float strider = p.armor[3].count > 0 ? get_enchant(p.armor[3], ENCH_DEPTH_STRIDER) / 3.0f : 0.0f;
            if (!p.on_ground) strider *= 0.5f;
            if (strider > 0) { slow += (0.54600006f - slow) * strider; push += (speed - push) * strider; }
            if (p.riding_vehicle == 1) push *= 1.85f;
            accelerate(push);
            move();
            if (p.horizontal_collision && climbable()) p.vy = 0.2;
            p.vx *= slow; p.vy *= 0.8f; p.vz *= slow;
            sink();
        } else {
            accelerate(0.02f);
            move();
            p.vx *= 0.5f; p.vz *= 0.5f;
            if (depth[2] > 0.4) p.vy *= 0.5f; else { p.vy *= 0.8f; sink(); }
            p.vy += -g / 4.0;
        }
        if ((jump || p.swimming) && p.horizontal_collision) { // jumpOutOfFluid
            const Box b = box_at(p.x, p.y, p.z, p.pose).move(p.vx, p.vy + 0.6f - p.y + old_y, p.vz);
            if (w.free_of_blocks(b) && !w.any_fluid(b)) p.vy = 0.3f;
        }
    } else if (p.elytra_gliding && climbable()) { in_air(); p.elytra_gliding = 0; }
    else if (p.elytra_gliding) {
        if (p.vy > -0.5 && p.fall_distance > 1.0) p.fall_distance = 1.0;
        const double before = sqrt(p.vx * p.vx + p.vz * p.vz);
        const double lh = sqrt(double(look_x) * look_x + double(look_z) * look_z), c = cos(double(pitch)), lift = c * c;
        p.vy += gravity() * (-1.0 + lift * 0.75);
        if (p.vy < 0 && lh > 0) { const double k = p.vy * -0.1 * lift; p.vx += look_x * k / lh; p.vy += k; p.vz += look_z * k / lh; }
        if (pitch < 0 && lh > 0) { const double k = before * -msin(pitch) * 0.04; p.vx += -look_x * k / lh; p.vy += k * 3.2; p.vz += -look_z * k / lh; }
        if (lh > 0) { p.vx += (look_x / lh * before - p.vx) * 0.1; p.vz += (look_z / lh * before - p.vz) * 0.1; }
        p.vx *= 0.99f; p.vy *= 0.98f; p.vz *= 0.99f;
        if (p.firework_boost_ticks > 0) { // FireworkRocketEntity.tick
            p.vx += look_x * 0.1 + (look_x * 1.5 - p.vx) * 0.5;
            p.vy += look_y * 0.1 + (look_y * 1.5 - p.vy) * 0.5;
            p.vz += look_z * 0.1 + (look_z * 1.5 - p.vz) * 0.5;
        }
        move();
        if (p.horizontal_collision) {
            const float hurt = static_cast<float>((before - sqrt(p.vx * p.vx + p.vz * p.vz)) * 10.0 - 3.0);
            if (hurt > 0) damage_player(env, reg, hurt, true, false);
        }
    } else in_air();

    // worlds with an edge
    {
        const double x0 = world_min_x(pool, 0.5f), x1 = world_max_x(pool, 0.5f), z0 = world_min_z(pool, 0.5f), z1 = world_max_z(pool, 0.5f);
        if (p.x < x0) { p.x = x0; p.vx = 0; }
        if (p.x > x1) { p.x = x1; p.vx = 0; }
        if (p.z < z0) { p.z = z0; p.vz = 0; }
        if (p.z > z1) { p.z = z1; p.vz = 0; }
    }

    // ---------------------------------------------------------------- Entity.applyEffectsFromBlocks
    int ex, ey, ez;
    on_pos(0.2f, ex, ey, ez);
    const uint16_t stood = w.at(ex, ey, ez);
    const uint8_t stood_kind = reg.blocks[stood].behavior_class;
    if (p.on_ground && !shift) {
        if (stood_kind == BEHAVIOR_SLIME && fabs(p.vy) < 0.1) { const double s = 0.4 + fabs(p.vy) * 0.2; p.vx *= s; p.vz *= s; }
        if (stood_kind == BEHAVIOR_MAGMA && frost == 0) damage_player(env, reg, 1.0f, false, true, false, mc::DMG_FIRE);
    }
    const int fire_was = p.fire_ticks;
    Inside in{};
    int freezes = 0, ignites = 0;
    {
        // The game applies freezing and fire once per step of the way (InsideBlockEffectApplier.StepBasedCollector): a new block entered is a new step
        int last_step = -1;
        bool pending_freeze = false, pending_fire = false, first_leg = true;
        const double mx = p.x - from_x, my = p.y - from_y, mz = p.z - from_z;
        const bool z_first = fabs(asked.x) < fabs(asked.z);
        D3 at{from_x, from_y, from_z};
        if (mx == 0 && my == 0 && mz == 0) at = {p.x, p.y, p.z};
        for (int leg = 0; leg < 3; ++leg) {
            const int axis = leg == 0 ? 1 : (leg == 1) == z_first ? 2 : 0;
            const double d = axis == 0 ? mx : axis == 1 ? my : mz;
            if (d == 0 && (leg > 0 || mx != 0 || mz != 0)) continue;
            const D3 v{axis == 0 ? d : 0, axis == 1 ? d : 0, axis == 2 ? d : 0};
            const Box start = box_at(at.x, at.y, at.z, p.pose);
            const Box seen = start.grow(-1e-5f).expand(v.x, v.y, v.z), swept = start.grow(-1e-7).expand(v.x, v.y, v.z);
            const Box from = start.grow(-1e-5f);
            const int lead = axis == 0 ? fast_floor_d(d > 0 ? from.x1 : from.x0) : axis == 1 ? fast_floor_d(d > 0 ? from.y1 : from.y0) : fast_floor_d(d > 0 ? from.z1 : from.z0);
            uint32_t met = 0, snow = 0, flame = 0; // by step
            for (int y = fast_floor_d(seen.y0); y <= fast_floor_d(seen.y1); ++y) for (int z = fast_floor_d(seen.z0); z <= fast_floor_d(seen.z1); ++z)
                for (int x = fast_floor_d(seen.x0); x <= fast_floor_d(seen.x1); ++x) {
                    const uint16_t id = w.at(x, y, z);
                    if (id == BlockId::AIR) continue;
                    const BlockProps& b = reg.blocks[id];
                    const int cell = axis == 0 ? x : axis == 1 ? y : z, step = d == 0 ? 0 : clampi(d > 0 ? cell - lead : lead - cell, 0, 31);
                    const uint32_t bit = step > 0 || first_leg ? 1u << step : 0u; // the blocks of the start were met by the leg before
                    met |= bit;
                    switch (b.behavior_class) {
                        case BEHAVIOR_COBWEB: in.web = true; break;
                        case BEHAVIOR_SWEET_BERRY: in.berry = true; { uint8_t m; w.at(x, y, z, &m); in.reset |= (m & 3) != 0; } break;
                        case BEHAVIOR_CACTUS: in.cactus = true; break;
                        case BEHAVIOR_FIRE: in.fire = true; flame |= bit; break;
                        case BEHAVIOR_CAMPFIRE: { // meta 1: put out
                            uint8_t m; w.at(x, y, z, &m);
                            if (!(m & 1)) in.campfire = fmaxf(in.campfire, id == BlockId::SOUL_CAMPFIRE ? 2.0f : 1.0f);
                            break;
                        }
                        case BEHAVIOR_POWDER_SNOW: {
                            const double top = p.fall_distance > 2.5 ? 0.9f : 1.0; // a hard fall lands on it before sinking
                            if (!(swept.y0 < y + top)) break;
                            in.powder = true; snow |= bit;
                            if (w.at(bx(), by(), bz()) == id) { p.stuck_x = p.stuck_z = 0.9f; p.stuck_y = 1.5f; p.fall_distance = 0; }
                            break;
                        }
                        case BEHAVIOR_HONEY: {
                            const double old = p.vy / static_cast<double>(0.98f) + 0.08; // getOldDeltaY
                            if (p.on_ground || p.y > y + 0.9375 - 1e-7 || old >= -0.08) break;
                            const double far = 0.4375 + 0.6f / 2.0f;
                            if (!(fabs(x + 0.5 - p.x) + 1e-7 > far || fabs(z + 0.5 - p.z) + 1e-7 > far)) break;
                            if (old < -0.13) { const double s = -0.05 / old; p.vx *= s; p.vz *= s; }
                            p.vy = (-0.05 - 0.08) * static_cast<double>(0.98f);
                            p.fall_distance = 0;
                            break;
                        }
                        default: break;
                    }
                    int amount; bool f;
                    const int k = w.fluid(x, y, z, amount, f);
                    if (k && swept.y0 < double(y) + w.surface(x, y, z, k, amount)) { if (k == 1) in.water = true; else in.lava = true; }
                }
            for (int step = 0; step < 32 && (met >> step); ++step) {
                if (!(met >> step & 1u)) continue;
                if (last_step != step) { freezes += pending_freeze; ignites += pending_fire; pending_freeze = pending_fire = false; last_step = step; }
                pending_freeze |= (snow >> step & 1u) != 0; pending_fire |= (flame >> step & 1u) != 0;
            }
            first_leg = false;
            at.x += v.x; at.y += v.y; at.z += v.z;
        }
        freezes += pending_freeze; ignites += pending_fire;
        if (in.berry) {
            p.stuck_x = p.stuck_z = 0.8f; p.stuck_y = 0.75f; p.fall_distance = 0;
            if (in.reset && (fabs(mx) >= 0.003f || fabs(mz) >= 0.003f)) damage_player(env, reg, 1.0f, false, false, false, mc::DMG_MELEE);
        }
        if (in.web) { p.stuck_x = p.stuck_z = 0.25f; p.stuck_y = 0.05f; p.fall_distance = 0; }
        if (in.cactus) damage_player(env, reg, 1.0f, false, false, false, mc::DMG_MELEE);
        if (in.campfire > 0 && frost == 0) damage_player(env, reg, in.campfire, false, true, false, mc::DMG_FIRE);
    }
    if (p.y < from_y && p.fall_distance > 0) { // ServerPlayer.fallDamageResettingHack: the straight way down went through a ladder or the like
        const double d[3] = {p.x - from_x, p.y - from_y, p.z - from_z}, o[3] = {from_x, from_y, from_z};
        int cell[3] = {fast_floor_d(o[0]), fast_floor_d(o[1]), fast_floor_d(o[2])};
        if (d[0] * d[0] + d[1] * d[1] + d[2] * d[2] >= 1e-7) for (int i = 0; i < 32; ++i) {
            const BlockProps& b = w.props(cell[0], cell[1], cell[2]);
            if ((b.flags & BF_CLIMBABLE) || b.behavior_class == BEHAVIOR_COBWEB || b.behavior_class == BEHAVIOR_SWEET_BERRY) { p.fall_distance = 0; break; }
            int next = -1;
            double t = 1.0;
            for (int a = 0; a < 3; ++a) {
                if (d[a] == 0) continue;
                const double at = ((d[a] > 0 ? cell[a] + 1 : cell[a]) - o[a]) / d[a];
                if (at <= t) { t = at; next = a; }
            }
            if (next < 0) break;
            cell[next] += d[next] > 0 ? 1 : -1;
        }
    }
    p.stuck_cobweb = in.web;
    const bool warm = (p.armor[0].count > 0 && p.armor[0].item_id == ItemId::LEATHER_HELMET) || (p.armor[1].count > 0 && p.armor[1].item_id == ItemId::LEATHER_CHESTPLATE) ||
                      (p.armor[2].count > 0 && p.armor[2].item_id == ItemId::LEATHER_LEGGINGS) || boots;
    if (in.powder) {
        p.in_powder_snow = 1;
        if (!warm && p.fire_ticks <= 0) p.freeze_ticks = static_cast<int16_t>(clampi(p.freeze_ticks + freezes, 0, 140));
        if (p.fire_ticks > 0) p.fire_ticks = 0;
    }
    if (in.fire) {
        p.freeze_ticks = 0;
        for (int i = 0; i < ignites; ++i) {
            p.fire_ticks += p.fire_ticks < 0 ? 1 : 1 + env.rng.next_int(2);
            if (p.fire_ticks >= 0 && p.fire_ticks < 160) p.fire_ticks = 160;
        }
        damage_player(env, reg, 1.0f, false, true, false, mc::DMG_FIRE);
    }
    if (in.lava) {
        p.freeze_ticks = 0;
        if (p.fire_ticks < 300) p.fire_ticks = 300;
        damage_player(env, reg, 4.0f, false, true, false, mc::DMG_LAVA);
    }
    if (in.water && p.fire_ticks > 0) p.fire_ticks = 0;

    // ---------------------------------------------------------------- the fall
    if (moved_y < 0) p.fall_distance -= moved_y;
    p.fall_distance *= in.water || in_water ? 0.0f : in_lava ? 0.5f : 1.0f;
    if (p.on_ground) {
        if (p.fall_distance > 0) {
            changed_block();
            float part = 1.0f; // Block.fallOn
            if (stood_kind == BEHAVIOR_SLIME) part = 0.0f;
            else if (stood_kind == BEHAVIOR_HAY || stood_kind == BEHAVIOR_HONEY) part = 0.2f;
            else if (stood_kind == BEHAVIOR_POWDER_SNOW) part = 0.0f;
            if (stood == BlockId::FARMLAND && env.rng.next_float() < p.fall_distance - 0.5) { // FarmlandBlock.fallOn: trampled, and the body lifted
                world_set_block(pool, delta, ex, ey, ez, BlockId::DIRT, 0);
                if (p.y < ey + 1.0) p.y = ey + 1.0;
            }
            double far = stood_kind == BEHAVIOR_BED ? p.fall_distance * 0.5f : p.fall_distance;
            if (stood == BlockId::POINTED_DRIPSTONE || stood == BlockId::SULFUR_SPIKE || stood == BlockId::ICICLE) { // SpeleothemBlock.fallOnDamage: only a tip that points up
                uint8_t spike = 0;
                world_get_block_and_meta(pool, delta, ex, ey, ez, &spike);
                if ((spike & 0xF) == 0) { far += 2.5; part = 2.0f; }
            }
            double safe = 3.0;
            if (p.effect_ticks[mc::EFF_JUMP_BOOST] > 0) safe += p.effect_amp[mc::EFF_JUMP_BOOST] + 1;
            const double hurt = floor((far + 1.0E-6 - safe) * part);
            if (hurt > 0) damage_player(env, reg, static_cast<float>(hurt), true, false, true);
        }
        p.fall_distance = 0;
    }
    if (p.fire_ticks <= 0 && !(p.fire_ticks > fire_was)) p.fire_ticks = -20;

    // ---------------------------------------------------------------- freezing, then the pose for the next tick
    if (warm || p.fire_ticks > 0 || !p.in_powder_snow) p.freeze_ticks = static_cast<int16_t>(p.freeze_ticks > 2 ? p.freeze_ticks - 2 : 0);
    if (env.episode_tick % 40 == 0 && p.freeze_ticks >= 140 && !warm) damage_player(env, reg, 1.0f, true, false, false, mc::DMG_FREEZE);
    w.feet = p.y; w.fall = p.fall_distance;
    if (fits(FLAT)) {
        const uint8_t want = p.swimming || p.elytra_gliding ? FLAT : shift ? CROUCHING : STANDING;
        p.pose = riding || fits(want) ? want : fits(CROUCHING) ? CROUCHING : FLAT;
    }
    p.on_climbable = climbable();
}

} // namespace mccuda
