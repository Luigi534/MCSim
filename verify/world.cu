// World generation on the card, chunks alone: what compiles fast enough to work on
#include "world_kernels.cuh"
#include <memory>

extern "C" __declspec(dllexport) int world_terrain_gpu(long long seed, int dim, int x0, int z0, int nx, int nz, unsigned short* blocks, unsigned char* kinds, double* ms) {
    auto host = std::make_unique<TerrainState>();
    terrain_init(*host, seed);
    cudaDeviceSetLimit(cudaLimitStackSize, 24 * 1024);
    BiomeNode* tree[2];
    size_t size[2] = {OVERWORLD_BIOME_NODES * sizeof(BiomeNode), NETHER_BIOME_NODES * sizeof(BiomeNode)};
    for (int i = 0; i < 2; i++) { cudaMalloc(&tree[i], size[i]); cudaMemcpy(tree[i], host->tree[i], size[i], cudaMemcpyHostToDevice); host->tree[i] = tree[i]; }
    TerrainState* t; TerrainWork* w; uint16_t* b; uint8_t* k;
    int chunks = nx * nz, cells = 256 * dimension(dim).height;
    cudaMalloc(&t, sizeof *t); cudaMalloc(&w, sizeof *w * chunks); cudaMalloc(&b, sizeof *b * cells * chunks); cudaMalloc(&k, (size_t)cells * chunks);
    cudaMemcpy(t, host.get(), sizeof *t, cudaMemcpyHostToDevice);
    cudaEvent_t e[2]; cudaEventCreate(&e[0]); cudaEventCreate(&e[1]);
    cudaEventRecord(e[0]);
    StageClock clock;
    clock.start();
    start<<<groups(chunks), 64>>>(w, dim, x0, z0, nx, chunks);
    corners<<<groups((long long)chunks * NR_NUM_CELL_GRIDS * GRID_VALUES), 64>>>(t, w, chunks);
    clock.stage("corners");
    biomes<<<groups(chunks * 36), 64>>>(t, w, chunks);
    clock.stage("biomes");
    card_ground(t, w, chunks, clock);
    card_columns(t, w, b, cells, chunks, clock);
    cudaEventRecord(e[1]);
    names<<<groups((long long)cells * chunks), 64>>>(t, w, k, cells, chunks);
    cudaDeviceSynchronize();
    float took = 0; cudaEventElapsedTime(&took, e[0], e[1]); *ms = took;
    cudaMemcpy(blocks, b, sizeof *b * cells * chunks, cudaMemcpyDeviceToHost); cudaMemcpy(kinds, k, (size_t)cells * chunks, cudaMemcpyDeviceToHost);
    int error = (int)cudaGetLastError();
    cudaFree(t); cudaFree(w); cudaFree(b); cudaFree(k); cudaFree(tree[0]); cudaFree(tree[1]);
    return error;
}
