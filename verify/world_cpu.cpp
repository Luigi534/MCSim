// World generation on the processor, for the verifier: densities at given points, whole chunks
#include "mccuda/features.hpp"
#include <algorithm>
#include <atomic>
#include <fstream>
#include <memory>
#include <string>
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
static const WorldPlan& plan(const TerrainState& st) {
    static WorldPlan p;
    static long long of;
    static bool made = false;
    if (!made || of != st.seed) { plan_world(st, p); of = st.seed; made = true; }
    return p;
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

// Which chunks of a square one of the sets of structures picks, whatever then comes of it: pairs x, z. Gives how many
__declspec(dllexport) int world_picked(long long seed, int set, int x0, int z0, int nx, int nz, int* out, int most) {
    const WorldPlan& p = plan(state(seed));
    int n = 0;
    for (int x = x0; x < x0 + nx; x++) for (int z = z0; z < z0 + nz; z++) if (n < most && set_starts_here(set, seed, p, x, z)) { out[2 * n] = x; out[2 * n++ + 1] = z; }
    return n;
}
// The buildings that start in n chunks, as World.java writes them, chunk after chunk with a 0 after each
__declspec(dllexport) const char* world_starts(long long seed, int dim, const int* xz, int n, int* lists_too_short) {
    const TerrainState& st = state(seed);
    const WorldPlan& p = plan(st);
    static std::string all;
    std::vector<std::string> own(n);
    std::atomic<int> over{0};
    buildings();
    share(n, [&](auto next) {
        auto w = std::make_unique<BuilderWork>();
        auto b = std::make_unique<Buildings>();
        for (int i; (i = next()) >= 0;) {
            b->starts = b->pieces = b->junctions = b->overflows = 0;
            Builder make{st, buildings(), p, *w, *b, dim, 0, 0, {}, {}};
            make.chunk(xz[2 * i], xz[2 * i + 1]);
            over += b->overflows;
            std::vector<int> order(b->starts);
            for (int k = 0; k < b->starts; k++) order[k] = k;
            std::sort(order.begin(), order.end(), [&](int x, int y) { return b->start[x].structure < b->start[y].structure; });
            std::string& o = own[i];
            auto add = [&](std::initializer_list<int> v) { for (int k : v) { o += ' '; o += std::to_string(k); } };
            for (int k : order) {
                const BuiltStart& s = b->start[k];
                o += "start "; o += structure_name(s.structure); add({s.cx, s.cz}); o += '\n';
                for (int j = s.first; j < s.first + s.count; j++) {
                    const BuiltPiece& q = b->piece[j];
                    constexpr int facing[] = {-1, -1, 2, 0, 1, 3};
                    o += "piece"; add({q.box.low.x, q.box.low.y, q.box.low.z, q.box.high.x, q.box.high.y, q.box.high.z, q.facing < 0 ? -1 : facing[q.facing], q.depth});
                    if (q.kind == PIECE_POOL) { o += " at"; add({q.at.x, q.at.y, q.at.z, q.turn, q.ground}); }
                    else if (q.templated()) { o += " at"; add({q.at.x, q.at.y, q.at.z, q.turn, q.mirror}); }
                    for (int g = q.kind == PIECE_POOL ? q.first_junction : -1; g >= 0; g = b->junction[g].next) { o += " /"; add({b->junction[g].p.x, b->junction[g].p.y, b->junction[g].p.z}); }
                    o += '\n';
                }
            }
        }
    });
    *lists_too_short = over;
    all.clear();
    for (auto& o : own) { all += o; all += '\1'; }
    return all.c_str();
}

// The ground of chunks as the buildings shape it, in the game's block states
__declspec(dllexport) void world_shaped(long long seed, int dim, int x0, int z0, int nx, int nz, unsigned short* states) {
    const TerrainState& st = state(seed);
    auto built = std::make_unique<Buildings>();
    built->starts = built->pieces = built->junctions = built->overflows = 0;
    auto own = std::make_unique<BuilderWork>();
    Builder make{st, buildings(), plan(st), *own, *built, dim, 0, 0, {}, {}};
    for (int z = z0 - 8; z < z0 + nz + 8; z++) for (int x = x0 - 8; x < x0 + nx + 8; x++) make.chunk(x, z);
    size_t size = 256 * dimension(dim).height;
    auto w = std::make_unique<TerrainWork>();
    auto beard = std::make_unique<Beard>();
    for (int i = 0; i < nx * nz; i++) {
        find_beard(*built, plan(st), x0 + i % nx, z0 + i / nx, *beard);
        w->beard = beard->any ? beard.get() : nullptr;
        make_terrain(st, *w, dim, x0 + i % nx, z0 + i / nx, states + i * size);
        for (size_t k = 0; k < size; k++) states[i * size + k] = block_state(states[i * size + k]);
    }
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
    std::unique_ptr<Buildings> built;
    if (structures) {                   // all that starts near enough to reach one of the chunks
        built = std::make_unique<Buildings>();
        built->starts = built->pieces = built->junctions = built->overflows = 0;
        auto own = std::make_unique<BuilderWork>();
        Builder make{st, buildings(), plan(st), *own, *built, dim, 0, 0, {}, {}};
        for (int z = z0 - 10; z < z0 + nz + 10; z++) for (int x = x0 - 10; x < x0 + nx + 10; x++) make.chunk(x, z);
        work->overflows += built->overflows;
        l.buildings = built.get();
    }
    share(all, [&](auto next) {
        auto w = std::make_unique<TerrainWork>();
        auto beard = std::make_unique<Beard>();
        for (int i; (i = next()) >= 0;) {
            uint16_t* to = s.data() + i * size;
            if (built) { find_beard(*built, plan(st), l.x0 + i % wx, l.z0 + i / wx, *beard); w->beard = beard->any ? beard.get() : nullptr; }
            make_terrain(st, *w, dim, l.x0 + i % wx, l.z0 + i / wx, to);
            for (size_t k = 0; k < size; k++) to[k] = block_state(to[k]);
            kinds[i] = *w;
            feature_ready(l, i);
        }
    });
    for (int z = 1; z < wz - 1; z++) for (int x = 1; x < wx - 1; x++) decorate_chunk(l, l.x0 + x, l.z0 + z, reinterpret_cast<const uint64_t*>(only));
    for (int z = 0; z < nz; z++) for (int x = 0; x < nx; x++) std::copy_n(s.data() + ((z + 2) * wx + x + 2) * size, size, states + (z * nx + x) * size);
    for (int i = 0; i < nx * nz; i++) settle_air(states + i * size, static_cast<int>(size / 256));
    return work->overflows;
}
}
