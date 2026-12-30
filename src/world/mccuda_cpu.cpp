// Mode 2 on the processor: the same headers as mccuda.cu, no card needed. One environment, to test against the game.
#include "mccuda/step.hpp"
#include <cstring>
#include <vector>

#ifdef _WIN32
#define API extern "C" __declspec(dllexport)
#else
#define API extern "C"
#endif

namespace mccuda { RegistryTables get_host_registries(); }
using namespace mccuda;

struct Cpu {
    BaseWorldPool pool{};
    std::vector<uint16_t> blocks;
    std::vector<uint8_t> meta, height, biomes;
    std::vector<DeltaEntry> entries;
    std::vector<ScheduledBlockTick> queue;
    EnvState env{};
    RegistryTables reg{};
    SimConfig cfg{};
    WorldDeltaView view() { return {entries.data(), queue.data(), &env.delta_count, 0, env.player.dimension}; }
};

API Cpu* cpu_create(int sx, int sy, int sz, int dims) {
    Cpu* c = new Cpu;
    const size_t vol = static_cast<size_t>(sx) * sy * sz * dims, area = static_cast<size_t>(sx) * sz * dims;
    c->blocks.assign(vol, 0); c->meta.assign(vol, 0); c->height.assign(area, 0); c->biomes.assign(area, 0);
    c->pool.blocks = c->blocks.data(); c->pool.meta = c->meta.data();
    c->pool.heightmap = c->height.data(); c->pool.biomes = c->biomes.data();
    c->pool.num_worlds = 1; c->pool.num_dims = dims;
    c->pool.size_x = sx; c->pool.size_y = sy; c->pool.size_z = sz; c->pool.sea_level = 63;
    c->entries.resize(mc::DELTA_TABLE_CAPACITY);
    c->queue.resize(mc::MAX_BLOCK_TICKS_PER_ENV);
    c->reg = get_host_registries();
    c->cfg = SimConfig::default_survival();
    c->cfg.world_size_x = sx; c->cfg.world_size_y = sy; c->cfg.world_size_z = sz;
    c->cfg.initial_mobs = 0; c->cfg.enable_mob_spawning = 0; c->cfg.enable_auto_reset = 0; c->cfg.max_episode_ticks = 0;
    c->cfg.max_turn_deg = 360.0f;
    return c;
}
API void cpu_destroy(Cpu* c) { delete c; }

// blocks, meta: y, z, x. Forgets everything that happened before.
API void cpu_world(Cpu* c, int dim, const uint16_t* blocks, const uint8_t* meta, uint64_t seed) {
    const size_t vol = static_cast<size_t>(c->pool.size_x) * c->pool.size_y * c->pool.size_z;
    std::memcpy(c->blocks.data() + dim * vol, blocks, vol * 2);
    std::memcpy(c->meta.data() + dim * vol, meta, vol);
    WorldDeltaView v = c->view();
    reset_env(c->env, c->pool, v, c->reg, c->cfg, 0, seed);
    c->env.player.dimension = static_cast<uint8_t>(dim);
}

// x y z vx vy vz yaw pitch ground sprint sneak swim health food fall fire air
API void cpu_put(Cpu* c, const double* a) {
    PlayerState& p = c->env.player;
    p.x = (float)a[0]; p.y = (float)a[1]; p.z = (float)a[2]; p.vx = (float)a[3]; p.vy = (float)a[4]; p.vz = (float)a[5];
    p.yaw = (float)a[6]; p.pitch = (float)a[7];
    p.on_ground = a[8] > 0; p.sprinting = a[9] > 0; p.sneaking = a[10] > 0; p.swimming = a[11] > 0;
    p.health = (float)a[12]; p.food_level = (decltype(p.food_level))a[13]; p.fall_distance = (float)a[14];
    p.fire_ticks = (int16_t)a[15]; p.air_supply = (int16_t)a[16];
}
API void cpu_slot(Cpu* c, int slot, int item, int count) { c->env.player.inv[slot] = make_stack((uint16_t)item, (uint8_t)count); }

API void cpu_get(Cpu* c, double* a) {
    const PlayerState& p = c->env.player;
    const double v[24] = {p.x, p.y, p.z, p.vx, p.vy, p.vz, p.yaw, p.pitch, (double)p.on_ground, (double)p.sprinting, (double)p.sneaking,
                          (double)p.swimming, p.health, (double)p.food_level, p.fall_distance, (double)p.fire_ticks, (double)p.air_supply,
                          (double)p.in_water, (double)p.in_lava, (double)p.on_climbable, (double)p.horizontal_collision, p.saturation, p.exhaustion, (double)p.freeze_ticks};
    std::memcpy(a, v, sizeof v);
}

// keys: forward strafe jump sprint sneak attack use slot (-1: the same); only_body: nothing but the player's own physics
API void cpu_step(Cpu* c, const int* k, float dyaw, float dpitch, int only_body) {
    ActionInput a{};
    a.forward = (int8_t)k[0]; a.strafe = (int8_t)k[1]; a.jump = (int8_t)k[2]; a.sprint = (int8_t)k[3]; a.sneak = (int8_t)k[4];
    a.attack_mine = (int8_t)k[5]; a.use_place = (int8_t)k[6]; a.hotbar_slot = (int8_t)k[7]; a.craft_recipe = -1;
    a.delta_yaw = dyaw; a.delta_pitch = dpitch;
    WorldDeltaView v = c->view();
    if (only_body) { c->env.episode_tick++; step_player_physics(c->env, c->pool, v, c->reg, c->cfg, a); return; }
    float reward; uint8_t done;
    step_env(c->env, c->pool, v, c->reg, c->cfg, a, 0, nullptr, nullptr, nullptr, &reward, &done);
}

// the whole box as it is now
API void cpu_blocks(Cpu* c, uint16_t* blocks, uint8_t* meta) {
    WorldDeltaView v = c->view();
    size_t i = 0;
    for (int y = 0; y < c->pool.size_y; ++y) for (int z = 0; z < c->pool.size_z; ++z) for (int x = 0; x < c->pool.size_x; ++x, ++i)
        blocks[i] = world_get_block_and_meta(c->pool, v, x, y, z, meta + i);
}
API void cpu_set(Cpu* c, int x, int y, int z, int id, int meta) {
    WorldDeltaView v = c->view();
    world_set_block(c->pool, v, x, y, z, (uint16_t)id, (uint8_t)meta);
    world_notify_neighbors(c->pool, v, c->reg, x, y, z);
}

// mobs: put one (its index), and read type x y z vx vy vz yaw hp ground
API int cpu_mob(Cpu* c, int type, double x, double y, double z) {
    spawn_mob(c->env, c->reg, (uint16_t)type, (float)x, (float)y, (float)z);
    int last = -1;
    for (int i = 0; i < mc::MAX_MOBS_PER_ENV; ++i) if (c->env.mobs[i].active) last = i;
    return last;
}
API int cpu_mobs(Cpu* c, double* a) {
    int n = 0;
    for (int i = 0; i < mc::MAX_MOBS_PER_ENV; ++i) {
        const MobState& m = c->env.mobs[i];
        if (!m.active) continue;
        const double v[10] = {(double)m.entity_type, m.x, m.y, m.z, m.vx, m.vy, m.vz, m.yaw, m.hp, (double)m.on_ground};
        std::memcpy(a + 10 * n++, v, sizeof v);
    }
    return n;
}
