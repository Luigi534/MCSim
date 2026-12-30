"""Small worlds and keys drawn at random, played by the real game and by MCSim: where do they part, and on what?

    python scenes.py [--n 1500] [--seed 1] [--only water,stairs] [--show 3]"""
import argparse, collections, ctypes, hashlib, os, re, struct, subprocess, sys, time
import numpy as np
import game

HERE = os.path.dirname(os.path.abspath(__file__))
SX, SY, SZ, TICKS = 16, 14, 16, 60
FACE = {"east": 0, "west": 1, "south": 2, "north": 3}
KEYS = np.dtype([("f", "i1"), ("s", "i1"), ("bits", "u1"), ("_", "u1"), ("dy", "<f4"), ("dp", "<f4")])

# what a scene is about: [(state of the game, meta of MCSim)], and how it lies
def slab(n): return [("%s[type=%s]" % (n, t), m) for t, m in (("bottom", 0), ("top", 1), ("double", 2))]
def stairs(n): return [("%s[facing=%s,half=%s]" % (n, f, h), m + 4 * (h == "top")) for f, m in FACE.items() for h in ("bottom", "top")]
THEMES = {
    "plain": ("bits", [("stone", 0)]),
    "slabs": ("bits", slab("oak_slab")),
    "stairs": ("bits", stairs("oak_stairs")),
    "snow": ("bits", [("snow[layers=%d]" % i, i - 1) for i in range(1, 9)]),
    "ice": ("floor", [("ice", 0), ("packed_ice", 0), ("blue_ice", 0)]),
    "new_ice": ("both", [("packed_ice_bricks", 0), ("snow_bricks", 0), ("chiseled_packed_ice", 0)] + slab("packed_ice_brick_slab") + stairs("packed_ice_brick_stairs") + [("snow_brick_wall", 0), ("calcite_slab[type=bottom]", 0)]),
    "brittle_ice": ("floor", [("brittle_ice", 0)]),
    "ice_crystal": ("bits", [("ice_crystal[facing=up]", 0), ("ice_crystal[facing=west]", 3), ("icicle", 0), ("icicle[thickness=base,vertical_direction=down]", 12), ("pointed_dripstone", 0), ("sulfur_spike[thickness=middle]", 3)]),
    "slime": ("floor", [("slime_block", 0)]),
    "honey": ("both", [("honey_block", 0)]),
    "soul_sand": ("floor", [("soul_sand", 0)]),
    "mud": ("floor", [("mud", 0), ("dirt_path", 0)]),
    "farmland": ("floor", [("farmland", 0)]),  # trampling is a throw of the dice: 100 % is out of reach
    "bed": ("floor", [("hay_block", 0)]),
    "water": ("pool", [("water", 0)]),
    "lava": ("pool", [("lava", 0)]),
    "powder_snow": ("pool", [("powder_snow", 0)]),
    "cobweb": ("bits", [("cobweb", 0)]),
    "berries": ("bits", [("sweet_berry_bush[age=3]", 3)]),
    "ladder": ("ladder", [("ladder", 0)]),
    "vine": ("ladder", [("vine", 0)]),
    "fence": ("dense", [("oak_fence", 0), ("spruce_fence", 0), ("nether_brick_fence", 0), ("oak_fence_gate[facing=north]", 3), ("oak_fence_gate[facing=east]", 0), ("stone", 0)]),
    "wall": ("dense", [("cobblestone_wall", 0), ("brick_wall", 0), ("stone", 0), ("oak_slab[type=bottom]", 0)]),
    "pane": ("dense", [("glass_pane", 0), ("iron_bars", 0), ("glass", 0)]),
    "corners": ("dense", stairs("oak_stairs") + stairs("stone_stairs")),
    "door": ("bits", [("oak_door[facing=%s,open=%s,hinge=%s]" % (f, o, h), m | (o == "true") | 8 * (h == "right")) for f, m in (("west", 0), ("east", 2), ("north", 4), ("south", 6)) for o in ("true", "false") for h in ("left", "right")]),
    "trapdoor": ("bits", [("oak_trapdoor[facing=%s,open=%s,half=%s]" % (f, o, h), m << 2 | (o == "true") | 2 * (h == "top")) for f, m in FACE.items() for o in ("true", "false") for h in ("bottom", "top")]),
    "furniture": ("bits", [("white_bed[facing=%s,part=foot]" % f, m) for f, m in FACE.items()] + [("anvil[facing=%s]" % f, m) for f, m in FACE.items()] + [("hopper", 4), ("composter", 0), ("bell[facing=north]", 3), ("cake", 0), ("lectern", 0), ("brewing_stand", 0), ("stonecutter", 0), ("campfire[lit=false]", 1), ("campfire", 0), ("soul_campfire", 0), ("flower_pot", 0), ("end_rod", 0), ("bamboo", 0), ("conduit[waterlogged=false]", 0), ("lily_pad", 0), ("scaffolding", 0)]),
    "carpet": ("bits", [("white_carpet", 0)]),
    "cactus": ("bits", [("cactus", 0)]),
    "magma": ("floor", [("magma_block", 0)]),
    "leaves": ("bits", [("oak_leaves[persistent=true]", 0)]),
    "chest": ("bits", [("chest", 0), ("enchanting_table", 0), ("lantern", 0), ("cauldron", 0)]),
    "waterlogged": ("pool", [("water", 0)]),
}


for dress_, grounds in (("effects", "plain water lava slime ladder ice"), ("armor", "plain lava magma powder_snow"), ("enchants", "plain water lava soul_sand powder_snow magma"), ("elytra", "plain water leaves")):
    for g_ in grounds.split():
        THEMES[dress_ + "_on_" + g_] = THEMES[g_]


def ids(space="BlockId"):
    text = open(os.path.join(HERE, "..", "include", "mccuda", "generated", "ids.hpp")).read()
    part = text[text.index("namespace " + space):text.index("} // namespace " + space)]
    return {n.lower(): int(v) for n, v in re.findall(r"uint16_t (\w+) = (\d+);", part)}


def scene(rng, theme, number):
    """b: palette numbers (y, z, x); the ground is at 4. number(state, meta) -> palette number."""
    lie, blocks = THEMES[theme]
    ground = theme.split("_on_")[-1]
    stone, air = number("stone", 0), 0
    b = np.zeros((SY, SZ, SX), np.uint16)
    b[:4] = stone
    any_ = lambda: number(*blocks[rng.integers(len(blocks))])
    area = lambda: (slice(*sorted(rng.choice(np.arange(1, SZ), 2, False))), slice(*sorted(rng.choice(np.arange(1, SX), 2, False))))
    for _ in range(rng.integers(0, 5)):  # steps and walls
        z, x = rng.integers(1, SZ - 1), rng.integers(1, SX - 1)
        b[4:4 + rng.integers(1, 4), z, x] = stone
    if lie in ("floor", "both"):
        b[3] = any_()
        for _ in range(rng.integers(0, 3)):
            b[(3, *area())] = any_()
    if lie in ("bits", "both"):
        for _ in range(rng.integers(10, 45)):
            z, x = rng.integers(0, SZ), rng.integers(0, SX)
            up = 4
            while up < 7 and b[up, z, x]:
                up += 1
            b[up, z, x] = any_()
    if lie == "dense":
        z, x = area()
        for y in range(4, 7):
            m = rng.random((z.stop - z.start, x.stop - x.start)) < (.5, .3, .15)[y - 4]
            for i, j in zip(*np.nonzero(m)):
                if y == 4 or b[y - 1, z.start + i, x.start + j]:
                    b[y, z.start + i, x.start + j] = any_()
    if lie == "pool":
        z, x = area()
        b[rng.integers(1, 4):4, z, x] = any_()
        if theme == "waterlogged":
            for _ in range(12):
                z, x = rng.integers(0, SZ), rng.integers(0, SX)
                if b[3, z, x] != stone:
                    f = list(FACE)[rng.integers(4)]
                    b[3, z, x] = number("oak_stairs[facing=%s,waterlogged=true]" % f, 0x80 | FACE[f]) if rng.random() < .5 else number("oak_slab[type=bottom,waterlogged=true]", 0x80)
    if lie == "ladder":
        for _ in range(5):
            z, x = rng.integers(2, SZ - 2), rng.integers(2, SX - 2)
            b[4:9, z, x] = stone
            b[4:9, z, x + 1] = number("ladder[facing=east]" if ground == "ladder" else "vine[west=true]", 0)
            b[4:9, z + 1, x] = number("ladder[facing=south]" if ground == "ladder" else "vine[north=true]", 2 * (ground == "ladder"))
    x, z = rng.uniform(4, 12), rng.uniform(4, 12)
    high = rng.choice([0, 0, 0, 1, 3, 6]) if "elytra" not in theme else rng.choice([4, 6, 7])
    top = max((y + 1 for y in range(SY) if b[y, int(z - .31):int(z + .31) + 1, int(x - .31):int(x + .31) + 1].any()), default=4)
    start = (x, min(top + (0.6 if theme in ("fence", "wall") else 0) + high, SY - 2.5), z, rng.uniform(-180, 180), rng.uniform(-60, 60))
    k = np.zeros(TICKS, KEYS)
    t = 0
    while t < TICKS:
        u = t + rng.integers(2, 20)
        k["f"][t:u] = rng.choice([1, 1, 1, 1, 0, -1]); k["s"][t:u] = rng.choice([0, 0, 1, -1])
        k["bits"][t:u] = (rng.random() < .35) | (rng.random() < .55) << 1 | (rng.random() < .2) << 2
        k["dy"][t:u] = rng.choice([0, 0, rng.normal() * 8]); k["dp"][t:u] = rng.choice([0, 0, rng.normal() * 3])
        t = u
    if "elytra" in theme:  # let go of the jump key, then press it: the wings open
        k["bits"][:3] &= 6; k["bits"][3] |= 1
    return b, start, k


def make(n, seed, themes):
    rng, table, palette, metas = np.random.default_rng(seed), ids(), ["air"], [(0, 0)]
    index = {"air": 0}

    def number(state, meta):
        if state not in index:
            index[state] = len(palette)
            palette.append(state)
            metas.append((table[state.split("[")[0]], meta))
        return index[state]
    got = [scene(rng, themes[i % len(themes)], number) for i in range(n)]
    return [themes[i % len(themes)] for i in range(n)], palette, np.array(metas), np.stack([g[0] for g in got]), np.array([g[1] for g in got]), np.stack([g[2] for g in got]), np.stack([dress(rng, themes[i % len(themes)].split("_on_")[0]) for i in range(n)])


ITEMS = ["air"] + [m + "_" + p for m in ("leather", "golden", "chainmail", "iron", "diamond", "netherite") for p in ("helmet", "chestplate", "leggings", "boots")] + ["elytra", "turtle_helmet"]
EFFECT = "speed slowness haste mining_fatigue strength weakness regeneration poison resistance fire_resistance water_breathing jump_boost hunger levitation wither slow_falling".split()
PARTS = "protection fire_protection feather_falling soul_speed frost_walker depth_strider swift_sneak respiration".split()


def dress(rng, what):
    """Effects 0..15 (amplifier + 1), armor 16..19 (index in ITEMS), enchantments 20..27: play.hpp and Oracle.java read the same"""
    k = np.zeros(32, np.int32)
    if what == "effects":
        for e in rng.choice([0, 1, 6, 7, 8, 9, 10, 11, 13, 14, 15], rng.integers(1, 4), False):
            k[e] = rng.integers(1, 4)
        if k[6]: k[7] = k[14] = 0  # which of two goes first is chance in the game too
    if what in ("armor", "enchants"):
        for s in range(4):
            if rng.random() < .8:
                k[16 + s] = 1 + 4 * rng.integers(6) + s
    if what == "enchants":
        for i in range(8):
            if rng.random() < .5:
                k[20 + i] = rng.integers(1, (4, 4, 4, 3, 2, 3, 3, 3)[i] + 1)
        if k[24]: k[25] = 0  # frost walker or depth strider
    if what == "elytra":
        k[17] = ITEMS.index("elytra")
    return k


def real(palette, blocks, start, keys, kit, tag):
    os.makedirs(game.WORK, exist_ok=True)
    a, b = (os.path.abspath(os.path.join(game.WORK, tag + e)) for e in (".in", ".out"))
    text = "\n".join("minecraft:" + p for p in palette).encode()
    items = "\n".join("minecraft:" + p for p in ITEMS).encode()
    with open(a, "wb") as f:
        f.write(struct.pack("<6i", len(blocks), TICKS, SX, SY, SZ, len(text)) + text + struct.pack("<i", len(items)) + items)
        for i in range(len(blocks)):
            f.write(blocks[i].astype("<u2").tobytes() + start[i].astype("<f8").tobytes() + kit[i].astype("<i4").tobytes() + keys[i].tobytes())
    game.oracle(a, b)
    return np.fromfile(b, "<f8").reshape(len(blocks), TICKS, 16)


def simulated(metas, blocks, start, keys, kit, cpu=False):
    kit = np.ascontiguousarray(kit, np.int32).copy()
    kit[:, 16:20] = np.array([0] + [ids("ItemId")[i] for i in ITEMS[1:]])[kit[:, 16:20]]
    lib = ctypes.CDLL(os.path.abspath(os.path.join(game.WORK, "verify_cpu.dll" if cpu else "verify.dll")))
    ids_, meta = np.ascontiguousarray(metas[blocks, 0].astype(np.uint16)), np.ascontiguousarray(metas[blocks, 1].astype(np.uint8))
    out = np.zeros((len(blocks), TICKS, 16))
    p = lambda x: x.ctypes.data_as(ctypes.c_void_p)
    start, keys = np.ascontiguousarray(start, np.float64), np.ascontiguousarray(keys)
    assert lib.verify_play(len(blocks), TICKS, SX, SY, SZ, p(ids_), p(meta), p(start), p(keys), p(kit), p(out)) == 0
    return out


def main():
    a = argparse.ArgumentParser()
    a.add_argument("--n", type=int, default=1500); a.add_argument("--seed", type=int, default=1)
    a.add_argument("--only", default=""); a.add_argument("--show", type=int, default=0)
    a.add_argument("--again", action="store_true", help="the game's answers of last time (same n, seed, only)")
    a.add_argument("--health", action="store_true", help="show the scenes where the health parts")
    a.add_argument("--cpu", action="store_true")
    o = a.parse_args()
    themes = o.only.split(",") if o.only else list(THEMES)
    names, palette, metas, blocks, start, keys, kit = make(o.n, o.seed, themes)
    tag = "%d-%d-%s" % (o.n, o.seed, (o.only if len(o.only) < 40 else hashlib.md5(o.only.encode()).hexdigest()[:8]).replace(",", "_"))
    kept = os.path.join(game.WORK, tag + ".out")
    want = np.fromfile(kept, "<f8").reshape(o.n, TICKS, 16) if o.again and os.path.exists(kept) else real(palette, blocks, start, keys, kit, tag)
    t = time.time()
    got = simulated(metas, blocks, start, keys, kit, o.cpu)
    print("MCSim: %.2f s" % (time.time() - t))
    inside = ((want[..., [0, 2]] > .8) & (want[..., [0, 2]] < SX - .8)).all(-1) & (want[..., 1] > .5) & (want[..., 10] > 0)
    inside = np.logical_and.accumulate(inside, 1)  # out of the box, or dead: nothing more to compare
    gap = np.linalg.norm(want[..., :3] - got[..., :3], axis=-1)
    bad = (gap > 1e-3) & inside
    first = np.where(bad.any(1), bad.argmax(1), TICKS)
    hp = np.where(inside, np.abs(want[..., 10] - got[..., 10]), 0).max(1) > .01
    print("%-24s %6s %9s %9s %12s %9s" % ("theme", "scenes", "same", "parts at", "ticks equal", "health"))
    for th in themes:
        m = np.array([x == th for x in names])
        print("%-24s %6d %7.1f %% %9s %10.2f %% %7.1f %%" % (th, m.sum(), 100 * (first[m] == TICKS).mean(), int(np.median(first[m][first[m] < TICKS])) if (first[m] < TICKS).any() else "-",
              100 * (1 - (bad[m].sum() / inside[m].sum())), 100 * (1 - hp[m].mean())))
    print("%-24s %6d %7.1f %%" % ("all", o.n, 100 * (first == TICKS).mean()))
    hurt = np.abs(want[..., 10] - got[..., 10]) * inside > .01
    if o.health:
        first = np.where(hurt.any(1), hurt.argmax(1), TICKS)
    for i in np.flatnonzero(first < TICKS)[:o.show * len(themes)]:
        t = first[i]
        q = keys[i, max(0, t - 1):t + 1]
        x, y, z = np.floor(want[i, max(0, t - 1), :3]).astype(int)
        near = {(dx, dy, dz): palette[blocks[i, y + dy, z + dz, x + dx]] for dy in (-1, 0, 1) for dx in (-1, 0, 1) for dz in (-1, 0, 1)
                if 0 <= y + dy < SY and 0 <= z + dz < SZ and 0 <= x + dx < SX and blocks[i, y + dy, z + dz, x + dx] and not (dy == -1 and palette[blocks[i, y + dy, z + dz, x + dx]] == "stone")}
        print("--- %s scene %d tick %d keys(f s jump|sprint|sneak) %s" % (names[i], i, t, [(int(k["f"]), int(k["s"]), int(k["bits"])) for k in q]))
        for s, r in (("game", want), ("sim ", got)):
            for u in range(max(0, t - 1), t + 1):
                print("  ", s, u, " ".join("%.4f" % v for v in r[i, u, :6]), "ground %d sprint %d swim %d water %d hp %.1f fall %.2f fire %d air %d" % tuple(r[i, u, 6:14]))
        print("   round it:", near)


if __name__ == "__main__":
    main()
