"""The game's own block shapes and numbers -> generated/shapes.hpp and generated_registries.cpp (after Shapes.java)."""
import collections, os, re, sys
import game, scenes
sys.path.insert(0, os.path.join(scenes.HERE, "..", "tools"))
from jigsaw_nbt import encode_block_meta

ROOT = os.path.join(scenes.HERE, "..")
KINDS = ["BOX", "STAIR", "SLAB", "SNOW", "FENCE", "NETHER_FENCE", "WALL", "PANE", "GATE", "TABLE", "POWDER", "SCAFFOLD", "BAMBOO", "SPIKE"]


def kind(n):
    if n == "powder_snow": return "POWDER"
    if n in ("bamboo", "scaffolding", "pointed_dripstone", "sulfur_spike"): return {"bamboo": "BAMBOO", "scaffolding": "SCAFFOLD"}.get(n, "SPIKE")
    if n == "snow": return "SNOW"
    if n == "nether_brick_fence": return "NETHER_FENCE"
    for end, k in (("_stairs", "STAIR"), ("_slab", "SLAB"), ("_fence", "FENCE"), ("_wall", "WALL"), ("_pane", "PANE"), ("_bars", "PANE"), ("_fence_gate", "GATE")):
        if n.endswith(end): return k
    return None


def main():
    dump = os.path.abspath(os.path.join(game.WORK, "shapes.txt"))
    if not os.path.exists(dump): game.oracle("-", dump, "Shapes")
    washed = game.tag("washed_away_by_fluids")
    ids, states = scenes.ids(), collections.defaultdict(list)
    for l in open(dump):
        n, props, default, boxes, chokes, numbers = l.rstrip("\n").split("|")
        states[n].append((dict(p.split("=") for p in props.split(",") if p), default == "1",
                          tuple(tuple(float(v) for v in b.split()) for b in boxes.split(";") if b), chokes == "1", [float(v) for v in numbers.split()]))
    path = os.path.join(ROOT, "src", "world", "generated_registries.cpp")
    text = open(path, encoding="utf-8").read().split("\n")
    first = next(i for i, l in enumerate(text) if "g_blocks[" in l) + 1
    tables, changed = collections.defaultdict(list), collections.Counter()
    for n, i in ids.items():
        got = states[n]
        base = next(s for s in got if s[1])
        k = kind(n)
        if k is None:
            by = {}
            for s in got:
                m = encode_block_meta(n, s[0]) & 0x7F
                far = sum(s[0][p] != base[0][p] for p in s[0])
                if m not in by or far < by[m][0]: by[m] = (far, s[2])
            shapes = {m: v[1] for m, v in by.items()}
            if len(set(shapes.values())) == 1 and len(base[2]) <= 1: k = "BOX"
            else:
                k = "TABLE"
                tables[tuple(sorted(shapes.items()))].append(i)
        if k in ("SCAFFOLD", "SPIKE"):
            by = {}
            for s in got: by.setdefault(encode_block_meta(n, s[0]) & 0x7F, s[2])
            tables[tuple(sorted(by.items())) if k == "SPIKE" else ((0, base[2]),)].append(i)
        row = text[first + i].strip().strip(",").strip("{}").split(",")
        old = list(row)
        fr, sp, ju, ha, bl, tool, holds, takes, firm = base[4]
        if len({s[4][8] for s in got}) > 1: print("solid only in some states:", n)
        b = base[2]
        bb = [min(x[q] for x in b) for q in range(3)] + [max(x[q] for x in b) for q in range(3, 6)] if b else [0] * 6
        row[:11] = ["%.8gf" % v if "." in "%.8g" % v else "%.1ff" % v for v in [ha, bl, fr, sp, ju] + bb]
        flags = [f for f in row[11].strip("()").split(" | ") if f not in ("0", "BF_CHOKES", "BF_HAS_COLLISION", "BF_FULL_CUBE", "BF_WASHED", "BF_WATERLOGS", "BF_KEEPS_DRY", "BF_FIRM")]
        flags += [f for f, on in (("BF_WASHED", n in washed), ("BF_WATERLOGS", takes), ("BF_KEEPS_DRY", holds and not takes), ("BF_FIRM", firm)) if on]
        if b: flags.append("BF_HAS_COLLISION")
        if b == ((0, 0, 0, 1, 1, 1),): flags.append("BF_FULL_CUBE")
        if base[3]: flags.append("BF_CHOKES")
        row[11] = "(%s)" % (" | ".join(flags) or "0")
        row[-1] = "KIND_" + k
        for q, name in enumerate(["hardness", "blast", "friction", "speed", "jump"] + ["box"] * 6):
            if abs(float(old[q].rstrip("f")) - float(row[q].rstrip("f"))) > 6e-5:
                changed[name] += 1
                if changed[name] < 6: print("26.4.1 changes", n, name, old[q], "->", row[q])
        text[first + i] = "    {%s}," % ",".join(row)
    print("numbers changed:", dict(changed))
    open(path, "w", encoding="utf-8", newline="\n").write("\n".join(text))
    most = max(len(s) for t in tables for _, s in t)
    out = ["#pragma once", "// Written by verify/generate_shapes.py from the game itself: do not edit.", "namespace mccuda {", "constexpr int MAX_BOXES = %d;" % most,
           "enum ShapeKind : uint8_t { %s };" % ", ".join("KIND_" + k for k in KINDS), "",
           "// Blocks made of several boxes, or whose box turns with the state", "MCCUDA_HD int table_boxes(uint16_t id, uint8_t meta, AABB* o) {", "    int n = 0;",
           "    auto box = [&](float a, float b, float c, float d, float e, float f) { o[n++] = {a, b, c, d, e, f}; };", "    switch (id) {"]
    def boxes(s): return " ".join("box(%s);" % ", ".join("%.9gf" % v if "." in "%.9g" % v else "%.1ff" % v for v in b) for b in s) + " break;"
    for t, blocks in tables.items():
        out.append("    " + " ".join("case %d:" % b for b in blocks))
        if len({s for _, s in t}) == 1:
            out.append("        " + boxes(t[0][1]))
            continue
        out.append("        switch (meta) {")
        same = collections.defaultdict(list)
        for m, s in t: same[s].append(m)
        for s, ms in same.items(): out.append("            %s%s %s" % (" ".join("case %d:" % m for m in ms), " default:" if 0 in ms else "", boxes(s)))
        out.append("        } break;")
    out += ["    }", "    return n;", "}", "} // namespace mccuda", ""]
    open(os.path.join(ROOT, "include", "mccuda", "generated", "shapes.hpp"), "w", newline="\n").write("\n".join(out))
    print(len(tables), "tables,", sum(map(len, tables.values())), "blocks, up to", most, "boxes")


if __name__ == "__main__":
    main()
