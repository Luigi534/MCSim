// World generation on the processor, for the verifier: densities at given points, whole chunks
#include "mccuda/structure_placement.hpp"
#include "mccuda/strongholds.hpp"
#include "mccuda/structure_blocks.hpp"
#include "mccuda/features.hpp"
#include <algorithm>
#include <atomic>
#include <fstream>
#include <memory>
#include <thread>
#include <vector>
using namespace mccuda;

static const TerrainState& state(long long seed) {
    static std::unique_ptr<TerrainState> st;
    if (!st || st->seed != seed) { st = std::make_unique<TerrainState>(); terrain_init(*st, seed); }
    return *st;
}
// The buildings' pieces, from the file tools/compile_structures.py made
static const StructureData& buildings() {
    static std::vector<char> file;
    static StructureData d;
    if (!d.pieces) {
        std::ifstream in("../build/structures.bin", std::ios::binary);
        file.assign(std::istreambuf_iterator<char>(in), {});
        if (file.empty() || !StructureData::view(d, file.data(), reinterpret_cast<const int32_t*>(file.data()))) { fprintf(stderr, "no build/structures.bin: run verify/update_worldgen.py\n"); abort(); }
    }
    return d;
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

__declspec(dllexport) const char* world_set_name(int set) { return set < STRUCTURE_SETS ? structure_grid(set).name : nullptr; }
// out: one byte a chunk, [z][x], 1 where the set may start a structure
__declspec(dllexport) void world_structure_chunks(long long seed, int set, int x0, int z0, int nx, int nz, unsigned char* out) {
    share(nz, [&](auto next) {
        for (int k; (k = next()) >= 0;) for (int i = 0; i < nx; i++) out[k * nx + i] = structure_chunk(set, seed, x0 + i, z0 + k);
    });
}

// out: the chunk x, z of each of the 128
__declspec(dllexport) void world_strongholds(long long seed, int* out) {
    const TerrainState& st = state(seed);
    int block[STRONGHOLDS][2];
    std::vector<LegacyRandomSource> dice(STRONGHOLDS);
    stronghold_rings(seed, block, dice.data());
    share(STRONGHOLDS, [&](auto next) { for (int i; (i = next()) >= 0;) stronghold_near(st, block[i][0], block[i][1], dice[i], out[2 * i], out[2 * i + 1]); });
}

__declspec(dllexport) const char* world_structure_name(int i) { return i < STRUCTURES ? STRUCTURE_INFO[i].name : nullptr; }
__declspec(dllexport) const char* world_structure_set_name(int i) { return i < STRUCTURE_SET_COUNT ? STRUCTURE_SET_INFO[i].name : nullptr; }
__declspec(dllexport) int world_set_members(int set, int i) { return i < STRUCTURE_SET_INFO[set].count ? STRUCTURE_SET_INFO[set].member[i] : -1; }
// chunks: x, z pairs of one set in one dimension. out: the structure each starts, -1 none
__declspec(dllexport) void world_starts(long long seed, int dim, int set, const int* chunks, int n, int* out) {
    const TerrainState& st = state(seed);
    const StructureData& s = buildings();
    share(n, [&](auto next) {
        StartGround ground(st, dim);
        for (int i; (i = next()) >= 0;) out[i] = set_start(s, set, seed, ground, chunks[2 * i], chunks[2 * i + 1]);
    });
}

__declspec(dllexport) const char* world_feature_name(int i) { return feature_name(i); }
__declspec(dllexport) int world_feature_written(int i) { return feature_written(i); }

// The chunks once they and their neighbours are decorated one after the other, along x, then z, in the game's own block states.
// only: a bit for each decoration, or null. Gives how many of its lists were too short: must be 0
__declspec(dllexport) int world_decorated(long long seed, int dim, int x0, int z0, int nx, int nz, const unsigned long long* only, unsigned short* states, int structures) {
    const TerrainState& st = state(seed);
    Dimension d = dimension(dim);
    int wx = nx + 4, wz = nz + 4, all = wx * wz;
    size_t size = 256 * d.height;
    std::vector<uint16_t> s(size * all);
    std::vector<int16_t> h(static_cast<size_t>(all) * HEIGHT_KINDS * 256);
    std::vector<ChunkBiomes> kinds(all);
    auto work = std::make_unique<FeatureWork>();
    auto pieces = std::make_unique<PieceWork>();
    feature_work(*work, st);
    FeatureLevel l{&st, dim, x0 - 2, z0 - 2, wx, wz, d.low, d.height, d.sea, s.data(), h.data(), kinds.data(), work.get(), 0, 0, {}, &buildings(), pieces.get()};
    share(all, [&](auto next) {
        auto w = std::make_unique<TerrainWork>();
        for (int i; (i = next()) >= 0;) {
            uint16_t* to = s.data() + i * size;
            make_terrain(st, *w, dim, l.x0 + i % wx, l.z0 + i / wx, to);
            for (size_t k = 0; k < size; k++) to[k] = block_state(to[k]);
            kinds[i] = *w;
            feature_ready(l, i);
        }
    });
    std::vector<BuiltStructure> built;
    if (structures) { built = built_structures(buildings(), st, dim, x0 - 1, z0 - 1, nx + 2, nz + 2); l.build = build_step; l.built = &built; }
    for (int z = 1; z < wz - 1; z++) for (int x = 1; x < wx - 1; x++) decorate_chunk(l, l.x0 + x, l.z0 + z, reinterpret_cast<const uint64_t*>(only));
    for (int z = 0; z < nz; z++) for (int x = 0; x < nx; x++) std::copy_n(s.data() + ((z + 2) * wx + x + 2) * size, size, states + (z * nx + x) * size);
    return work->overflows;
}
}
