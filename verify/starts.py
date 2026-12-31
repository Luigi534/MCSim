"""Which structure starts where: the real game's against MCSim's, in the chunks the grids allow. python starts.py [--seed N] [--per 60]"""
import argparse, collections, ctypes, os
import numpy as np
import game
from terrain import DIMS


def main():
    p = argparse.ArgumentParser()
    p.add_argument("--seed", type=int, default=12345); p.add_argument("--per", type=int, default=60, help="chunks tried for each set"); p.add_argument("--show", type=int, default=3)
    a = p.parse_args()
    os.chdir(game.HERE)         # world_cpu.cpp reads ../build/structures.bin
    dll = ctypes.CDLL(os.path.abspath(os.path.join(game.WORK, "world_cpu.dll")))
    for f in (dll.world_set_name, dll.world_structure_name, dll.world_structure_set_name): f.restype = ctypes.c_char_p
    def names(f):
        out = []
        while (n := f(len(out))) is not None: out.append(n.decode())
        return out
    grids, structures, sets = names(dll.world_set_name), names(dll.world_structure_name), names(dll.world_structure_set_name)
    ptr = lambda v: v.ctypes.data_as(ctypes.c_void_p)
    r = np.random.default_rng(a.seed & 0xFFFFFFFF)
    held = np.zeros((128, 2), np.int32)
    dll.world_strongholds(ctypes.c_longlong(a.seed), ptr(held))
    nether = {"nether_complexes", "nether_fossils"}
    plan = []
    for k, name in enumerate(sets):
        dim = "nether" if name in nether else "end" if name == "end_cities" else "overworld"
        if name == "strongholds":
            chunks = [tuple(int(v) for v in c) for c in held[:a.per]]
        else:
            chunks = []
            while len(chunks) < a.per:
                x0, z0 = (int(v) for v in r.integers(-3000, 3000, 2))
                out = np.zeros((128, 128), np.uint8)
                dll.world_structure_chunks(ctypes.c_longlong(a.seed), grids.index(name), x0, z0, 128, 128, ptr(out))
                found = np.argwhere(out)
                chunks += [(x0 + int(x), z0 + int(z)) for z, x in r.permutation(found)[:3]]
            chunks = chunks[:a.per]
        plan.append((k, name, dim, chunks))
    base = os.path.abspath(os.path.join(game.WORK, "starts-%d" % os.getpid()))
    jobs = ["seed %d true" % a.seed]
    for k, name, dim, chunks in plan:
        open("%s-%d.chunks" % (base, k), "w").write("\n".join("%d %d" % c for c in chunks))
        jobs.append("starts %s-%d minecraft:%s %s-%d.chunks" % (base, k, DIMS[dim][1], base, k))
    open(base + ".jobs", "w").write("\n".join(jobs))
    game.oracle(base + ".jobs", "-", "World")
    print("%-20s %7s %7s %7s %7s %10s" % ("set", "chunks", "game", "same", "wrong", "undecided"))
    total = collections.Counter()
    for k, name, dim, chunks in plan:
        real = {}
        for line in open("%s-%d" % (base, k)):
            x, z, s = line.split()
            real.setdefault((int(x), int(z)), []).append(s)
        flat = np.array(chunks, np.int32)
        out = np.zeros(len(chunks), np.int32)
        dll.world_starts(ctypes.c_longlong(a.seed), DIMS[dim][0], k, ptr(flat), len(chunks), ptr(out))
        dll.world_set_members.restype = ctypes.c_int
        member = {structures[dll.world_set_members(k, i)] for i in range(64) if dll.world_set_members(k, i) >= 0}
        n = collections.Counter()
        for c, got in zip(chunks, out):
            theirs = [s for s in real.get(c, []) if s in member]
            theirs = theirs[0] if theirs else None
            ours = None if got == -1 else "?" if got == -2 else structures[got]
            n["game"] += theirs is not None
            if ours == "?": n["undecided"] += 1
            elif ours == theirs: n["same"] += 1
            else:
                n["wrong"] += 1
                if n["wrong"] <= a.show: print("    %s chunk %d %d: game %s, sim %s" % (name, c[0], c[1], theirs, ours))
        total += n
        print("%-20s %7d %7d %7d %7d %10d" % (name, len(chunks), n["game"], n["same"], n["wrong"], n["undecided"]))
    print("decided %d, wrong %d, not decided yet %d" % (total["same"] + total["wrong"], total["wrong"], total["undecided"]))


if __name__ == "__main__":
    main()
