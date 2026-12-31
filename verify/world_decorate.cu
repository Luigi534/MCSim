// World generation on the card with the decorations and the buildings, for the verifier
#include "world_kernels.cuh"
#include "mccuda/features.hpp"
#include <cstring>
#include <fstream>
#include <memory>
#include <vector>

// ------------------------------------------------------------------------------------------------ decorations and buildings
// A region of the card: nx x nz chunks to give, inside two rings more. One thread a region, one chunk a launch: the display's watchdog.
// The ground bends around the buildings
__global__ void beards(TerrainWork* w, const Buildings* const* built, const WorldPlan* plan, Beard* beard, int region, int chunks) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;
    if (i >= chunks) return;
    const Buildings* b = built[region];
    if (b) { find_beard(*b, *plan, w[i].cx, w[i].cz, beard[i]); w[i].beard = beard[i].any ? &beard[i] : nullptr; } else w[i].beard = nullptr;
}
__global__ void ready(FeatureLevel* levels, const TerrainWork* w, int per, int chunks) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;
    if (i >= chunks) return;
    FeatureLevel l = levels[i / per];
    int c = i % per;
    uint16_t* to = l.states + (size_t)c * 256 * l.height;
    for (size_t k = 0; k < (size_t)256 * l.height; k++) to[k] = block_state(to[k]);
    l.biomes[c] = w[c];
    feature_ready(l, c);
}
// A chunk writes itself and the eight around, so chunks three apart can have their turn together. Wave x + 3 * z keeps every
// pair that does share blocks in the game's order (z, then x). Each lane of a region has its own scratch.
__global__ void decorate(FeatureLevel* levels, FeatureWork* works, PieceWork* pieces, int regions, int lanes, int wave) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;
    if (i >= regions * lanes) return;
    FeatureLevel l = levels[i / lanes];
    int low = wave - (l.nx - 2), z = (low > 0 ? (low + 2) / 3 : 0);
    if (z < 1) z = 1;
    z += i % lanes;
    int x = wave - 3 * z;
    if (z > l.nz - 2 || x < 1 || x > l.nx - 2) return;
    l.work = works + i; l.pieces = pieces + i;
    decorate_chunk(l, l.x0 + x, l.z0 + z, nullptr);
}

static std::vector<char> file_of(const char* name) {
    std::ifstream in(name, std::ios::binary);
    return std::vector<char>((std::istreambuf_iterator<char>(in)), {});
}
#define CHECK(x) do { cudaError_t e_ = (x); if (e_ != cudaSuccess) { fprintf(stderr, "card: %s at line %d\n", cudaGetErrorString(e_), __LINE__); return (int)e_; } } while (0)
template <typename T> static T* up(const T* from, size_t n) {
    T* to = nullptr;
    if (cudaMalloc(&to, n * sizeof(T)) != cudaSuccess) return nullptr;
    cudaMemcpy(to, from, n * sizeof(T), cudaMemcpyHostToDevice);
    return to;
}

// spots: x, z of each region's first chunk. states: region after region, chunk after chunk, [y][z][x]. ms: making them all, buildings included
extern "C" __declspec(dllexport) int world_decorated_gpu(long long seed, int dim, const int* spots, int regions, int nx, int nz, int structures, unsigned short* states, double* ms) {
    auto host = std::make_unique<TerrainState>();
    terrain_init(*host, seed);
    auto plan = std::make_unique<WorldPlan>();
    plan_world(*host, *plan);
    static std::vector<char> file = file_of("../build/structures.bin");
    StructureData made;
    if (file.empty() || !StructureData::view(made, file.data(), (const int32_t*)file.data())) { fprintf(stderr, "no build/structures.bin\n"); return -1; }
    CHECK(cudaDeviceSetLimit(cudaLimitStackSize, 32 * 1024));
    cudaEvent_t e[2]; CHECK(cudaEventCreate(&e[0])); CHECK(cudaEventCreate(&e[1]));

    char* file_up = up(file.data(), file.size());
    StructureData made_up; StructureData::view(made_up, file_up, (const int32_t*)file.data());
    StructureData* d_made = up(&made_up, 1);
    auto work = std::make_unique<FeatureWork>();
    feature_work(*work, *host);
    BiomeNode* tree[2];
    size_t size[2] = {OVERWORLD_BIOME_NODES * sizeof(BiomeNode), NETHER_BIOME_NODES * sizeof(BiomeNode)};
    for (int i = 0; i < 2; i++) { CHECK(cudaMalloc(&tree[i], size[i])); cudaMemcpy(tree[i], host->tree[i], size[i], cudaMemcpyHostToDevice); }
    auto there = std::make_unique<TerrainState>(*host);
    there->tree[0] = tree[0]; there->tree[1] = tree[1];
    TerrainState* t = up(there.get(), 1);
    WorldPlan* d_plan = up(plan.get(), 1);

    Dimension d = dimension(dim);
    int wx = nx + 4, wz = nz + 4, per = wx * wz, chunks = per * regions;
    size_t cells = (size_t)256 * d.height;

    // The buildings are decided on the processor
    cudaEventRecord(e[0]);
    std::vector<Buildings*> built(regions, nullptr);
    if (structures) {
        auto b = std::make_unique<Buildings>();
        auto own = std::make_unique<BuilderWork>();
        for (int i = 0; i < regions; i++) {
            b->starts = b->pieces = b->junctions = b->overflows = 0;
            Builder make{*host, made, *plan, *own, *b, dim, 0, 0, {}, {}};
            for (int z = spots[2 * i + 1] - 10; z < spots[2 * i + 1] + nz + 10; z++) for (int x = spots[2 * i] - 10; x < spots[2 * i] + nx + 10; x++) make.chunk(x, z);
            if (b->overflows) return -2;
            built[i] = up(b.get(), 1);
            if (!built[i]) return -3;
        }
    }
    Buildings** d_built = up(built.data(), regions);

    uint16_t* blocks; int16_t* heights; TerrainWork* w; ChunkBiomes* kinds; Beard* beard; FeatureWork* works; PieceWork* pieces;
    CHECK(cudaMalloc(&blocks, chunks * cells * sizeof *blocks));
    CHECK(cudaMalloc(&heights, (size_t)chunks * HEIGHT_KINDS * 256 * sizeof *heights));
    CHECK(cudaMalloc(&kinds, chunks * sizeof *kinds));
    CHECK(cudaMalloc(&w, per * sizeof *w));
    CHECK(cudaMalloc(&beard, per * sizeof *beard));
    int lanes = (wx - 2 + 2) / 3;
    CHECK(cudaMalloc(&works, (size_t)regions * lanes * sizeof *works));
    CHECK(cudaMalloc(&pieces, (size_t)regions * lanes * sizeof *pieces));
    for (int i = 0; i < regions * lanes; i++) cudaMemcpy(works + i, work.get(), sizeof *work, cudaMemcpyHostToDevice);
    std::vector<FeatureLevel> levels;
    for (int i = 0; i < regions; i++) {
        FeatureLevel l{t, dim, spots[2 * i] - 2, spots[2 * i + 1] - 2, wx, wz, d.low, d.height, d.sea, blocks + (size_t)i * per * cells,
                       heights + (size_t)i * per * HEIGHT_KINDS * 256, kinds + (size_t)i * per, works + i, 0, 0, {}, d_made, pieces + i};
        l.buildings = built[i];
        levels.push_back(l);
    }
    FeatureLevel* d_levels = up(levels.data(), regions);

    for (int i = 0; i < regions; i++) {                     // the ground, a region at a time
        start<<<groups(per), 64>>>(w, dim, spots[2 * i] - 2, spots[2 * i + 1] - 2, wx, per);
        corners<<<groups((long long)per * NR_NUM_CELL_GRIDS * GRID_VALUES), 64>>>(t, w, per);
        biomes<<<groups(per * 36), 64>>>(t, w, per);
        beards<<<groups(per), 64>>>(w, (const Buildings* const*)d_built, d_plan, beard, i, per);
        StageClock clock;
        clock.start();
        card_ground(t, w, per, clock);
        card_columns(t, w, blocks + (size_t)i * per * cells, (int)cells, per, clock);
        ready<<<groups(per), 64>>>(d_levels + i, w, per, per);
        CHECK(cudaDeviceSynchronize());
    }
    for (int wave = 4; wave <= (wx - 2) + 3 * (wz - 2); wave++) {
        // one thread a block: chunks take different paths, and threads that share a warp would wait for each other
        decorate<<<regions * lanes, 1>>>(d_levels, works, pieces, regions, lanes, wave);
        CHECK(cudaDeviceSynchronize());
    }
    cudaEventRecord(e[1]); CHECK(cudaDeviceSynchronize());
    float took = 0; cudaEventElapsedTime(&took, e[0], e[1]); *ms = took;

    int over = 0;
    for (int i = 0; i < regions * lanes; i++) {
        cudaMemcpy(work.get(), works + i, sizeof *work, cudaMemcpyDeviceToHost);
        over += work->overflows;
    }
    for (int i = 0; i < regions; i++) {
        for (int z = 0; z < nz; z++) for (int x = 0; x < nx; x++)
            CHECK(cudaMemcpy(states + ((size_t)i * nx * nz + z * nx + x) * cells, blocks + ((size_t)i * per + (z + 2) * wx + x + 2) * cells, cells * sizeof *states, cudaMemcpyDeviceToHost));
        for (int c = 0; c < nx * nz; c++) settle_air(states + ((size_t)i * nx * nz + c) * cells, d.height);
        if (built[i]) cudaFree(built[i]);
    }
    void* all[] = {blocks, heights, kinds, w, beard, works, pieces, d_levels, d_built, d_plan, t, tree[0], tree[1], d_made, file_up};
    for (void* p : all) cudaFree(p);
    return over ? -4 : 0;
}
