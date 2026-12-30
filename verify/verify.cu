// Scenes on the card, all of them at once.
#include "play.hpp"
#include <cuda_runtime.h>
#include <cstdio>

__global__ void play(Job j) {
    const int k = blockIdx.x * blockDim.x + threadIdx.x;
    if (k < j.n) play_one(j, k);
}

template <class T> static T* up(const T* h, size_t n) {
    T* d = nullptr;
    if (cudaMalloc(&d, n * sizeof(T)) != cudaSuccess) return nullptr;
    if (h) cudaMemcpy(d, h, n * sizeof(T), cudaMemcpyHostToDevice); else cudaMemset(d, 0, n * sizeof(T));
    return d;
}

API int verify_play(int n, int ticks, int sx, int sy, int sz, const uint16_t* blocks, const uint8_t* meta, const double* start, const Keys* keys, const int* kit, double* out) {
    Job j{};
    const RegistryTables h = get_host_registries();
    j.reg = h;
    j.reg.blocks = up(h.blocks, h.num_blocks); j.reg.items = up(h.items, h.num_items); j.reg.entities = up(h.entities, h.num_entities);
    j.cfg = SimConfig::default_survival();
    j.cfg.initial_mobs = 0; j.cfg.enable_mob_spawning = 0; j.cfg.enable_auto_reset = 0; j.cfg.enable_hunger = 0; j.cfg.max_turn_deg = 360;
    const size_t vol = (size_t)sx * sy * sz, area = (size_t)sx * sz;
    j.pool.blocks = up(blocks, vol * n); j.pool.meta = up(meta, vol * n);
    j.pool.heightmap = up<uint8_t>(nullptr, area * n); j.pool.biomes = up<uint8_t>(nullptr, area * n);
    j.pool.num_worlds = n; j.pool.num_dims = 1; j.pool.size_x = sx; j.pool.size_y = sy; j.pool.size_z = sz;
    j.envs = up<EnvState>(nullptr, n);
    j.entries = up<DeltaEntry>(nullptr, (size_t)n * mc::DELTA_TABLE_CAPACITY);
    j.queue = up<ScheduledBlockTick>(nullptr, (size_t)n * mc::MAX_BLOCK_TICKS_PER_ENV);
    j.start = up(start, (size_t)n * 5); j.keys = up(keys, (size_t)n * ticks); j.out = up<double>(nullptr, (size_t)n * ticks * 16);
    j.kit = up(kit, (size_t)n * 32);
    j.n = n; j.ticks = ticks;
    play<<<(n + 63) / 64, 64>>>(j);
    cudaMemcpy(out, j.out, (size_t)n * ticks * 128, cudaMemcpyDeviceToHost);
    const int e = cudaGetLastError();
    if (e) fprintf(stderr, "CUDA: %s\n", cudaGetErrorString((cudaError_t)e));
    void* all[] = {(void*)j.reg.blocks, (void*)j.reg.items, (void*)j.reg.entities, j.pool.blocks, j.pool.meta, j.pool.heightmap, j.pool.biomes, j.envs, j.entries, j.queue, (void*)j.start, (void*)j.keys, (void*)j.kit, j.out};
    for (void* p : all) cudaFree(p);
    return e;
}
API int verify_blocks() { return NUM_BLOCKS; }

__global__ void flow(FlowJob j) {
    const int k = blockIdx.x * blockDim.x + threadIdx.x;
    if (k < j.n) flow_one(j, k);
}
API int verify_flow(int n, int ticks, int sx, int sy, int sz, const uint16_t* blocks, const uint8_t* meta, const int* edits, int per, uint32_t* out) {
    FlowJob j{};
    const RegistryTables h = get_host_registries();
    j.reg = h;
    j.reg.blocks = up(h.blocks, h.num_blocks); j.reg.items = up(h.items, h.num_items); j.reg.entities = up(h.entities, h.num_entities);
    const size_t vol = (size_t)sx * sy * sz, area = (size_t)sx * sz;
    j.pool.blocks = up(blocks, vol * n); j.pool.meta = up(meta, vol * n);
    j.pool.heightmap = up<uint8_t>(nullptr, area * n); j.pool.biomes = up<uint8_t>(nullptr, area * n);
    j.pool.num_worlds = n; j.pool.num_dims = 1; j.pool.size_x = sx; j.pool.size_y = sy; j.pool.size_z = sz;
    j.envs = up<EnvState>(nullptr, n);
    j.entries = up<DeltaEntry>(nullptr, (size_t)n * mc::DELTA_TABLE_CAPACITY);
    j.queue = up<ScheduledBlockTick>(nullptr, (size_t)n * mc::MAX_BLOCK_TICKS_PER_ENV);
    j.edits = up(edits, (size_t)n * per * 6); j.per = per; j.out = up<uint32_t>(nullptr, vol * n * ticks);
    j.n = n; j.ticks = ticks;
    cudaDeviceSetLimit(cudaLimitStackSize, 16384);
    flow<<<(n + 63) / 64, 64>>>(j);
    cudaMemcpy(out, j.out, vol * n * ticks * 4, cudaMemcpyDeviceToHost);
    const int e = cudaGetLastError();
    if (e) fprintf(stderr, "CUDA: %s\n", cudaGetErrorString((cudaError_t)e));
    void* all[] = {(void*)j.reg.blocks, (void*)j.reg.items, (void*)j.reg.entities, j.pool.blocks, j.pool.meta, j.pool.heightmap, j.pool.biomes, j.envs, j.entries, j.queue, (void*)j.edits, j.out};
    for (void* p : all) cudaFree(p);
    return e;
}
