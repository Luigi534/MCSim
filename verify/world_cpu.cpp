// World generation on the processor, for the verifier: densities at given points, whole chunks
#include "mccuda/terrain.hpp"
#include <atomic>
#include <memory>
#include <thread>
#include <vector>
using namespace mccuda;

static const TerrainState& state(long long seed) {
    static std::unique_ptr<TerrainState> st;
    if (!st || st->seed != seed) { st = std::make_unique<TerrainState>(); terrain_init(*st, seed); }
    return *st;
}
template <typename F> static void share(int n, F&& f) {
    std::atomic<int> next{0};
    std::vector<std::thread> crew;
    for (int k = 0; k < 6; k++) crew.emplace_back([&] { f([&] { int i = next++; return i < n ? i : -1; }); });
    for (auto& c : crew) c.join();
}

extern "C" {
__declspec(dllexport) const char* world_density_name(int i) { return nr_name(i); }
__declspec(dllexport) const char* world_biome_name(int i) { return Biome::name(i); }

__declspec(dllexport) void world_density(long long seed, int which, const int* points, int n, float* out) {
    const TerrainState& st = state(seed);
    share(n / 64 + 1, [&](auto next) {
        CellCache none;
        for (int j; (j = next()) >= 0;) for (int i = j * 64; i < n && i < j * 64 + 64; i++) out[i] = nr_sample(st.nr, none, which, points[3 * i], points[3 * i + 1], points[3 * i + 2]);
    });
}

// Which biomes stand on each of n columns: a bit each, two longs a column
__declspec(dllexport) void world_biomes_at(long long seed, int dim, const int* xz, int n, unsigned long long* out) {
    const TerrainState& st = state(seed);
    Dimension d = dimension(dim);
    share(n, [&](auto next) {
        int16_t b[96];
        for (int i; (i = next()) >= 0;) {
            biome_column(st, dim, xz[2 * i] & ~3, xz[2 * i + 1] & ~3, d.low, d.height / 4, b);
            out[2 * i] = out[2 * i + 1] = 0;
            for (int k = 0; k < d.height / 4; k++) out[2 * i + b[k] / 64] |= 1ull << (b[k] % 64);
        }
    });
}

// blocks: chunk after chunk, [y][z][x] each; biomes the same
__declspec(dllexport) void world_terrain(long long seed, int dim, int x0, int z0, int nx, int nz, unsigned short* blocks, unsigned char* biomes) {
    const TerrainState& st = state(seed);
    Dimension d = dimension(dim);
    size_t size = 256 * d.height;
    share(nx * nz, [&](auto next) {
        auto w = std::make_unique<TerrainWork>();
        for (int i; (i = next()) >= 0;) {
            int cx = x0 + i % nx, cz = z0 + i / nx;
            make_terrain(st, *w, dim, cx, cz, blocks + i * size);
            for (int y = 0; y < d.height; y++) for (int z = 0; z < 16; z++) for (int x = 0; x < 16; x++)
                biomes[i * size + (y * 16 + z) * 16 + x] = static_cast<unsigned char>(block_biome(st, *w, cx * 16 + x, d.low + y, cz * 16 + z));
        }
    });
}
}
