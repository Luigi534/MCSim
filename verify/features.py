"""Chunks with their decorations (ores, trees, plants...), the real game's against MCSim's, block by block.
Both sides decorate the same chunks in the same order, with the decorations MCSim has.
python features.py [--seed N] [--size 5] [--spots 4] [--dim overworld,nether,end] [--only names] [--each] [--show 8]"""
import argparse, collections, ctypes, os, sys, re
import numpy as np
import game, scenes
from terrain import DIMS
sys.path.insert(0, os.path.join(game.HERE, "..", "tools"))
from jigsaw_nbt import encode_block_meta


def meaning(state, blocks):
    name, _, props = state.replace("minecraft:", "").rstrip("]").partition("[")
    return blocks[name], encode_block_meta(name, dict(p.split("=") for p in props.split(",") if p))


def main():
    p = argparse.ArgumentParser()
    p.add_argument("--seed", type=int, default=12345); p.add_argument("--size", type=int, default=5); p.add_argument("--spots", type=int, default=4)
    p.add_argument("--dim", default="overworld,nether,end"); p.add_argument("--show", type=int, default=8); p.add_argument("--at", default="")
    p.add_argument("--only", default=""); p.add_argument("--biomes", default="", help="spots in these biomes")
    p.add_argument("--part", type=int, default=0); p.add_argument("--parts", type=int, default=1, help="only one spot out of so many, to share the work")
    a = p.parse_args()
    dll = ctypes.CDLL(os.path.abspath(os.path.join(game.WORK, "world_cpu.dll")))
    dll.world_feature_name.restype = dll.world_biome_name.restype = ctypes.c_char_p
    features, kinds = [], []
    while (n := dll.world_feature_name(len(features))) is not None: features.append(n.decode())
    while (n := dll.world_biome_name(len(kinds))) is not None: kinds.append(n.decode().lower())
    mine = [bool(dll.world_feature_written(i)) and (not a.only or re.fullmatch(a.only.replace(",", "|"), f) is not None) for i, f in enumerate(features)]
    only = np.zeros(len(features) // 64 + 1, "<u8")
    for i, w in enumerate(mine):
        if w: only[i // 64] |= np.uint64(1) << np.uint64(i % 64)
    blocks = scenes.ids()
    names = {v: k for k, v in blocks.items()}
    r = np.random.default_rng(a.seed & 0xFFFFFFFF)
    base = os.path.abspath(os.path.join(game.WORK, "features-%d" % os.getpid()))
    open(base + ".only", "w").write("\n".join("minecraft:" + f for f, w in zip(features, mine) if w))
    ptr = lambda v: v.ctypes.data_as(ctypes.c_void_p)
    jobs, plan = ["seed %d false" % a.seed], []
    for dim in a.dim.split(","):
        if a.at: spots = [tuple(map(int, a.at.split(",")))]
        elif a.biomes:
            xz = r.integers(-30000, 30000, (20000, 2)).astype("<i4")
            found = np.zeros((len(xz), 2), "<u8")
            dll.world_biomes_at(ctypes.c_longlong(a.seed), DIMS[dim][0], ptr(xz), len(xz), ptr(found))
            spots = []
            for b in range(len(kinds)):
                if a.biomes != "all" and kinds[b] not in a.biomes.split(","): continue
                has = np.nonzero(found[:, b // 64] >> np.uint64(b % 64) & np.uint64(1))[0]
                spots += [(int(x) // 16 - a.size // 2, int(z) // 16 - a.size // 2) for x, z in xz[has[:a.spots]]]
        else: spots = [tuple(int(v) for v in r.integers(100, 1500, 2) * r.choice([-1, 1], 2)) for _ in range(a.spots)]
        apart = []                      # a chunk is decorated once only
        for x, z in spots:
            if all(max(abs(x - u), abs(z - v)) >= a.size + 5 for u, v in apart): apart.append((x, z))
        for x, z in apart[a.part::a.parts]:
            f = "%s-%d" % (base, len(plan))
            plan.append((dim, x, z, f))
            jobs.append("decorate %s minecraft:%s %d %d %d %d %s" % (f, DIMS[dim][1], x, z, a.size, a.size, base + ".only"))
    open(base + ".jobs", "w").write("\n".join(jobs))
    game.oracle(base + ".jobs", "-", "World")
    total, wrong, where = collections.defaultdict(lambda: np.zeros(4)), collections.defaultdict(collections.Counter), {}
    for dim, x, z, f in plan:
        number, _, low, height = DIMS[dim]
        chunks, cells = a.size * a.size, 256 * height
        raw = np.fromfile(f, "<u2").reshape(chunks, -1)[:, :cells]
        states = open(f + ".names").read().split()
        ids = np.array([b + (m << 16) for b, m in (meaning(s, blocks) for s in states)], np.uint32)
        real = ids[raw]
        b, m = np.zeros((chunks, cells), np.uint16), np.zeros((chunks, cells), np.uint8)
        dll.world_decorated(ctypes.c_longlong(a.seed), number, x, z, a.size, a.size, ptr(only), ptr(b), ptr(m))
        ours = b | m.astype(np.uint32) << 16
        ground = np.zeros_like(b); biomes = np.zeros_like(m)
        dll.world_terrain(ctypes.c_longlong(a.seed), number, x, z, a.size, a.size, ptr(ground), ptr(biomes))
        bad, added = real != ours, (real != ground) | (ours != ground)
        total[dim] += [bad.sum(), added.sum(), (bad.sum(1) == 0).sum(), chunks]
        for i, k in zip(*np.nonzero(bad)):
            pair = tuple("%s%s" % (names[int(v[i, k]) & 0xFFFF], "" if v[i, k] < 65536 else "/%d" % (v[i, k] >> 16)) for v in (real, ours))
            wrong[dim][pair] += 1
            where.setdefault((dim, pair), (int((x + i % a.size) * 16 + k % 16), int(low + k // 256), int((z + i // a.size) * 16 + k // 16 % 16)))
        for end in ("", ".names"): os.remove(f + end)
    os.remove(base + ".jobs"); os.remove(base + ".only")
    print("%d decorations of %d" % (sum(mine), len(mine)))
    for dim, (b, n, same, chunks) in total.items():
        print("%-9s %d blocks added or changed, %.4f %% of them the same, %d of %d chunks identical to the last block" % (dim, n, 100 - 100 * b / max(n, 1), same, chunks))
        for pair, c in wrong[dim].most_common(a.show):
            print("    %7d  the game %s, MCSim %s, first at %s" % (c, *pair, where[dim, pair]))


if __name__ == "__main__":
    main()
