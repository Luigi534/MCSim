// The same scenes on the processor: builds in seconds, to try a fix before the card's build.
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
