// The same scenes on the processor: builds in seconds, to try a fix before the card's build.
#include "mccuda/mob_path.hpp"
#include <vector>
#include <algorithm>
#include "play.hpp"
#include <vector>

API int verify_play(int n, int ticks, int sx, int sy, int sz, const uint16_t* blocks, const uint8_t* meta, const double* start, const Keys* keys, const int* kit, double* out) {
    Job j{};
    j.reg = get_host_registries();
    j.cfg = SimConfig::default_survival();
    j.cfg.initial_mobs = 0; j.cfg.enable_mob_spawning = 0; j.cfg.enable_auto_reset = 0; j.cfg.enable_hunger = 0; j.cfg.max_turn_deg = 360;
    std::vector<uint8_t> flat((size_t)sx * sz * n);
    std::vector<EnvState> envs(n);
    std::vector<DeltaEntry> entries((size_t)n * mc::DELTA_TABLE_CAPACITY);
    std::vector<ScheduledBlockTick> queue((size_t)n * mc::MAX_BLOCK_TICKS_PER_ENV);
    j.pool.blocks = const_cast<uint16_t*>(blocks); j.pool.meta = const_cast<uint8_t*>(meta);
    j.pool.heightmap = j.pool.biomes = flat.data();
    j.pool.num_worlds = n; j.pool.num_dims = 1; j.pool.size_x = sx; j.pool.size_y = sy; j.pool.size_z = sz;
    j.envs = envs.data(); j.entries = entries.data(); j.queue = queue.data();
    j.start = start; j.keys = keys; j.out = out; j.kit = kit; j.n = n; j.ticks = ticks;
    for (int k = 0; k < n; ++k) play_one(j, k);
    return 0;
}
API int verify_blocks() { return NUM_BLOCKS; }
// states: type, bits, boxes, first box of each; mob: x y z width height step fall max_visited max_length can_float pass open over_fences, then the malus
API int verify_path(const int* states, int n, const double* boxes, const uint16_t* blocks, int x0, int y0, int z0, int sx, int sy, int sz,
                    const double* mob, const int* target, int* out, int* count) {
    using namespace mccuda::path;
    std::vector<StateInfo> s(n);
    for (int i = 0; i < n; i++) s[i] = {static_cast<uint8_t>(states[4 * i]), static_cast<uint8_t>(states[4 * i + 1]), static_cast<uint8_t>(states[4 * i + 2]), states[4 * i + 3]};
    World w{s.data(), reinterpret_cast<const Cuboid*>(boxes), blocks, x0, y0, z0, sx, sy, sz, -64};
    Mob m{mob[0], mob[1], mob[2], static_cast<float>(mob[3]), static_cast<float>(mob[4]), static_cast<float>(mob[5]), static_cast<int>(mob[6]), static_cast<int>(mob[7]),
          static_cast<float>(mob[8]), true, mob[9] != 0, mob[10] != 0, mob[11] != 0, mob[12] != 0, {}};
    for (int t = 0; t < TYPES; t++) m.malus[t] = static_cast<float>(mob[13 + t]);
    std::vector<int> way;
    bool reached = Finder(w, m).find(target[0], target[1], target[2], target[3], way);
    if (way.size() > 12000) way.resize(12000);
    std::copy(way.begin(), way.end(), out);
    *count = static_cast<int>(way.size() / 3);
    return reached;
}

API int verify_flow(int n, int ticks, int sx, int sy, int sz, const uint16_t* blocks, const uint8_t* meta, const int* edits, int per, uint32_t* out) {
    FlowJob j{};
    j.reg = get_host_registries();
    std::vector<uint8_t> flat((size_t)sx * sz * n);
    std::vector<EnvState> envs(n);
    std::vector<DeltaEntry> entries((size_t)n * mc::DELTA_TABLE_CAPACITY);
    std::vector<ScheduledBlockTick> queue((size_t)n * mc::MAX_BLOCK_TICKS_PER_ENV);
    j.pool.blocks = const_cast<uint16_t*>(blocks); j.pool.meta = const_cast<uint8_t*>(meta);
    j.pool.heightmap = j.pool.biomes = flat.data();
    j.pool.num_worlds = n; j.pool.num_dims = 1; j.pool.size_x = sx; j.pool.size_y = sy; j.pool.size_z = sz;
    j.envs = envs.data(); j.entries = entries.data(); j.queue = queue.data();
    j.edits = edits; j.per = per; j.out = out; j.n = n; j.ticks = ticks;
    for (int k = 0; k < n; ++k) flow_one(j, k);
    return 0;
}
