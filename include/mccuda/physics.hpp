#pragma once

#include "mccuda/constants.hpp"
#include "mccuda/math_utils.hpp"
#include "mccuda/registry_types.hpp"
#include "mccuda/generated/ids.hpp"
#include "mccuda/world.hpp"
#include "mccuda/block_shapes.hpp"
#include "mccuda/state.hpp"
#include <cmath>

namespace mccuda {

// ============================================================================
// Exact Minecraft 26.3 Multi-Box VoxelShape Collision & Waterlogging
// ============================================================================

MCCUDA_HD bool block_is_waterlogged(const BlockProps& bp, uint8_t meta) {
    return (bp.behavior_class == BEHAVIOR_WATER) ||
           ((meta & 0x80u) != 0u &&
            (bp.shape_class == SHAPE_SLAB || bp.shape_class == SHAPE_STAIR ||
             bp.shape_class == SHAPE_FENCE || bp.behavior_class == BEHAVIOR_TRAPDOOR ||
             bp.behavior_class == BEHAVIOR_LADDER || bp.behavior_class == BEHAVIOR_CHEST));
}

// Sweep AABB along Y axis against all multi-box VoxelShapes (exact Shapes.collide)
MCCUDA_HD float sweep_axis_y(
    const BaseWorldPool& pool,
    const WorldDeltaView& delta,
    const RegistryTables& reg,
    const AABB& box,
    float dy)
{
    if (fabsf(dy) < 1e-7f) return 0.0f;
    constexpr float EPS = 1e-6f;

    int x0 = fast_floor(box.min_x + EPS);
    int x1 = fast_floor(box.max_x - EPS);
    int z0 = fast_floor(box.min_z + EPS);
    int z1 = fast_floor(box.max_z - EPS);
    int y0 = fast_floor((dy < 0.0f ? box.min_y + dy : box.min_y) - 1.0f);
    int y1 = fast_floor((dy > 0.0f ? box.max_y + dy : box.max_y) + 1.0f);

    float res = dy;
    for (int by = y0; by <= y1; ++by) {
        for (int bz = z0; bz <= z1; ++bz) {
            for (int bx = x0; bx <= x1; ++bx) {
                uint8_t meta = 0;
                uint16_t bid = world_get_block_and_meta(pool, delta, bx, by, bz, &meta);
                if (bid == BlockId::AIR) continue;
                AABB bbs[MAX_BOXES];
                int nb = BlockShapes{pool, delta, reg}.boxes(bid, meta & 0x7Fu, bx, by, bz, bbs);
                for (int bi = 0; bi < nb; ++bi) {
                    const AABB bb = bbs[bi].move(static_cast<float>(bx), static_cast<float>(by), static_cast<float>(bz));
                    if (box.max_x > bb.min_x + EPS && box.min_x < bb.max_x - EPS &&
                        box.max_z > bb.min_z + EPS && box.min_z < bb.max_z - EPS) {
                        if (res > 0.0f && box.max_y <= bb.min_y + EPS) {
                            float d = bb.min_y - box.max_y;
                            if (d < res) res = d;
                        } else if (res < 0.0f && box.min_y >= bb.max_y - EPS) {
                            float d = bb.max_y - box.min_y;
                            if (d > res) res = d;
                        }
                    }
                }
            }
        }
    }
    return res;
}

MCCUDA_HD float sweep_axis_x(
    const BaseWorldPool& pool,
    const WorldDeltaView& delta,
    const RegistryTables& reg,
    const AABB& box,
    float dx)
{
    if (fabsf(dx) < 1e-7f) return 0.0f;
    constexpr float EPS = 1e-6f;

    int y0 = fast_floor(box.min_y + EPS) - 1;
    int y1 = fast_floor(box.max_y - EPS);
    int z0 = fast_floor(box.min_z + EPS);
    int z1 = fast_floor(box.max_z - EPS);
    int x0 = fast_floor((dx < 0.0f ? box.min_x + dx : box.min_x) - 1.0f);
    int x1 = fast_floor((dx > 0.0f ? box.max_x + dx : box.max_x) + 1.0f);

    float res = dx;
    for (int by = y0; by <= y1; ++by) {
        for (int bz = z0; bz <= z1; ++bz) {
            for (int bx = x0; bx <= x1; ++bx) {
                uint8_t meta = 0;
                uint16_t bid = world_get_block_and_meta(pool, delta, bx, by, bz, &meta);
                if (bid == BlockId::AIR) continue;
                AABB bbs[MAX_BOXES];
                int nb = BlockShapes{pool, delta, reg}.boxes(bid, meta & 0x7Fu, bx, by, bz, bbs);
                for (int bi = 0; bi < nb; ++bi) {
                    const AABB bb = bbs[bi].move(static_cast<float>(bx), static_cast<float>(by), static_cast<float>(bz));
                    if (box.max_y > bb.min_y + EPS && box.min_y < bb.max_y - EPS &&
                        box.max_z > bb.min_z + EPS && box.min_z < bb.max_z - EPS) {
                        if (res > 0.0f && box.max_x <= bb.min_x + EPS) {
                            float d = bb.min_x - box.max_x;
                            if (d < res) res = d;
                        } else if (res < 0.0f && box.min_x >= bb.max_x - EPS) {
                            float d = bb.max_x - box.min_x;
                            if (d > res) res = d;
                        }
                    }
                }
            }
        }
    }
    return res;
}

MCCUDA_HD float sweep_axis_z(
    const BaseWorldPool& pool,
    const WorldDeltaView& delta,
    const RegistryTables& reg,
    const AABB& box,
    float dz)
{
    if (fabsf(dz) < 1e-7f) return 0.0f;
    constexpr float EPS = 1e-6f;

    int y0 = fast_floor(box.min_y + EPS) - 1;
    int y1 = fast_floor(box.max_y - EPS);
    int x0 = fast_floor(box.min_x + EPS);
    int x1 = fast_floor(box.max_x - EPS);
    int z0 = fast_floor((dz < 0.0f ? box.min_z + dz : box.min_z) - 1.0f);
    int z1 = fast_floor((dz > 0.0f ? box.max_z + dz : box.max_z) + 1.0f);

    float res = dz;
    for (int by = y0; by <= y1; ++by) {
        for (int bz = z0; bz <= z1; ++bz) {
            for (int bx = x0; bx <= x1; ++bx) {
                uint8_t meta = 0;
                uint16_t bid = world_get_block_and_meta(pool, delta, bx, by, bz, &meta);
                if (bid == BlockId::AIR) continue;
                AABB bbs[MAX_BOXES];
                int nb = BlockShapes{pool, delta, reg}.boxes(bid, meta & 0x7Fu, bx, by, bz, bbs);
                for (int bi = 0; bi < nb; ++bi) {
                    const AABB bb = bbs[bi].move(static_cast<float>(bx), static_cast<float>(by), static_cast<float>(bz));
                    if (box.max_y > bb.min_y + EPS && box.min_y < bb.max_y - EPS &&
                        box.max_x > bb.min_x + EPS && box.min_x < bb.max_x - EPS) {
                        if (res > 0.0f && box.max_z <= bb.min_z + EPS) {
                            float d = bb.min_z - box.max_z;
                            if (d < res) res = d;
                        } else if (res < 0.0f && box.min_z >= bb.max_z - EPS) {
                            float d = bb.max_z - box.min_z;
                            if (d > res) res = d;
                        }
                    }
                }
            }
        }
    }
    return res;
}

MCCUDA_HD bool aabb_collides_world(
    const BaseWorldPool& pool,
    const WorldDeltaView& delta,
    const RegistryTables& reg,
    const AABB& box)
{
    constexpr float EPS = 1e-5f;
    int x0 = fast_floor(box.min_x + EPS);
    int x1 = fast_floor(box.max_x - EPS);
    int y0 = fast_floor(box.min_y + EPS) - 1;
    int y1 = fast_floor(box.max_y - EPS);
    int z0 = fast_floor(box.min_z + EPS);
    int z1 = fast_floor(box.max_z - EPS);
    for (int by = y0; by <= y1; ++by) {
        for (int bz = z0; bz <= z1; ++bz) {
            for (int bx = x0; bx <= x1; ++bx) {
                uint8_t meta = 0;
                uint16_t bid = world_get_block_and_meta(pool, delta, bx, by, bz, &meta);
                if (bid == BlockId::AIR) continue;
                AABB bbs[MAX_BOXES];
                int nb = BlockShapes{pool, delta, reg}.boxes(bid, meta & 0x7Fu, bx, by, bz, bbs);
                for (int bi = 0; bi < nb; ++bi) {
                    const AABB bb = bbs[bi].move(static_cast<float>(bx), static_cast<float>(by), static_cast<float>(bz));
                    if (box.min_x + EPS < bb.max_x && box.max_x - EPS > bb.min_x &&
                        box.min_y + EPS < bb.max_y && box.max_y - EPS > bb.min_y &&
                        box.min_z + EPS < bb.max_z && box.max_z - EPS > bb.min_z) {
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

// Exact Entity.collideBoundingBox + Step-Up (Entity.collide)
MCCUDA_HD Vec3f collide_with_world(
    const BaseWorldPool& pool,
    const WorldDeltaView& delta,
    const RegistryTables& reg,
    const AABB& box,
    Vec3f move,
    bool on_ground,
    float step_height)
{
    auto sweep_xyz = [&](const AABB& b, Vec3f m) -> Vec3f {
        float dy = sweep_axis_y(pool, delta, reg, b, m.y);
        AABB b1 = b.move(0.0f, dy, 0.0f);
        float dx, dz;
        if (fabsf(m.z) > fabsf(m.x)) {
            dz = sweep_axis_z(pool, delta, reg, b1, m.z);
            AABB b2 = b1.move(0.0f, 0.0f, dz);
            dx = sweep_axis_x(pool, delta, reg, b2, m.x);
        } else {
            dx = sweep_axis_x(pool, delta, reg, b1, m.x);
            AABB b2 = b1.move(dx, 0.0f, 0.0f);
            dz = sweep_axis_z(pool, delta, reg, b2, m.z);
        }
        return {dx, dy, dz};
    };

    Vec3f res = sweep_xyz(box, move);
    bool collided_x = fabsf(move.x - res.x) > 1e-5f;
    bool collided_z = fabsf(move.z - res.z) > 1e-5f;
    bool landed     = (move.y < 0.0f && fabsf(move.y - res.y) > 1e-5f);

    // Vanilla step-up (Entity.collide): if horizontally blocked and grounded/landing, try stepping up by step_height
    if (step_height > 0.0f && (on_ground || landed) && (collided_x || collided_z)) {
        Vec3f step_up = sweep_xyz(box, {move.x, step_height, move.z});
        // Also try lifting straight up first then moving horizontally
        float up_only = sweep_axis_y(pool, delta, reg, box, step_height);
        AABB lifted = box.move(0.0f, up_only, 0.0f);
        Vec3f step_alt = sweep_xyz(lifted, {move.x, 0.0f, move.z});
        step_alt.y = up_only;

        Vec3f best = (step_alt.x * step_alt.x + step_alt.z * step_alt.z >
                      step_up.x * step_up.x + step_up.z * step_up.z) ? step_alt : step_up;

        // Drop back down onto stepped surface
        AABB moved = box.move(best.x, best.y, best.z);
        best.y += sweep_axis_y(pool, delta, reg, moved, -best.y);

        if (best.x * best.x + best.z * best.z > res.x * res.x + res.z * res.z) {
            return best;
        }
    }
    return res;
}

// Exact Player.maybeBackOffFromEdge (prevents sneaking player from walking off ledges)
MCCUDA_HD void apply_sneak_edge_clamp(
    const BaseWorldPool& pool,
    const WorldDeltaView& delta,
    const RegistryTables& reg,
    const AABB& box,
    float& dx,
    float& dz,
    float step_height)
{
    constexpr float STEP = 0.05f;
    float drop = -(step_height + 0.01f);
    while (dx != 0.0f && !aabb_collides_world(pool, delta, reg, box.move(dx, drop, 0.0f))) {
        if (fabsf(dx) <= STEP) { dx = 0.0f; break; }
        dx += (dx > 0.0f ? -STEP : STEP);
    }
    while (dz != 0.0f && !aabb_collides_world(pool, delta, reg, box.move(0.0f, drop, dz))) {
        if (fabsf(dz) <= STEP) { dz = 0.0f; break; }
        dz += (dz > 0.0f ? -STEP : STEP);
    }
    while (dx != 0.0f && dz != 0.0f && !aabb_collides_world(pool, delta, reg, box.move(dx, drop, dz))) {
        if (fabsf(dx) <= STEP) dx = 0.0f; else dx += (dx > 0.0f ? -STEP : STEP);
        if (fabsf(dz) <= STEP) dz = 0.0f; else dz += (dz > 0.0f ? -STEP : STEP);
    }
}

// ============================================================================
// CombatRules & Player Damage / Armor / Totem Helpers
// ============================================================================

MCCUDA_HD void compute_player_armor(
    const PlayerState& p,
    const RegistryTables& reg,
    float& out_armor,
    float& out_toughness,
    float& out_kb_res)
{
    out_armor = 0.0f;
    out_toughness = 0.0f;
    out_kb_res = 0.0f;
    for (int i = 0; i < mc::ARMOR_SLOTS; ++i) {
        uint16_t iid = p.armor[i].item_id;
        if (iid > 0 && iid < reg.num_items && p.armor[i].count > 0) {
            out_armor     += reg.items[iid].armor;
            out_toughness += reg.items[iid].armor_toughness;
            out_kb_res    += reg.items[iid].kb_resistance;
        }
    }
}

MCCUDA_HD float combat_rules_armor_absorb(float dmg, float armor, float toughness) {
    float f = mc::ARMOR_TOUGHNESS_BASE + toughness / mc::ARMOR_TOUGHNESS_DIV;
    float g = clampf(armor - dmg / f, armor * mc::ARMOR_MIN_RATIO, mc::ARMOR_MAX_EFFECTIVE);
    return dmg * (1.0f - g / mc::ARMOR_PROTECTION_DIV);
}

// Apply damage to player with exact MC 26.3 DamageType, Armor, ALL Protection EPFs
// (Protection, Fire/Blast/Projectile Prot, Feather Falling), Resistance, Absorption & Totem
MCCUDA_HD bool damage_player(
    EnvState& env,
    const RegistryTables& reg,
    float raw_damage,
    bool bypass_armor,
    bool is_fire,
    bool is_fall = false,
    uint8_t dmg_type = mc::DMG_MELEE)
{
    PlayerState& p = env.player;
    if (p.health <= 0.0f || raw_damage <= 0.0f) return false;
    if ((is_fire || dmg_type == mc::DMG_FIRE || dmg_type == mc::DMG_LAVA) &&
        p.effect_ticks[mc::EFF_FIRE_RES] > 0) return false;
    if (dmg_type == mc::DMG_SONIC_BOOM || dmg_type == mc::DMG_VOID ||
        dmg_type == mc::DMG_MAGIC || dmg_type == mc::DMG_WITHER) {
        bypass_armor = true;
    }

    float effective_raw = raw_damage;
    if (p.invuln_time > mc::DAMAGE_COOLDOWN_INVULN) {
        if (raw_damage <= p.last_hurt) return false;
        effective_raw = raw_damage - p.last_hurt;
        p.last_hurt = raw_damage;
    } else {
        p.invuln_time = mc::DAMAGE_COOLDOWN_MAX;
        p.hurt_time   = mc::HURT_DURATION;
        p.last_hurt   = raw_damage;
    }

    float dmg = effective_raw;
    if (!bypass_armor) {
        float armor, tough, kbres;
        compute_player_armor(p, reg, armor, tough, kbres);
        dmg = combat_rules_armor_absorb(dmg, armor, tough);
        // Exact Vanilla Armor.hurtArmor: max(1, floor(rawDamage / 4)) from pre-absorb damage
        int admg = static_cast<int>(effective_raw * 0.25f);
        if (admg < 1) admg = 1;
        for (int i = 0; i < mc::ARMOR_SLOTS; ++i) {
            uint16_t iid = p.armor[i].item_id;
            if (iid > 0 && p.armor[i].count > 0 && reg.items[iid].max_damage > 0) {
                int unb = get_enchant(p.armor[i], ENCH_UNBREAKING);
                if (unb == 0 || env.rng.next_float() >= (0.6f + 0.4f / static_cast<float>(unb + 1))) {
                    p.armor[i].damage += static_cast<uint16_t>(admg);
                    if (p.armor[i].damage >= reg.items[iid].max_damage) {
                        p.armor[i] = {};
                    }
                }
            }
        }
    }

    // Exact Minecraft 26.3 EPF across all 5 Protection enchantments (max 20 EPF = 80% reduction)
    if (dmg_type != mc::DMG_VOID && dmg_type != mc::DMG_SONIC_BOOM) {
        int epf = 0;
        for (int i = 0; i < mc::ARMOR_SLOTS; ++i) {
            if (p.armor[i].count == 0 || p.armor[i].item_id == 0) continue;
            epf += get_enchant(p.armor[i], ENCH_PROTECTION);
            if (is_fall || dmg_type == mc::DMG_FALL)
                epf += get_enchant(p.armor[i], ENCH_FEATHER_FALLING) * 3;
            if (is_fire || dmg_type == mc::DMG_FIRE || dmg_type == mc::DMG_LAVA)
                epf += get_enchant(p.armor[i], ENCH_FIRE_PROTECTION) * 2;
            if (dmg_type == mc::DMG_EXPLOSION)
                epf += get_enchant(p.armor[i], ENCH_BLAST_PROTECTION) * 2;
            if (dmg_type == mc::DMG_PROJECTILE)
                epf += get_enchant(p.armor[i], ENCH_PROJECTILE_PROTECTION) * 2;
        }
        if (epf > 20) epf = 20;
        if (epf > 0) {
            dmg *= (1.0f - static_cast<float>(epf) / 25.0f);
        }
    }

    // Resistance status effect (-20% per level)
    if (p.effect_ticks[mc::EFF_RESISTANCE] > 0) {
        float mult = 1.0f - 0.2f * static_cast<float>(p.effect_amp[mc::EFF_RESISTANCE] + 1);
        dmg *= (mult > 0.0f ? mult : 0.0f);
    }

    if (dmg <= 0.0f) return true;

    // Absorption hearts first
    if (p.absorption > 0.0f) {
        float absorb = (dmg < p.absorption) ? dmg : p.absorption;
        p.absorption -= absorb;
        dmg -= absorb;
    }

    p.health -= dmg;
    env.stats.damage_taken += dmg;
    p.exhaustion = clampf(p.exhaustion + 0.1f, 0.0f, mc::MAX_EXHAUSTION);

    // Totem of Undying check!
    if (p.health <= 0.0f) {
        bool popped = false;
        if (p.offhand.count > 0 && (reg.items[p.offhand.item_id].flags & IF_TOTEM)) {
            p.offhand.count--;
            if (p.offhand.count == 0) p.offhand.item_id = 0;
            popped = true;
        } else if (p.inv[p.selected_slot].count > 0 &&
                   (reg.items[p.inv[p.selected_slot].item_id].flags & IF_TOTEM)) {
            p.inv[p.selected_slot].count--;
            if (p.inv[p.selected_slot].count == 0) p.inv[p.selected_slot].item_id = 0;
            popped = true;
        }
        if (popped) {
            p.health = 1.0f;
            p.fire_ticks = 0;
            p.absorption = 8.0f;
            p.effect_ticks[mc::EFF_REGENERATION] = 900;
            p.effect_amp[mc::EFF_REGENERATION]   = 1;
            p.effect_ticks[mc::EFF_FIRE_RES]     = 800;
            p.effect_amp[mc::EFF_FIRE_RES]       = 0;
        } else {
            p.health = 0.0f;
            env.stats.done = 1; // Dead
        }
    }
    return true;
}

// LivingEntity.tickEffects
MCCUDA_HD_FN void tick_effects(EnvState& env, const RegistryTables& reg) {
    PlayerState& p = env.player;
    for (int e = 0; e < mc::EFF_NUM; ++e) {
        if (p.effect_ticks[e] > 0) {
            int amp = p.effect_amp[e];
            if (e == mc::EFF_REGENERATION) {
                int rate = 50 >> amp;
                if (rate < 1) rate = 1;
                if ((p.effect_ticks[e] % rate) == 0 && p.health < p.max_health) {
                    p.health = fminf(p.max_health, p.health + 1.0f);
                }
            } else if (e == mc::EFF_POISON) {
                int rate = 25 >> amp;
                if (rate < 1) rate = 1;
                if ((p.effect_ticks[e] % rate) == 0 && p.health > 1.0f) {
                    damage_player(env, reg, 1.0f, true, false, false, mc::DMG_MAGIC);
                }
            } else if (e == mc::EFF_WITHER) {
                int rate = 40 >> amp;
                if (rate < 1) rate = 1;
                if ((p.effect_ticks[e] % rate) == 0) {
                    damage_player(env, reg, 1.0f, true, false, false, mc::DMG_WITHER);
                }
            } else if (e == mc::EFF_HUNGER) {
                p.exhaustion = clampf(p.exhaustion + 0.005f * static_cast<float>(amp + 1), 0.0f, mc::MAX_EXHAUSTION);
            }
            p.effect_ticks[e]--;
        }
    }
}

} // namespace mccuda
#include "mccuda/player_body.hpp"
namespace mccuda {

// ============================================================================
// Exact Minecraft 26.3 Player Physics Tick (Movement + Voxel Collision + Fluids + Vitals)
// ============================================================================

MCCUDA_HD_FN void step_player_physics(
    EnvState& env,
    const BaseWorldPool& pool,
    const WorldDeltaView& delta,
    const RegistryTables& reg,
    const SimConfig& cfg,
    const ActionInput& act)
{
    PlayerState& p = env.player;
    if (p.health <= 0.0f) return;

    // 1. Apply aim rotation
    float dyaw   = clampf(act.delta_yaw, -cfg.max_turn_deg, cfg.max_turn_deg);
    float dpitch = clampf(act.delta_pitch, -cfg.max_turn_deg, cfg.max_turn_deg);
    p.yaw   = wrap_degrees(p.yaw + dyaw);
    p.pitch = clampf(p.pitch + dpitch, -90.0f, 90.0f);

    // 2. Tick timers
    if (p.attack_ticker < 65000) p.attack_ticker++;
    if (p.shield_disable_ticks > 0) p.shield_disable_ticks--;
    if (p.pearl_cooldown > 0) p.pearl_cooldown--;
    if (p.wind_cooldown > 0) p.wind_cooldown--;
    if (p.firework_boost_ticks > 0) p.firework_boost_ticks--;

    // 3-11. The body: fluids, pose, keys, travel, collisions, hazards, fall (player_body.hpp)
    const double prev_x = p.x, prev_z = p.z;
    step_player_body(env, pool, delta, reg, cfg, act);
    if (p.health <= 0.0f) return;

    // 12. Exhaustion from horizontal movement & FoodData tick
    if (cfg.enable_hunger) {
        float hdist = sqrtf((p.x - prev_x) * (p.x - prev_x) + (p.z - prev_z) * (p.z - prev_z));
        if (p.sprinting && p.on_ground) {
            p.exhaustion = clampf(p.exhaustion + hdist * 0.1f, 0.0f, mc::MAX_EXHAUSTION);
        } else if (p.swimming) {
            p.exhaustion = clampf(p.exhaustion + hdist * 0.01f, 0.0f, mc::MAX_EXHAUSTION);
        }

        if (p.exhaustion > mc::EXHAUSTION_THRESH) {
            p.exhaustion -= mc::EXHAUSTION_THRESH;
            if (p.saturation > 0.0f) {
                p.saturation = fmaxf(p.saturation - 1.0f, 0.0f);
            } else if (cfg.difficulty > 0) {
                p.food_level = static_cast<int8_t>(p.food_level > 0 ? p.food_level - 1 : 0);
            }
        }

        if (p.food_level >= 20 && p.saturation > 0.0f && p.health < p.max_health) {
            p.regen_timer++;
            if (p.regen_timer >= mc::FAST_REGEN_TICKS) {
                float heal = fminf(p.saturation, 6.0f) / 6.0f;
                p.health = fminf(p.max_health, p.health + heal);
                p.exhaustion = clampf(p.exhaustion + fminf(p.saturation, 6.0f), 0.0f, mc::MAX_EXHAUSTION);
                p.regen_timer = 0;
            }
        } else if (p.food_level >= 18 && p.health < p.max_health) {
            p.regen_timer++;
            if (p.regen_timer >= mc::SLOW_REGEN_TICKS) {
                p.health = fminf(p.max_health, p.health + 1.0f);
                p.exhaustion = clampf(p.exhaustion + 6.0f, 0.0f, mc::MAX_EXHAUSTION);
                p.regen_timer = 0;
            }
        } else if (p.food_level <= 0) {
            p.regen_timer++;
            if (p.regen_timer >= mc::STARVE_TICKS) {
                float min_hp = (cfg.difficulty == 3) ? 0.0f : (cfg.difficulty == 2 ? 1.0f : 10.0f);
                if (p.health > min_hp) {
                    damage_player(env, reg, 1.0f, true, false);
                }
                p.regen_timer = 0;
            }
        } else {
            p.regen_timer = 0;
        }
    }
}

} // namespace mccuda
