"""Water and lava let loose in random places, tick by tick: the game's blocks against MCSim's.  python flow.py --n 200 [--cpu] [--only a,b] [--show 1]"""
import argparse, ctypes, os, struct, sys
import numpy as np
import game, scenes
sys.path.insert(0, os.path.join(game.HERE, "..", "tools"))
from jigsaw_nbt import encode_block_meta

SX, SY, SZ, TICKS, PER = 15, 8, 15, 120, 8
FACES = "east west south north".split()
THEMES = {
    "flat": [], "holes": [], "steps": [],
    "stairs": ["oak_stairs[facing=%s,half=%s]" % (f, h) for f in FACES for h in ("bottom", "top")],
    "slabs": ["oak_slab[type=%s]" % t for t in ("bottom", "top", "double")],
    "logged": ["oak_stairs[facing=%s,waterlogged=true]" % f for f in FACES] + ["oak_slab[type=bottom,waterlogged=true]", "oak_fence[waterlogged=true]"],
    "fences": ["oak_fence", "cobblestone_wall", "glass_pane", "nether_brick_fence", "oak_fence_gate[facing=north]"],
    "furniture": ["oak_trapdoor[half=bottom,facing=east]", "oak_trapdoor[half=top,open=true,facing=north]", "chest", "enchanting_table", "cauldron", "oak_leaves[persistent=true]", "glass", "farmland", "anvil[facing=north]", "hopper[facing=down]"],
    "washed": ["torch", "white_carpet", "cobweb", "snow[layers=1]", "snow[layers=5]", "powder_snow", "stone_button[face=floor]", "rail"],
    "ice": ["blue_ice", "packed_ice", "ice"],
}
FLUID = {"": ["water"], "lava_": ["lava"], "both_": ["water", "lava"]}


def scene(rng, theme, number):
    kind = theme.split("_")[-1]
    fluids = FLUID[theme[:-len(kind)]]
    b = np.zeros((SY, SZ, SX), np.uint16)
    stone = number("stone")
    b[0] = b[:, 0] = b[:, -1] = b[:, :, 0] = b[:, :, -1] = stone
    b[1:3] = stone
    inner = b[:, 1:-1, 1:-1]
    if kind != "flat":
        for y in (2, 1):
            inner[y][(rng.random(inner[y].shape) < .12) & (inner[y + 1] == 0) if y == 1 else rng.random(inner[y].shape) < rng.choice([.05, .2])] = 0
    if kind != "flat":
        for y in range(3, 6):
            grow = rng.random(inner[y].shape) < (.18, .4, .4)[y - 3]
            inner[y][grow & (inner[y - 1] != 0)] = stone
    names = THEMES[kind]
    if names:
        few = [names[i] for i in rng.choice(len(names), min(len(names), 3), False)]
        for y in range(2, 5):
            m = (rng.random(inner[y].shape) < .3) & (inner[y] == 0) & (inner[y - 1] == stone)
            for i, j in zip(*np.nonzero(m)):
                inner[y, i, j] = number(few[rng.integers(len(few))])
    if kind == "ice" and "lava" in fluids:
        inner[2][(inner[2] == stone) & (rng.random(inner[2].shape) < .4)] = number("soul_soil")
    e = np.zeros((PER, 5), np.int32)
    e[:, 0] = -1
    placed = []
    for i in range(PER):
        x, z = rng.integers(1, SX - 1), rng.integers(1, SZ - 1)
        free = [y for y in range(1, SY - 2) if b[y, z, x] == 0]
        if not free: continue
        t = 0 if i < 3 else rng.integers(0, TICKS - 20)
        if i >= 5 and placed:  # take a source away
            x, y, z = placed[rng.integers(len(placed))]
            e[i] = t, x, y, z, 0
        else:
            y = free[rng.integers(len(free))]
            placed.append((x, y, z))
            e[i] = t, x, y, z, number(fluids[rng.integers(len(fluids))])
    return b, e


def main():
    a = argparse.ArgumentParser()
    a.add_argument("--n", type=int, default=200); a.add_argument("--seed", type=int, default=1)
    a.add_argument("--only", default=""); a.add_argument("--show", type=int, default=0); a.add_argument("--cpu", action="store_true"); a.add_argument("--map", action="store_true")
    o = a.parse_args()
    themes = o.only.split(",") if o.only else [f + k for f in FLUID for k in THEMES]
    rng, table, palette, index = np.random.default_rng(o.seed), scenes.ids(), ["air"], {"air": 0}

    def number(s):
        if s not in index:
            index[s] = len(palette)
            palette.append(s)
        return index[s]
    def code(s):
        name, _, props = s.replace("minecraft:", "").rstrip("]").partition("[")
        return table[name], encode_block_meta(name, dict(p.split("=") for p in props.split(",") if p))
    names = [themes[i % len(themes)] for i in range(o.n)]
    got = [scene(rng, t, number) for t in names]
    blocks, edits = np.stack([g[0] for g in got]), np.stack([g[1] for g in got])
    os.makedirs(game.WORK, exist_ok=True)
    tag = os.path.abspath(os.path.join(game.WORK, "flow-%d-%d-%d" % (o.n, o.seed, os.getpid())))
    text = "\n".join("minecraft:" + p for p in palette).encode()
    with open(tag + ".in", "wb") as f:
        f.write(struct.pack("<7i", o.n, TICKS, SX, SY, SZ, PER, len(text)) + text + blocks.astype("<u2").tobytes() + edits.astype("<i4").tobytes())
    game.oracle(tag + ".in", tag + ".out", "Flow")
    real = np.array([i << 8 | m for i, m in map(code, open(tag + ".out.names").read().split())], np.uint32)[np.fromfile(tag + ".out", "<u2")].reshape(o.n, TICKS, SY, SZ, SX)
    for e in (".in", ".out", ".out.names"): os.remove(tag + e)
    codes = np.array([code(p) for p in palette])
    sim = np.zeros_like(real)
    p = lambda x: x.ctypes.data_as(ctypes.c_void_p)
    ids, meta = np.ascontiguousarray(codes[blocks, 0].astype(np.uint16)), np.ascontiguousarray(codes[blocks, 1].astype(np.uint8))
    e = np.ascontiguousarray(np.concatenate([edits[..., :4], codes[edits[..., 4]]], -1).astype(np.int32))
    lib = ctypes.CDLL(os.path.abspath(os.path.join(game.WORK, "verify_cpu.dll" if o.cpu else "verify.dll")))
    assert lib.verify_flow(o.n, TICKS, SX, SY, SZ, p(ids), p(meta), p(e), PER, p(sim)) == 0
    off = real != sim
    bad = off.any((2, 3, 4))
    moved = (real[:, 1:] != real[:, :-1]).sum((1, 2, 3, 4))
    print("%-18s %6s %9s %12s %14s" % ("theme", "scenes", "same", "ticks equal", "blocks changed"))
    for t in themes + ["all"]:
        m = np.array([t in (x, "all") for x in names])
        print("%-18s %6d %7.1f %% %10.2f %% %14d" % (t, m.sum(), 100 * (~bad[m].any(1)).mean(), 100 * (~bad[m]).mean(), moved[m].sum()))
    back = {i: n for n, i in table.items()}
    say = lambda v: "%s:%d" % (back[v >> 8], v & 255)
    shown = {}
    for k in np.flatnonzero(bad.any(1)):
        if shown.setdefault(names[k], 0) >= o.show: continue
        shown[names[k]] += 1
        t = bad[k].argmax()
        print("---", names[k], "scene", k, "tick", t, "edits", [(int(q[0]), tuple(map(int, q[1:4])), palette[q[4]]) for q in edits[k] if q[0] >= 0 and q[0] <= t])
        for y, z, x in np.argwhere(off[k, t])[:3]:
            print("   at", (int(x), int(y), int(z)), "game", say(real[k, t, y, z, x]), "sim", say(sim[k, t, y, z, x]), "before", say(real[k, max(0, t - 1), y, z, x]),
                  "around", {d: say(real[k, max(0, t - 1), y + dy, z + dz, x + dx]) for d, dx, dy, dz in (("e", 1, 0, 0), ("w", -1, 0, 0), ("s", 0, 0, 1), ("n", 0, 0, -1), ("up", 0, 1, 0), ("down", 0, -1, 0))
                             if 0 <= y + dy < SY and 0 <= z + dz < SZ and 0 <= x + dx < SX})
        if o.map:
            y, z, x = np.argwhere(off[k, t])[0]
            draw = lambda v: " #" if back[v >> 8] == "stone" else " ." if v >> 8 == 0 else "~%x" % (v & 15) if back[v >> 8] == "water" else "^%x" % (v & 15) if back[v >> 8] == "lava" else back[v >> 8][:2]
            for w, a in (("before", real[k, max(0, t - 1)]), ("game", real[k, t]), ("sim", sim[k, t])):
                print("  ", w, "at y", y, "and below")
                for q in range(max(0, z - 6), min(SZ, z + 7)): print("   ", "".join(draw(v) for v in a[y, q]), "   ", "".join(draw(v) for v in a[y - 1, q]))


if __name__ == "__main__":
    main()
