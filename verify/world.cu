// World generation on the card, for the verifier: many chunks at once, in four steps
#include "mccuda/terrain.hpp"
#include <cstdio>
#include <memory>
using namespace mccuda;

__global__ void corners(const TerrainState* t, TerrainWork* w, int chunks) {
    long long all = (long long)chunks * NR_NUM_CELL_GRIDS * GRID_VALUES;
    long long i = blockIdx.x * (long long)blockDim.x + threadIdx.x;
    if (i >= all) return;
    TerrainWork& c = w[i / (NR_NUM_CELL_GRIDS * GRID_VALUES)];
    int g = (int)(i / GRID_VALUES % NR_NUM_CELL_GRIDS), k = (int)(i % GRID_VALUES);
    if (k < grid_size(c.cells.grid[g])) terrain_corner(*t, c, g, k);
}
__global__ void start(TerrainWork* w, int dim, int x0, int z0, int nx, int chunks) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;
    if (i < chunks) terrain_grids(w[i], dim, x0 + i % nx, z0 + i / nx);
}
__global__ void biomes(const TerrainState* t, TerrainWork* w, int chunks) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;
    if (i < chunks * 36) terrain_biomes(*t, w[i / 36], i % 36);
}
__global__ void ground(const TerrainState* t, TerrainWork* w, int chunks) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;
    if (i >= chunks) return;
    for (int g = 0; g < NR_NUM_CELL_GRIDS; g++) if (grid_size(w[i].cells.grid[g])) w[i].cells.grid[g].values = w[i].corners[g];
    terrain_ground(*t, w[i]);
}
__global__ void columns(const TerrainState* t, TerrainWork* w, uint16_t* blocks, int cells, int chunks) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;
    if (i < chunks) terrain_columns(*t, w[i], blocks + (size_t)i * cells);
}
__global__ void names(const TerrainState* t, TerrainWork* w, uint8_t* out, int cells, int chunks) {
    size_t i = blockIdx.x * (size_t)blockDim.x + threadIdx.x;
    if (i >= (size_t)cells * chunks) return;
    TerrainWork& c = w[i / cells];
    int k = (int)(i % cells);
    out[i] = (uint8_t)block_biome(*t, c, c.cx * 16 + k % 16, dimension(c.dim).low + k / 256, c.cz * 16 + k / 16 % 16);
}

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
    auto groups = [](long long n) { return (int)((n + 63) / 64); };
    start<<<groups(chunks), 64>>>(w, dim, x0, z0, nx, chunks);
    corners<<<groups((long long)chunks * NR_NUM_CELL_GRIDS * GRID_VALUES), 64>>>(t, w, chunks);
    biomes<<<groups(chunks * 36), 64>>>(t, w, chunks);
    ground<<<groups(chunks), 64>>>(t, w, chunks);
    columns<<<groups(chunks), 64>>>(t, w, b, cells, chunks);
    cudaEventRecord(e[1]);
    names<<<groups((long long)cells * chunks), 64>>>(t, w, k, cells, chunks);
    cudaDeviceSynchronize();
    float took = 0; cudaEventElapsedTime(&took, e[0], e[1]); *ms = took;
    cudaMemcpy(blocks, b, sizeof *b * cells * chunks, cudaMemcpyDeviceToHost); cudaMemcpy(kinds, k, (size_t)cells * chunks, cudaMemcpyDeviceToHost);
    int error = (int)cudaGetLastError();
    cudaFree(t); cudaFree(w); cudaFree(b); cudaFree(k); cudaFree(tree[0]); cudaFree(tree[1]);
    return error;
}
