"""Every density function the terrain is made of, at random points, against the real game: python density.py [points] [seed]"""
import ctypes, os, sys
import numpy as np
import game

n, seed = int(sys.argv[1]) if len(sys.argv) > 1 else 3000, int(sys.argv[2]) if len(sys.argv) > 2 else 12345
dll = ctypes.CDLL(os.path.abspath(os.path.join(game.WORK, "world_cpu.dll")))
dll.world_density_name.restype = ctypes.c_char_p
names = []
while (name := dll.world_density_name(len(names))) is not None:
    names.append(name.decode().split())
r = np.random.default_rng(seed & 0xFFFFFFFF)
base = os.path.abspath(os.path.join(game.WORK, "density-%d" % os.getpid()))
points, jobs = {}, ["seed %d false" % seed]
for dim, key, low, high in (("overworld", "overworld", -64, 320), ("nether", "the_nether", 0, 128), ("end", "the_end", 0, 128)):
    p = np.stack([r.integers(-30000, 30000, n), r.integers(low, high, n), r.integers(-30000, 30000, n)], 1).astype("<i4")
    p[: n // 3, 0] //= 20; p[: n // 3, 2] //= 20
    points[dim] = p
    p.tofile("%s-%s.points" % (base, dim))
    asked = [f for d, f in names if d == dim and not f.startswith("aquifer.")]
    jobs.append("density %s-%s.out minecraft:%s %s-%s.points %s" % (base, dim, key, base, dim, " ".join(asked)))
open(base + ".jobs", "w").write("\n".join(jobs))
game.oracle(base + ".jobs", "-", "World")
at = dict.fromkeys(points, 0)
for i, (dim, f) in enumerate(names):
    if f.startswith("aquifer."):
        continue
    real = np.fromfile("%s-%s.out" % (base, dim), "<f4")[at[dim] * n:][:n]
    at[dim] += 1
    ours = np.zeros(n, "<f4")
    dll.world_density(ctypes.c_longlong(seed), i, points[dim].ctypes.data_as(ctypes.c_void_p), n, ours.ctypes.data_as(ctypes.c_void_p))
    same = real == ours
    print("%-10s %-55s %6.2f %% identical, largest gap %.3g" % (dim, f, 100 * same.mean(), np.abs(real - ours).max()))
for name in os.listdir(game.WORK):
    if name.startswith(os.path.basename(base)):
        os.remove(os.path.join(game.WORK, name))
