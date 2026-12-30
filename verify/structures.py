"""Where structures may start, the real game's against MCSim's, chunk by chunk. python structures.py [--seed N] [--size 400] [--boxes 3]"""
import argparse, ctypes, os
import numpy as np
import game


def main():
    p = argparse.ArgumentParser()
    p.add_argument("--seed", type=int, default=12345); p.add_argument("--size", type=int, default=400); p.add_argument("--boxes", type=int, default=3)
    a = p.parse_args()
    dll = ctypes.CDLL(os.path.abspath(os.path.join(game.WORK, "world_cpu.dll")))
    dll.world_set_name.restype = ctypes.c_char_p
    sets = []
    while (n := dll.world_set_name(len(sets))) is not None: sets.append(n.decode())
    r = np.random.default_rng(a.seed & 0xFFFFFFFF)
    corners = [(-a.size // 2, -a.size // 2)] + [tuple(int(v) for v in r.integers(-100000, 100000, 2)) for _ in range(a.boxes - 1)]
    base = os.path.abspath(os.path.join(game.WORK, "placement-%d" % os.getpid()))
    jobs = ["seed %d true" % a.seed] + ["placement %s-%d %d %d %d %d" % (base, i, x, z, a.size, a.size) for i, (x, z) in enumerate(corners)]
    open(base + ".jobs", "w").write("\n".join(jobs))
    game.oracle(base + ".jobs", "-", "World")
    real, mine, unknown, rings = {}, {}, set(), set()
    for i, (x0, z0) in enumerate(corners):
        for line in open("%s-%d" % (base, i)):
            name, x, z = line.split()
            if name == "ring":
                rings.add((int(x), int(z))); continue
            if name == "strongholds": continue          # the same, where a box meets one
            if name in sets: real.setdefault(name, set()).add((int(x), int(z)))
            else: unknown.add(name)
        for k, name in enumerate(sets):
            out = np.zeros((a.size, a.size), np.uint8)
            dll.world_structure_chunks(ctypes.c_longlong(a.seed), k, x0, z0, a.size, a.size, out.ctypes.data_as(ctypes.c_void_p))
            mine.setdefault(name, set()).update((x0 + int(x), z0 + int(z)) for z, x in np.argwhere(out))
    wrong = 0
    print("%-20s %8s %8s %8s %8s" % ("set", "game", "sim", "missing", "extra"))
    for name in sets:
        g, m = real.get(name, set()), mine.get(name, set())
        wrong += len(g ^ m)
        print("%-20s %8d %8d %8d %8d" % (name, len(g), len(m), len(g - m), len(m - g)))
    held = np.zeros((128, 2), np.int32)
    dll.world_strongholds(ctypes.c_longlong(a.seed), held.ctypes.data_as(ctypes.c_void_p))
    held = set((int(x), int(z)) for x, z in held)
    wrong += len(rings ^ held)
    print("%-20s %8d %8d %8d %8d" % ("strongholds", len(rings), len(held), len(rings - held), len(held - rings)))
    print("chunks in disagreement: %d; not ported: %s" % (wrong, ", ".join(sorted(unknown)) or "none"))


if __name__ == "__main__":
    main()
