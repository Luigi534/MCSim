"""The ground of whole chunks from a seed, before trees and buildings: the real game's against MCSim's, block by block.
python terrain.py [--seed N] [--size 6] [--spots 4] [--dim overworld,nether,end] [--show 8]"""
import argparse, collections, ctypes, os, sys, time
import numpy as np
import game, scenes

DIMS = {"overworld": (0, "overworld", -64, 384), "nether": (1, "the_nether", 0, 128), "end": (2, "the_end", 0, 128)}


def main():
    p = argparse.ArgumentParser()
    p.add_argument("--seed", type=int, default=12345); p.add_argument("--size", type=int, default=6); p.add_argument("--spots", type=int, default=4)
    p.add_argument("--dim", default="overworld,nether,end"); p.add_argument("--show", type=int, default=8); p.add_argument("--at", default="")
    p.add_argument("--biomes", action="store_true", help="spots chosen so that every biome of the dimension is met")
    p.add_argument("--gpu", action="store_true", help="on the card (build_world.bat gpu) rather than the processor")
    a = p.parse_args()
    dll = ctypes.CDLL(os.path.abspath(os.path.join(game.WORK, "world_cpu.dll")))
    dll.world_biome_name.restype = ctypes.c_char_p
    card = ctypes.CDLL(os.path.abspath(os.path.join(game.WORK, "world.dll"))) if a.gpu else None
    ours_biomes = []
    while (n := dll.world_biome_name(len(ours_biomes))) is not None: ours_biomes.append("minecraft:" + n.decode().lower())
    blocks = {k.lower(): v for k, v in scenes.ids().items()}
    names = {v: k for k, v in blocks.items()}
    r = np.random.default_rng(a.seed & 0xFFFFFFFF)
    base = os.path.abspath(os.path.join(game.WORK, "terrain-%d" % os.getpid()))
    jobs, plan = ["seed %d false" % a.seed], []
    for dim in a.dim.split(","):
        spots = [tuple(map(int, a.at.split(",")))] if a.at else ([(-a.size // 2, -a.size // 2)] if dim != "overworld" else [(600, 600)]) + [tuple(int(v) for v in r.integers(-1500, 1500, 2)) for _ in range(a.spots - 1)]
        if a.biomes:
            xz = r.integers(-30000, 30000, (20000, 2)).astype("<i4")
            found = np.zeros((len(xz), 2), "<u8")
            dll.world_biomes_at(ctypes.c_longlong(a.seed), DIMS[dim][0], xz.ctypes.data_as(ctypes.c_void_p), len(xz), found.ctypes.data_as(ctypes.c_void_p))
            spots = []
            for b in range(len(ours_biomes)):
                has = np.nonzero(found[:, b // 64] >> np.uint64(b % 64) & np.uint64(1))[0]
                spots += [(int(x) // 16 - a.size // 2, int(z) // 16 - a.size // 2) for x, z in xz[has[:a.spots]]]
        for x, z in spots:
            f = "%s-%d" % (base, len(plan))
            plan.append((dim, x, z, f))
            jobs.append("chunks %s minecraft:%s terrain %d %d %d %d" % (f, DIMS[dim][1], x, z, a.size, a.size))
    open(base + ".jobs", "w").write("\n".join(jobs))
    game.oracle(base + ".jobs", "-", "World")
    total = collections.defaultdict(lambda: np.zeros(5))
    wrong = collections.defaultdict(collections.Counter)
    wrong_biomes = collections.defaultdict(collections.Counter)
    where, seen = {}, collections.defaultdict(set)
    for dim, x, z, f in plan:
        number, _, low, height = DIMS[dim]
        cells, chunks = 256 * height, a.size * a.size
        raw = np.fromfile(f, np.uint8).reshape(chunks, -1)
        full = raw.shape[1] // 3        # the Nether and the End go on as air above what is generated
        above = raw[:, cells * 2:full * 2].copy().view("<u2")
        there = raw[:, 1] != 255        # chunks around the spawn are already finished: nothing to compare
        there = there.reshape(a.size, a.size)
        done = np.pad(~there, 1)        # nor beside them, where their trees and ores reach
        there = ~np.any([np.roll(done, (i, k), (0, 1)) for i in (-1, 0, 1) for k in (-1, 0, 1)], 0)[1:-1, 1:-1].reshape(-1)
        raw = np.concatenate([raw[:, :cells * 2], raw[:, full * 2:full * 2 + cells]], 1)
        states = open(f + ".names").read().split("\n")
        ids = np.array([blocks[s.split("[")[0].replace("minecraft:", "")] if s else 0 for s in states], np.uint16)
        ids = np.concatenate([ids, np.zeros(65536 - len(ids), np.uint16)])
        real = ids[raw[:, :cells * 2].copy().view("<u2")]
        real_biomes = np.array([ours_biomes.index(b) for b in open(f + ".biomes").read().split()], np.uint8)[raw[:, cells * 2:]]
        mine, mine_biomes = np.zeros((chunks, cells), np.uint16), np.zeros((chunks, cells), np.uint8)
        t = time.time()
        where_to = ctypes.c_longlong(a.seed), number, x, z, a.size, a.size, mine.ctypes.data_as(ctypes.c_void_p), mine_biomes.ctypes.data_as(ctypes.c_void_p)
        took = ctypes.c_double(0)
        if a.gpu: assert card.world_terrain_gpu(*where_to, ctypes.byref(took)) == 0
        else: dll.world_terrain(*where_to)
        assert (ids[above] == blocks["air"]).all()
        mine[~there] = real[~there]
        bad = mine != real
        some = (real != blocks["air"]) | (mine != blocks["air"])
        total[dim] += [bad.sum(), some.sum(), (mine_biomes != real_biomes).sum(), ((bad.sum(1) == 0) & there).sum(), there.sum()]
        seen[dim] |= {ours_biomes[b][10:] for b in np.unique(real_biomes)}
        for i, k in zip(*np.nonzero(bad)):
            pair = (names[int(real[i, k])], names[int(mine[i, k])])
            wrong[dim][pair] += 1
            where.setdefault((dim, pair), ((x + i % a.size) * 16 + k % 16, low + k // 256, (z + i // a.size) * 16 + k // 16 % 16))
        for i, k in zip(*np.nonzero(mine_biomes != real_biomes)):
            pair = (ours_biomes[real_biomes[i, k]], ours_biomes[mine_biomes[i, k]])
            wrong_biomes[dim][pair] += 1
            where.setdefault((dim, pair), ((x + i % a.size) * 16 + k % 16, low + k // 256, (z + i // a.size) * 16 + k // 16 % 16))
        if not a.biomes or (bad.sum() or (mine_biomes != real_biomes).sum()): print("%-9s chunks %6d %6d: %7d blocks differ, %6d biomes; %.0f ms a chunk" % (dim, x, z, bad.sum(), (mine_biomes != real_biomes).sum(), (took.value or 1000 * (time.time() - t)) / chunks))
        for end in ("", ".names", ".biomes"): os.remove(f + end)
    os.remove(base + ".jobs")
    for dim, (b, n, w, same, chunks) in total.items():
        print("%-9s %.4f %% of the blocks that are not air in both, %.4f %% of the biomes, %d of %d chunks identical to the last block; biomes met: %s"
              % (dim, 100 - 100 * b / n, 100 - 100 * w / (max(chunks, 1) * 256 * DIMS[dim][3]), same, chunks, " ".join(sorted(seen[dim]))))
        for pair, c in wrong_biomes[dim].most_common(a.show):
            print("    %7d  biome %s, MCSim %s, first at %s" % (c, *pair, where[dim, pair]))
        for pair, c in wrong[dim].most_common(a.show):
            print("    %7d  the game %s, MCSim %s, first at %s" % (c, *pair, where[dim, pair]))


if __name__ == "__main__":
    main()
