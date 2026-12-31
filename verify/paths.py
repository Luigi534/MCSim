"""Paths of walking mobs: the real game's against MCSim's, node by node, through random scenes. python paths.py [--n 2000] [--seed k] [--only mobs]"""
import argparse, collections, ctypes, os
import numpy as np
import game

SX, SY, SZ = 21, 9, 21
MOBS = ["zombie", "skeleton", "creeper", "spider", "enderman", "iron_golem", "cow", "pig", "sheep", "chicken", "wolf", "husk"]
PALETTE = ["air", "stone", "oak_slab", "oak_slab[type=top]", "stone_stairs[facing=east]", "stone_stairs[facing=west,half=top]", "oak_fence", "cobblestone_wall",
           "oak_door[facing=east,half=lower]", "oak_door[facing=east,half=upper]", "oak_door[facing=east,half=lower,open=true]", "iron_door[facing=east,half=lower]",
           "water", "lava", "cactus", "soul_campfire", "glass", "oak_leaves[persistent=true]", "cobweb", "rail", "honey_block", "magma_block", "soul_sand",
           "iron_bars", "oak_fence_gate[facing=east]", "oak_fence_gate[facing=east,open=true]", "white_carpet", "snow[layers=4]", "oak_trapdoor[half=bottom]",
           "sweet_berry_bush[age=2]", "ladder[facing=east]", "dirt", "fire", "netherrack"]
OBSTACLES = [1, 2, 3, 4, 5, 6, 7, 8, 10, 11, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 1, 1, 1, 1]


def scene(r):
    w = np.zeros((SY, SZ, SX), np.int32)
    w[0] = 1
    w[1] = 1
    rough = r.uniform(0.05, 0.45)
    kinds = r.choice(OBSTACLES, int(r.integers(2, 9)))
    for z in range(SZ):
        for x in range(SX):
            q = r.random()
            if q < 0.06: w[1, z, x] = r.choice([0, 0, 12, 13, 21, 22, 20])              # a hole, water, lava, odd ground
            if q < 0.03: w[0, z, x] = r.choice([0, 0, 12, 13])
            if r.random() < rough:
                tall = 1 if r.random() < 0.75 else int(r.integers(2, 4))
                k = r.choice(kinds)
                w[2:2 + tall, z, x] = k
                if k == 8: w[2, z, x], w[3, z, x] = 8, 9
            elif r.random() < 0.03: w[4 + int(r.integers(0, 2)), z, x] = 1               # something overhead
    return w


def main():
    p = argparse.ArgumentParser()
    p.add_argument("--n", type=int, default=2000); p.add_argument("--seed", type=int, default=1); p.add_argument("--only", default=""); p.add_argument("--show", type=int, default=5)
    a = p.parse_args()
    r = np.random.default_rng(a.seed)
    mobs = a.only.split(",") if a.only else MOBS
    lines = ["size %d %d %d" % (SX, SY, SZ), "palette " + "|".join("minecraft:" + s for s in PALETTE)]
    for k in range(a.n):
        w = scene(r)
        mx, mz = int(r.integers(2, 6)), int(r.integers(6, 15))
        w[1, mz - 1:mz + 2, mx - 1:mx + 2] = 1
        w[2:6, mz - 1:mz + 2, mx - 1:mx + 2] = 0
        tx, tz, ty = int(r.integers(8, SX - 1)), int(r.integers(1, SZ - 1)), int(r.choice([2, 2, 2, 3, 4]))
        w[0, tz, tx] = 1                                        # a column with nothing sends the target down to the ground of the test world
        lines.append("scene minecraft:%s %.3f 2.0 %.3f %d %d %d %d" % (mobs[k % len(mobs)], mx + r.uniform(0.3, 0.7), mz + r.uniform(0.3, 0.7), tx, ty, tz, int(r.integers(0, 2))))
        lines.append(" ".join(map(str, w.ravel())))
    base = os.path.abspath(os.path.join(game.WORK, "paths-%d" % os.getpid()))
    open(base + ".in", "w").write("\n".join(lines))
    game.oracle(base + ".in", base + ".out", "Paths")

    dll = ctypes.CDLL(os.path.abspath(os.path.join(game.WORK, "verify_cpu.dll")))
    types, bits, counts, first, boxes = [1], [1], [0], [0], []
    total, same = collections.Counter(), collections.Counter()
    shown = k = 0
    ptr = lambda v: v.ctypes.data_as(ctypes.c_void_p)
    for line in open(base + ".out"):
        q = line.split()
        if q[0] == "state":
            assert int(q[1]) == len(types)
            types.append(int(q[2])); bits.append(int(q[3])); first.append(len(boxes) // 6); counts.append((len(q) - 4) // 6); boxes += [float(v) for v in q[4:]]
        elif q[0] == "mob":
            mob = q[1:]
        elif q[0] == "world":
            world = np.array(q[1:], np.uint16)
        else:
            ox, oz = int(mob[0]), int(mob[1])
            job = lines[2 + 2 * k].split()
            name = job[1][10:]
            numbers = np.array(mob[2:], np.float64)
            target = np.array([ox + int(job[5]), 100 + int(job[6]), oz + int(job[7]), int(job[8])], np.int32)
            st = np.array([types, bits, counts, first], np.int32).T.copy()
            bx = np.array(boxes or [0.0], np.float64)
            out = np.zeros(3 * 4000, np.int32)
            n = ctypes.c_int(0)
            reached = dll.verify_path(ptr(st), len(types), ptr(bx), ptr(world), ox, 100, oz, SX, SY, SZ, ptr(numbers), ptr(target), ptr(out), ctypes.byref(n))
            ours = [str(reached)] + [str(int(v)) for v in out[:3 * n.value]]
            theirs = q[1:]
            total[name] += 1
            if ours == theirs or theirs == ["none"]:
                same[name] += 1
                if theirs == ["none"]: total["(no path at all)"] += 1; same["(no path at all)"] += 1
            elif shown < a.show:
                shown += 1
                show = lambda v: " ".join("%d,%d,%d" % (int(v[i]) - ox, int(v[i + 1]) - 100, int(v[i + 2]) - oz) for i in range(1, len(v), 3))
                print("--- scene %d %s target %s\n    game %s: %s\n    sim  %s: %s" % (k, name, job[5:9], theirs[0], show(theirs), ours[0], show(ours)))
            k += 1
    for name in sorted(total):
        print("%-18s %6d paths %8.2f %% identical" % (name, total[name], 100 * same[name] / total[name]))
    paths = sum(v for n, v in total.items() if not n.startswith("("))
    print("all: %d of %d paths identical" % (sum(v for n, v in same.items() if not n.startswith("(")), paths))


if __name__ == "__main__":
    main()
