// The kernels that make the ground, shared by the two card programs: world.cu (chunks alone) and world_decorate.cu
#pragma once
#include "mccuda/terrain.hpp"
#include <chrono>
#include <cstdio>
#include <cstdlib>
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
// Each column has a thread of its own. The aquifers' caches are filled first, so that the columns only read them.
__global__ void forget(const TerrainState* t, TerrainWork* w, int chunks) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;
    if (i >= chunks) return;
    for (int g = 0; g < NR_NUM_CELL_GRIDS; g++) if (grid_size(w[i].cells.grid[g])) w[i].cells.grid[g].values = w[i].corners[g];
    terrain_forget(*t, w[i]);
    for (int c = 0; c < 256; c++) for (int n = 0; n < 12; n++) w[i].carved[c][n] = 0;
}
__global__ void surfaces(const TerrainState* t, TerrainWork* w, int chunks) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;
    if (i < chunks * AQUIFER_SURFACES && w[i / AQUIFER_SURFACES].dim == 0) terrain_surface(*t, w[i / AQUIFER_SURFACES], i % AQUIFER_SURFACES);
}
__global__ void ceilings(const TerrainState* t, TerrainWork* w, int chunks) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;
    if (i < chunks && w[i].dim == 0) terrain_ceiling(*t, w[i]);
}
__global__ void centres(const TerrainState* t, TerrainWork* w, int chunks) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;
    if (i < chunks * AQUIFER_CENTRES && w[i / AQUIFER_CENTRES].dim == 0) terrain_centre(*t, w[i / AQUIFER_CENTRES], i % AQUIFER_CENTRES);
}
__global__ void ground(const TerrainState* t, TerrainWork* w, int chunks) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;
    if (i < chunks * 256) terrain_ground_column(*t, w[i / 256], i % 16, i / 16 % 16);
}
__global__ void carve(const TerrainState* t, TerrainWork* w, int chunks) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;
    if (i < chunks * 289 && w[i / 289].dim != 2) terrain_carve_from(*t, w[i / 289], i % 289 % 17 - 8, i % 289 / 17 - 8);
}
__global__ void columns(const TerrainState* t, TerrainWork* w, uint16_t* blocks, int cells, int chunks) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;
    if (i < chunks * 256) terrain_column(*t, w[i / 256], blocks + (size_t)(i / 256) * cells, i % 16, i / 16 % 16);
}
__global__ void names(const TerrainState* t, TerrainWork* w, uint8_t* out, int cells, int chunks) {
    size_t i = blockIdx.x * (size_t)blockDim.x + threadIdx.x;
    if (i >= (size_t)cells * chunks) return;
    TerrainWork& c = w[i / cells];
    int k = (int)(i % cells);
    out[i] = (uint8_t)block_biome(*t, c, c.cx * 16 + k % 16, dimension(c.dim).low + k / 256, c.cz * 16 + k / 16 % 16);
}

// How long each stage takes, when MCSIM_TIMES is set
struct StageClock {
    bool on = std::getenv("MCSIM_TIMES") != nullptr;
    std::chrono::steady_clock::time_point last;
    void start() { if (on) { cudaDeviceSynchronize(); last = std::chrono::steady_clock::now(); } }
    void stage(const char* name) {
        if (!on) return;
        cudaDeviceSynchronize();
        auto now = std::chrono::steady_clock::now();
        fprintf(stderr, "stage %-10s %9.1f ms\n", name, std::chrono::duration<double, std::milli>(now - last).count());
        last = now;
    }
};
static int groups(long long n) { return (int)((n + 63) / 64); }

// From the biomes to the blocks, once the corners are known; grounds: what to run just before the columns of the ground, if anything
static void card_ground(const TerrainState* t, TerrainWork* w, int chunks, StageClock& clock) {
    forget<<<groups(chunks), 64>>>(t, w, chunks);
    surfaces<<<groups((long long)chunks * AQUIFER_SURFACES), 64>>>(t, w, chunks);
    ceilings<<<groups(chunks), 64>>>(t, w, chunks);
    centres<<<groups((long long)chunks * AQUIFER_CENTRES), 64>>>(t, w, chunks);
    clock.stage("aquifers");
    ground<<<groups((long long)chunks * 256), 64>>>(t, w, chunks);
    clock.stage("ground");
}
static void card_columns(const TerrainState* t, TerrainWork* w, uint16_t* blocks, int cells, int chunks, StageClock& clock) {
    carve<<<groups((long long)chunks * 289), 64>>>(t, w, chunks);
    clock.stage("carve");
    columns<<<groups((long long)chunks * 256), 64>>>(t, w, blocks, cells, chunks);
    clock.stage("columns");
}
