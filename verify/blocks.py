"""Chunks with their structures and decorations, the real game's against MCSim's, block by block, around structures that are built.
python blocks.py [--seed N] [--set shipwrecks] [--spots 6] [--size 5]"""
import argparse, collections, ctypes, os, sys
import numpy as np
import game
from features import number, label
sys.path.insert(0, os.path.join(game.HERE, "..", "tools"))
from compile_states import States

BUILT = {"buried_treasures", "shipwrecks", "igloos", "swamp_huts"}


def main():
    p = argparse.ArgumentParser()
    p.add_argument("--seed", type=int, default=12345); p.add_argument("--set", default="shipwrecks,buried_treasures,igloos,swamp_huts")
    p.add_argument("--spots", type=int, default=6); p.add_argument("--size", type=int, default=5); p.add_argument("--show", type=int, default=8)
    a = p.parse_args()
    os.chdir(game.HERE)         # world_cpu.cpp reads ../build/structures.bin
    dll = ctypes.CDLL(os.path.abspath(os.path.join(game.WORK, "world_cpu.dll")))
    for f in (dll.world_set_name, dll.world_structure_set_name): f.restype = ctypes.c_char_p
    def names(f):
        out = []
        while (n := f(len(out))) is not None: out.append(n.decode())
        return out
    grids, sets = names(dll.world_set_name), names(dll.world_structure_set_name)
    ptr = lambda v: v.ctypes.data_as(ctypes.c_void_p)

    def starts(name, x0, z0, n):
        here = np.zeros((n, n), np.uint8)
        dll.world_structure_chunks(ctypes.c_longlong(a.seed), grids.index(name), x0, z0, n, n, ptr(here))
        chunks = np.array([(x0 + int(x), z0 + int(z)) for z, x in np.argwhere(here)], np.int32).reshape(-1, 2)
        out = np.zeros(len(chunks), np.int32)
        if len(chunks): dll.world_starts(ctypes.c_longlong(a.seed), 0, sets.index(name), ptr(chunks), len(chunks), ptr(out))
        return [(int(x), int(z)) for (x, z), s in zip(chunks, out) if s >= 0]

    r = np.random.default_rng(a.seed & 0xFFFFFFFF)
    others = [n for n in grids if n not in BUILT and n not in ("end_cities", "nether_complexes", "nether_fossils")]
    plan = []
    for name in a.set.split(","):
        found, tried = 0, set()
        while found < a.spots:
            x0, z0 = (int(v) for v in r.integers(-2000, 2000, 2))
            for x, z in starts(name, x0, z0, 96):
                if (x, z) in tried or found >= a.spots: continue
                tried.add((x, z))
                if any(starts(o, x - 8, z - 8, 17) for o in others): continue      # something not built yet is near
                if any(abs(x - u) < 12 and abs(z - v) < 12 for _, u, v in plan): continue
                plan.append((name, x, z)); found += 1
                break
    base = os.path.abspath(os.path.join(game.WORK, "blocks-%d" % os.getpid()))
    jobs = ["seed %d true" % a.seed] + ["decorate %s-%d minecraft:overworld %d %d %d %d -" % (base, i, x - a.size // 2, z - a.size // 2, a.size, a.size) for i, (_, x, z) in enumerate(plan)]
    open(base + ".jobs", "w").write("\n".join(jobs))
    game.oracle(base + ".jobs", "-", "World")
    known = States(os.path.join(game.WORK, "states.txt"))
    total, wrong = collections.Counter(), collections.Counter()
    for i, (name, x, z) in enumerate(plan):
        f = "%s-%d" % (base, i)
        cells, chunks = 256 * 384, a.size * a.size
        raw = np.fromfile(f, "<u2").reshape(chunks, cells)
        real = np.array([number(s, known) for s in open(f + ".names").read().split()], np.uint16)[raw]
        made = []
        for build in (1, 0):
            ours = np.zeros((chunks, cells), np.uint16)
            dll.world_decorated(ctypes.c_longlong(a.seed), 0, x - a.size // 2, z - a.size // 2, a.size, a.size, None, ptr(ours), build)
            made.append(ours)
        bad = real != made[0]
        theirs = int((made[0] != made[1]).sum())
        total["spots"] += 1; total["same"] += not bad.any(); total["off"] += int(bad.sum()); total["built"] += theirs
        print("%-18s chunk %6d %6d: %6d blocks from the structure, %6d blocks differ" % (name, x, z, theirs, bad.sum()))
        for c, k in zip(*np.nonzero(bad)):
            wrong[(label(int(real[c, k]), known), label(int(made[0][c, k]), known))] += 1
    for (g, m), n in wrong.most_common(a.show): print("    game %s, sim %s: %d" % (g, m, n))
    print("%d of %d areas identical to the last block; %d blocks differ; %d blocks came from structures" % (total["same"], total["spots"], total["off"], total["built"]))


if __name__ == "__main__":
    main()
