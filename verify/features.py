"""Chunks with their decorations (ores, trees, plants...), the real game's against MCSim's, block by block.
Both sides decorate the same chunks in the same order, with the decorations MCSim has.
python features.py [--seed N] [--size 5] [--spots 4] [--dim overworld,nether,end] [--only names] [--each] [--show 8]"""
import argparse, collections, ctypes, os, re, sys
import numpy as np
import game
from terrain import DIMS
sys.path.insert(0, os.path.join(game.HERE, "..", "tools"))
from compile_states import States


def number(state, states):
    name, _, props = state.replace("minecraft:", "").rstrip("]").partition("[")
    return states.of({"id": name, "properties": dict(p.split("=") for p in props.split(",") if p)})


def label(state, states):
    """A state as the game writes it, without what is as usual"""
    name, props = states.read(state)
    usual = states.read(states.default[name])[1]
    odd = ",".join("%s=%s" % (k, v) for k, v in props.items() if usual[k] != v)
    return name + ("[%s]" % odd if odd else "")


def main():
    p = argparse.ArgumentParser()
    p.add_argument("--seed", type=int, default=12345); p.add_argument("--size", type=int, default=5); p.add_argument("--spots", type=int, default=4)
    p.add_argument("--dim", default="overworld,nether,end"); p.add_argument("--show", type=int, default=8); p.add_argument("--at", default="")
    p.add_argument("--only", default=""); p.add_argument("--biomes", default="", help="spots in these biomes")
    p.add_argument("--part", type=int, default=0); p.add_argument("--parts", type=int, default=1, help="only one spot out of so many, to share the work")
    p.add_argument("--structures", action="store_true", help="with the buildings")
    p.add_argument("--around", default="", help="spots where these buildings start (implies --structures)")
    a = p.parse_args()
    a.structures |= bool(a.around)
    os.chdir(game.HERE)         # world_cpu.cpp reads ../build/structures.bin
    dll = ctypes.CDLL(os.path.abspath(os.path.join(game.WORK, "world_cpu.dll")))
    dll.world_feature_name.restype = dll.world_biome_name.restype = ctypes.c_char_p
    features, kinds = [], []
    while (n := dll.world_feature_name(len(features))) is not None: features.append(n.decode())
    while (n := dll.world_biome_name(len(kinds))) is not None: kinds.append(n.decode().lower())
    mine = [bool(dll.world_feature_written(i)) and (not a.only or re.fullmatch(a.only.replace(",", "|"), f) is not None) for i, f in enumerate(features)]
    only = np.zeros(len(features) // 64 + 1, "<u8")
    for i, w in enumerate(mine):
        if w: only[i // 64] |= np.uint64(1) << np.uint64(i % 64)
    known = States(os.path.join(game.WORK, "states.txt"))
    ground_state = np.array([known.default[n] for n in sorted(known.ids, key=known.ids.get)], np.uint16)
    r = np.random.default_rng(a.seed & 0xFFFFFFFF)
    base = os.path.abspath(os.path.join(game.WORK, "features-%d" % os.getpid()))
    open(base + ".only", "w").write("\n".join("minecraft:" + f for f, w in zip(features, mine) if w))
    dll.world_starts.restype = ctypes.c_void_p
    ptr = lambda v: v.ctypes.data_as(ctypes.c_void_p)
    jobs, plan = ["seed %d %s" % (a.seed, "true" if a.structures else "false")], []
    for dim in a.dim.split(","):
        if a.at: spots = [tuple(map(int, a.at.split(",")))]
        elif a.around:
            found, over = {}, ctypes.c_int(0)
            for s in range(21):
                xz = np.zeros((400, 2), "<i4")
                n = dll.world_picked(ctypes.c_longlong(a.seed), s, -600, -600, 1200, 1200, ptr(xz), 400)
                if not n: continue
                text = ctypes.string_at(dll.world_starts(ctypes.c_longlong(a.seed), DIMS[dim][0], ptr(xz), min(n, 120), ctypes.byref(over)))
                for line in text.decode().replace("\1", "\n").split("\n"):
                    w = line.split()
                    if w[:1] == ["start"] and re.fullmatch(a.around.replace(",", "|"), w[1].replace("minecraft:", "")):
                        found.setdefault(w[1], []).append((int(w[2]) - a.size // 2, int(w[3]) - a.size // 2))
            spots = [v for k in sorted(found) for v in found[k][:a.spots]]
            print(dim, {k: len(v[:a.spots]) for k, v in found.items()})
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
            jobs.append("decorate %s minecraft:%s %d %d %d %d %s" % (f, DIMS[dim][1], x, z, a.size, a.size, "-" if a.structures else base + ".only"))
    open(base + ".jobs", "w").write("\n".join(jobs))
    game.oracle(base + ".jobs", "-", "World")
    total, wrong, where = collections.defaultdict(lambda: np.zeros(4)), collections.defaultdict(collections.Counter), {}
    for dim, x, z, f in plan:
        which, _, low, height = DIMS[dim]
        chunks, cells = a.size * a.size, 256 * height
        raw = np.fromfile(f, "<u2").reshape(chunks, -1)[:, :cells]
        real = np.array([number(s, known) for s in open(f + ".names").read().split()], np.uint16)[raw]
        ours, ground, biomes = np.zeros((chunks, cells), np.uint16), np.zeros((chunks, cells), np.uint16), np.zeros((chunks, cells), np.uint8)
        short = dll.world_decorated(ctypes.c_longlong(a.seed), which, x, z, a.size, a.size, ptr(only), ptr(ours), int(a.structures))
        if short: print("LISTS TOO SHORT %d times" % short)
        dll.world_terrain(ctypes.c_longlong(a.seed), which, x, z, a.size, a.size, ptr(ground), ptr(biomes))
        ground = ground_state[ground]
        bad, added = real != ours, (real != ground) | (ours != ground)
        total[dim] += [bad.sum(), added.sum(), (bad.sum(1) == 0).sum(), chunks]
        if os.environ.get("BADCHUNKS"):
            for i in np.nonzero(bad.sum(1))[0]: print("BAD", x + i % a.size, z + i // a.size, "spot", x, z, int(bad[i].sum()))
        for i, k in zip(*np.nonzero(bad)):
            pair = tuple(label(int(v[i, k]), known) for v in (real, ours))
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
