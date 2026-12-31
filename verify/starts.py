"""Where buildings start and every piece of them, the real game's against MCSim's.
python starts.py [--seed N] [--each 40] [--only villages,strongholds] [--dense 40]: up to so many places of each set of structures,
then every chunk of a square"""
import argparse, collections, ctypes, os
import numpy as np
import game
from terrain import DIMS

SETS = ("abandoned_camp ancient_cities buried_treasures desert_pyramids end_cities igloos jungle_temples mineshafts nether_complexes nether_fossils ocean_monuments ocean_ruins "
        "pillager_outposts ruined_portals shipwrecks strongholds swamp_huts trail_ruins trial_chambers villages woodland_mansions").split()
ELSEWHERE = {"end_cities": ["end"], "nether_complexes": ["nether"], "nether_fossils": ["nether"], "ruined_portals": ["overworld", "nether"]}


def main():
    p = argparse.ArgumentParser()
    p.add_argument("--seed", type=int, default=12345); p.add_argument("--each", type=int, default=40); p.add_argument("--only", default="")
    p.add_argument("--dense", type=int, default=0); p.add_argument("--show", type=int, default=6)
    a = p.parse_args()
    dll = ctypes.CDLL(os.path.abspath(os.path.join(game.WORK, "world_cpu.dll")))
    dll.world_starts.restype = ctypes.c_char_p
    seed, ptr = ctypes.c_longlong(a.seed), lambda v: v.ctypes.data_as(ctypes.c_void_p)
    base = os.path.abspath(os.path.join(game.WORK, "starts-%d" % os.getpid()))
    r = np.random.default_rng(a.seed & 0xFFFFFFFF)
    jobs, plan = ["seed %d true" % a.seed], []
    where = {d: [] for d in DIMS}
    for i, s in enumerate(SETS):
        if a.only and s not in a.only.split(","): continue
        side = 320 if s == "strongholds" else 1600 if s not in ("buried_treasures", "mineshafts", "nether_fossils") else 400
        x, z = (-side // 2, -side // 2) if s == "strongholds" else r.integers(-1200, 1200, 2)
        out = np.zeros((200000, 2), "<i4")
        n = dll.world_picked(seed, i, int(x), int(z), side, side, ptr(out), len(out))
        for d in ELSEWHERE.get(s, ["overworld"]):
            where[d] += [tuple(map(int, v)) for v in out[r.permutation(n)[:a.each]]]
    if a.dense:
        for d in DIMS:
            x, z = map(int, r.integers(-1200, 1200, 2))
            where[d] += [(x + i, z + k) for i in range(a.dense) for k in range(a.dense)]
    for d, spots in where.items():
        spots = list(dict.fromkeys(spots))
        if not spots: continue
        open(base + d, "w").write("\n".join("%d %d" % v for v in spots))
        jobs.append("starts %s.%s minecraft:%s %s" % (base, d, DIMS[d][1], base + d))
        plan.append((d, spots))
    open(base + ".jobs", "w").write("\n".join(jobs))
    game.oracle(base + ".jobs", "-", "World")
    count, good, shown = collections.Counter(), collections.Counter(), collections.Counter()
    pieces = 0
    for d, spots in plan:
        xz, over = np.array(spots, "<i4"), ctypes.c_int()
        ours = dll.world_starts(seed, DIMS[d][0], ptr(xz), len(xz), ctypes.byref(over)).decode().replace("\1", "")
        if over.value: print("LISTS TOO SHORT %d times" % over.value)
        def split(text):
            found, of = collections.OrderedDict(), None
            for line in text.split("\n"):
                if line.startswith("start"): of = found[line] = []
                elif line: of.append(line)
            return found
        theirs, ours = split(open("%s.%s" % (base, d)).read()), split(ours)
        for k in list(theirs) + [k for k in ours if k not in theirs]:
            name = k.split()[1]
            count[name] += 1
            pieces += len(theirs.get(k, ()))
            if theirs.get(k) == ours.get(k): good[name] += 1; continue
            shown[name] += 1
            if shown[name] > a.show: continue
            t, o = theirs.get(k), ours.get(k)
            if t is None or o is None: print("%s: only %s has it" % (k, "the game" if o is None else "MCSim")); continue
            at = next((i for i, (x, y) in enumerate(zip(t, o)) if x != y), min(len(t), len(o)))
            print("%s: %d pieces, MCSim %d; piece %d\n    %s\n    %s" % (k, len(t), len(o), at, (t[at] if at < len(t) else "-")[:300], (o[at] if at < len(o) else "-")[:300]))
        for f in ("%s.%s" % (base, d), base + d): os.remove(f)
    os.remove(base + ".jobs")
    print("%d buildings of %d the same, %d pieces" % (sum(good.values()), sum(count.values()), pieces))
    print("  ".join("%s %d/%d" % (k, good[k], n) for k, n in sorted(count.items())))


if __name__ == "__main__":
    main()
