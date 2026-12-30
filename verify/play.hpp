#pragma once
// Every scene is its own small world, all of them played at once by the headers of MCSim.
#include "mccuda/step.hpp"
#define API extern "C" __declspec(dllexport)
namespace mccuda { RegistryTables get_host_registries(); }
using namespace mccuda;

struct Keys { int8_t forward, strafe; uint8_t bits, _pad; float dyaw, dpitch; };
struct Job {
    BaseWorldPool pool; RegistryTables reg; SimConfig cfg;
    EnvState* envs; DeltaEntry* entries; ScheduledBlockTick* queue;
    const double* start; const Keys* keys; double* out;
    const int* kit; // 32 a scene: effects 0..15 (amplifier + 1), armor items 16..19, enchantments 20.. (KIT_ENCH)
    int n, ticks;
};

MCCUDA_HD void wear(PlayerState& p, const int* kit) {
    for (int e = 0; e < 16; ++e) if (kit[e]) { p.effect_ticks[e] = 60000; p.effect_amp[e] = (uint8_t)(kit[e] - 1); }
    for (int a = 0; a < 4; ++a) { p.armor[a] = {}; if (kit[16 + a]) { p.armor[a].item_id = (uint16_t)kit[16 + a]; p.armor[a].count = 1; } }
    const uint8_t ench[8] = {ENCH_PROTECTION, ENCH_FIRE_PROTECTION, ENCH_FEATHER_FALLING, ENCH_SOUL_SPEED, ENCH_FROST_WALKER, ENCH_DEPTH_STRIDER, ENCH_SWIFT_SNEAK, ENCH_RESPIRATION};
    const int slot[8] = {-1, 1, 3, 3, 3, 3, 2, 0};
    for (int i = 0; i < 8; ++i) for (int a = 0; a < 4; ++a) if (kit[20 + i] && p.armor[a].count && (slot[i] < 0 || slot[i] == a)) set_enchant(p.armor[a], ench[i], kit[20 + i]);
}

MCCUDA_HD_FN void play_one(const Job& j, int k) {
    EnvState& env = j.envs[k];
    WorldDeltaView d{j.entries + (size_t)k * mc::DELTA_TABLE_CAPACITY, j.queue + (size_t)k * mc::MAX_BLOCK_TICKS_PER_ENV, &env.delta_count, k, 0};
    reset_env(env, j.pool, d, j.reg, j.cfg, k, 1);
    env.base_world_id = k;
    PlayerState& p = env.player;
    const double* s = j.start + k * 5;
    p.x = (float)s[0]; p.y = (float)s[1]; p.z = (float)s[2]; p.yaw = (float)s[3]; p.pitch = (float)s[4];
    p.vx = p.vy = p.vz = 0; p.on_ground = 0;
    wear(p, j.kit + (size_t)k * 32);
    for (int t = 0; t < j.ticks; ++t) {
        const Keys& q = j.keys[(size_t)k * j.ticks + t];
        ActionInput a{};
        a.forward = q.forward; a.strafe = q.strafe; a.jump = q.bits & 1; a.sprint = q.bits >> 1 & 1; a.sneak = q.bits >> 2 & 1;
        a.hotbar_slot = -1; a.craft_recipe = -1; a.delta_yaw = q.dyaw; a.delta_pitch = q.dpitch;
        env.episode_tick++;
        step_player_physics(env, j.pool, d, j.reg, j.cfg, a);
        double* o = j.out + ((size_t)k * j.ticks + t) * 16;
        const double row[16] = {p.x, p.y, p.z, p.vx, p.vy, p.vz, (double)p.on_ground, (double)p.sprinting, (double)p.swimming, (double)p.in_water,
                                p.health, p.fall_distance, (double)p.fire_ticks, (double)p.air_supply, 0, (double)p.freeze_ticks};
        for (int i = 0; i < 16; ++i) o[i] = row[i];
    }
}

// Blocks that change by themselves: edits (tick, x, y, z, id, meta) go in between two ticks, and every tick leaves its blocks behind (id << 8 | meta)
struct FlowJob {
    BaseWorldPool pool; RegistryTables reg;
    EnvState* envs; DeltaEntry* entries; ScheduledBlockTick* queue;
    const int* edits; uint32_t* out;
    int n, ticks, per;
};
MCCUDA_HD_FN void flow_one(const FlowJob& j, int k) {
    EnvState& env = j.envs[k];
    WorldDeltaView d{j.entries + (size_t)k * mc::DELTA_TABLE_CAPACITY, j.queue + (size_t)k * mc::MAX_BLOCK_TICKS_PER_ENV, &env.delta_count, k, 0};
    env.rng = Xoroshiro128PP::from_seed(k + 1);
    const int size = j.pool.size_x * j.pool.size_y * j.pool.size_z;
    for (int t = 0; t < j.ticks; ++t) {
        for (int i = 0; i < j.per; ++i) {
            const int* e = j.edits + ((size_t)k * j.per + i) * 6;
            if (e[0] == t) Fluids(j.pool, d, j.reg).change(e[1], e[2], e[3], {(uint16_t)e[4], (uint8_t)e[5]});
        }
        step_block_ticks(env, j.pool, d, j.reg);
        uint32_t* o = j.out + ((size_t)k * j.ticks + t) * size;
        for (int y = 0; y < j.pool.size_y; ++y) for (int z = 0; z < j.pool.size_z; ++z) for (int x = 0; x < j.pool.size_x; ++x) {
            uint8_t m = 0;
            const uint32_t id = world_get_block_and_meta(j.pool, d, x, y, z, &m);
            *o++ = id << 8 | m;
        }
    }
}
