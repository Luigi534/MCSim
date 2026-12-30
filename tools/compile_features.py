"""Decorations of Minecraft 26.4.1 (placed features) -> include/mccuda/generated/feature_table.hpp: where each one goes and what it is, as code.

Reads the game's own data pack; the order of the decorations in each step is the game's, written out by verify/World.java.
A decoration that uses a kind of feature not written yet is left out, and listed.
"""
from __future__ import annotations

import collections
import json
import re
import zipfile
from pathlib import Path
from typing import Any

ROOT = Path(__file__).resolve().parent.parent
OUT_HPP = ROOT / "include" / "mccuda" / "generated" / "feature_table.hpp"
DIMS = ("overworld", "the_nether", "the_end")
DATA = "data/minecraft/"


def bare(n: str) -> str:
    return n.removeprefix("minecraft:")


def flt(v: float) -> str:
    return repr(float(v)) + "f"


class NotYet(Exception):
    pass


class FeatureCompiler:
    def __init__(self, jar: str, biomes: list[str]) -> None:
        self.zf = zipfile.ZipFile(jar)
        self.biomes = [bare(b) for b in biomes]
        text = (ROOT / "include/mccuda/generated/ids.hpp").read_text()
        part = text[text.index("namespace BlockId"):text.index("} // namespace BlockId")]
        self.blocks = {n.lower(): int(v) for n, v in re.findall(r"uint16_t (\w+) = (\d+);", part)}
        self.sets: dict[frozenset[int], int] = {}
        self.ores: dict[str, int] = {}
        self.names = 0

    def data(self, kind: str, name: str) -> Any:
        return json.loads(self.zf.read(f"{DATA}{kind}/{bare(name)}.json"))

    def tag(self, name: str) -> set[int]:
        out: set[int] = set()
        for v in self.data("tags/block", name)["values"]:
            v = v if isinstance(v, str) else v["id"]
            out |= self.tag(v[1:]) if v.startswith("#") else {self.blocks[bare(v)]}
        return out

    def block_set(self, b: Any) -> set[int]:
        if isinstance(b, list):
            return set().union(*(self.block_set(x) for x in b)) if b else set()
        return self.tag(b[1:]) if b.startswith("#") else {self.blocks[bare(b)]}

    def test_in(self, ids: set[int], block: str) -> str:
        """Code that says whether a block is one of a set"""
        key = frozenset(ids)
        if len(key) == 1:
            return f"{block} == {next(iter(key))}"
        return f"block_in<{self.sets.setdefault(key, len(self.sets))}>({block})"

    # ------------------------------------------------------------------------------------------------ numbers

    def anchor(self, a: dict[str, int]) -> str:
        (kind, v), = a.items()
        return {"absolute": f"{v}", "above_bottom": f"(l.low + {v})", "below_top": f"(l.low + l.height - 1 - {v})", "relative_to_sea_level": f"(l.sea + {v})"}[kind]

    def integer(self, n: Any) -> str:
        """An IntProvider, as an expression that draws from r"""
        if isinstance(n, int):
            return str(n)
        t = bare(n["type"])
        if t == "constant":
            return str(n["value"])
        if t == "uniform":
            return f"r.between({n['min_inclusive']}, {n['max_inclusive']})"
        if t == "biased_to_bottom":
            return f"({n['min_inclusive']} + r.next_int(r.next_int({n['max_inclusive'] - n['min_inclusive'] + 1}) + 1))"
        if t == "trapezoid":
            low, high, flat = n["min"], n["max"], n.get("plateau", 0)
            if flat == 0 and high == -low:
                return f"minus(r, {high + 1})"
            if flat == high - low:
                return f"r.between({low}, {high})"
            first = (high - low - flat) // 2
            return f"({low} + plus(r, {high - low - first}, {first}))"
        if t == "clamped":
            return f"clamp_i({self.integer(n['source'])}, {n['min_inclusive']}, {n['max_inclusive']})"
        if t == "weighted_list":
            total, code, at = sum(e["weight"] for e in n["distribution"]), "", 0
            for e in n["distribution"][:-1]:
                at += e["weight"]
                code += f"w < {at} ? {self.integer(e['data'])} : "
            return f"([&]() -> int {{ int w = r.next_int({total}); return {code}{self.integer(n['distribution'][-1]['data'])}; }}())"
        raise NotYet("number " + t)

    def height(self, n: Any) -> str:
        if "type" not in n:
            return self.anchor(n)
        t = bare(n["type"])
        if t == "constant":
            return self.anchor(n["value"])
        low, high = self.anchor(n["min_inclusive"]), self.anchor(n["max_inclusive"])
        if t == "uniform":
            return f"height_uniform(r, {low}, {high})"
        if t == "trapezoid":
            return f"height_trapezoid(r, {low}, {high}, {n.get('plateau', 0)})"
        if t == "biased_to_bottom":
            return f"height_low(r, {low}, {high}, {n.get('inner', 1)})"
        if t == "very_biased_to_bottom":
            return f"height_very_low(r, {low}, {high}, {n.get('inner', 1)})"
        raise NotYet("height " + t)

    # ------------------------------------------------------------------------------------------------ features

    def rule(self, n: Any) -> str:
        t = bare(n["predicate_type"])
        if t == "always_true":
            return "true"
        if t == "tag_match":
            return self.test_in(self.tag(n["tag"]), "b")
        if t == "block_match":
            return self.test_in({self.blocks[bare(n["block"])]}, "b")
        if t == "height_match":
            return f"(y >= {n['min_inclusive']} && y <= {n['max_inclusive']})"
        if t in ("all_of", "any_of"):
            return "(" + (" && " if t == "all_of" else " || ").join(self.rule(x) for x in n["rules"]) + ")"
        raise NotYet("rule " + t)

    def feature(self, n: Any) -> str:
        """Code that puts a feature at p, and is true if it says it did"""
        if isinstance(n, str):
            n = self.data("worldgen/feature", n)
        t = bare(n["type"])
        if t == "no_op":
            return "true"
        if t in ("ore", "scattered_ore"):
            code = ""
            for target in n["targets"]:
                s = target["state"]
                code += f" if ({self.rule(target['target'])}) return {self.blocks[bare(s if isinstance(s, str) else s['id'])]};"
            i = self.ores.setdefault(code, len(self.ores))
            return f"place_{t}(l, r, p, {i}, {n['size']}, {flt(n['discard_chance_on_air_exposure'])})"
        if t == "sequence":
            if any(x["placement"] for x in n["features"]):
                raise NotYet("sequence with places")
            return "(" + " && ".join(self.feature(x["feature"]) for x in n["features"]) + ")"
        raise NotYet(t)

    def placed(self, n: Any) -> str:
        if isinstance(n, str):
            n = self.data("worldgen/placed_feature", n)
        code, end = "", ""
        for m in n["placement"]:
            t = bare(m["type"])
            if t == "count":
                self.names += 1
                i = f"n{self.names}"
                code += f"for (int {i} = {self.integer(m['count'])}; {i} > 0; {i}--) {{ Pos o = p; {{ Pos p = o; "
                end = "} }" + end
            elif t == "in_square":
                code += "p.x += r.next_int(16); p.z += r.next_int(16); "
            elif t == "height_range":
                code += f"p.y = {self.height(m['height'])}; "
            elif t == "biome":
                code += "if (!has_feature(l.biome(p), f)) SKIP; "
            elif t == "rarity_filter":
                code += f"if (!(r.next_float() < 1.0f / {m['chance']}.0f)) SKIP; "
            elif t == "random_chance":
                code += f"if (!(r.next_float() < {flt(m['chance'])})) SKIP; "
            elif t == "offset":
                code += f"p.x += {self.integer(m['x'])}; p.y += {self.integer(m['y'])}; p.z += {self.integer(m['z'])}; "
            elif t == "heightmap":
                code += f"p.y = l.top({m['heightmap']}, p.x, p.z); if (p.y <= l.low) SKIP; "
            elif t == "surface_water_depth_filter":
                code += f"if (l.top(WORLD_SURFACE, p.x, p.z) - l.top(OCEAN_FLOOR, p.x, p.z) > {m['max_water_depth']}) SKIP; "
            else:
                raise NotYet("place " + t)
        # one place in, at most one out inside each loop: leaving it means trying the next
        body = code + "{ " + self.feature(n["feature"]) + "; } " + end
        return body.replace("SKIP", "continue" if "for (" in code else "return")

    # ------------------------------------------------------------------------------------------------ all together

    def compile(self, order: list[str]) -> tuple[str, list[str], collections.Counter]:
        of_biome = {b: self.data("worldgen/biome", b)["features"] for b in self.biomes}
        rows, cases, names, first, missing = [], [], [], [0], collections.Counter()
        for dim in DIMS:
            for line in order:
                d, step, *features = line.split()
                if d != dim:
                    continue
                for index, f in enumerate(features):
                    mask = [0, 0]
                    for i, b in enumerate(self.biomes):
                        steps = of_biome[b]
                        lists = steps[int(step)] if int(step) < len(steps) else []
                        if bare(f) in [bare(x) for x in ([lists] if isinstance(lists, str) else lists)]:
                            mask[i // 64] |= 1 << (i % 64)
                    try:
                        code = self.placed(f)
                    except NotYet as e:
                        missing[str(e)] += 1
                        code = None
                    rows.append(f"{{{index}, {step}, {{{mask[0]:#x}ull, {mask[1]:#x}ull}}}}")
                    names.append((bare(f), code is not None))
                    if code is not None:
                        cases.append((len(rows) - 1, bare(f), code))
            first.append(len(rows))
        kinds = [set(), set(), set(), set(), set(), set()]
        moving, still = self.tag("blocks_motion_in_heightmap"), self.tag("blocks_motion_in_heightmap_no_leaves")
        wet = {self.blocks[b] for b in ("water", "lava", "kelp", "kelp_plant", "seagrass", "tall_seagrass", "bubble_column") if b in self.blocks}
        air = {self.blocks[b] for b in ("air", "cave_air", "void_air") if b in self.blocks}
        out = ["// Made by tools/compile_features.py from the game's data: do not edit", "#pragma once", "#include \"mccuda/features.hpp\"", "", "namespace mccuda {", "",
               "struct PlacedFeature { int index, step; uint64_t biomes[2]; };",
               f"constexpr int FEATURES = {len(rows)};",
               f"MCCUDA_HD int feature_first(int dim) {{ constexpr int f[] = {{{', '.join(map(str, first))}}}; return f[dim]; }}",
               "MCCUDA_HD_FN PlacedFeature placed_feature(int f) {", "    constexpr PlacedFeature t[] = {" + ", ".join(rows) + "};", "    return t[f];", "}",
               "MCCUDA_HD bool has_feature(int biome, int f) { PlacedFeature p = placed_feature(f); return p.biomes[biome >> 6] >> (biome & 63) & 1; }",
               "inline const char* feature_name(int f) { static const char* n[] = {" + ", ".join(f'"{n}"' for n, _ in names) + "}; return f < FEATURES ? n[f] : nullptr; }",
               "inline bool feature_written(int f) { constexpr bool w[] = {" + ", ".join(str(w).lower() for _, w in names) + "}; return w[f]; }", ""]
        ores = ["MCCUDA_HD_FN int ore_target(int list, uint16_t b, int y) {", "    switch (list) {"]
        ores += [f"    case {i}:{c} break;" for c, i in self.ores.items()] + ["    }", "    return NO_BLOCK;", "}", ""]
        heights = ["MCCUDA_HD int height_kinds(uint16_t b) {",
                   f"    if ({self.test_in(air, 'b')}) return 0;",
                   "    int kinds = 1 << WORLD_SURFACE_WG | 1 << WORLD_SURFACE;",
                   f"    bool wet = {self.test_in(wet, 'b')};",
                   f"    if ({self.test_in(moving, 'b')}) kinds |= 1 << OCEAN_FLOOR_WG | 1 << OCEAN_FLOOR | 1 << MOTION_BLOCKING;",
                   f"    if ({self.test_in(still, 'b')}) kinds |= 1 << MOTION_BLOCKING_NO_LEAVES;",
                   "    if (wet) kinds |= 1 << MOTION_BLOCKING | 1 << MOTION_BLOCKING_NO_LEAVES;",
                   "    return kinds;", "}", ""]
        runs = []
        for i, name, code in cases:
            runs += [f"MCCUDA_HD_FN void feature_{i}(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {{   // {name}", "    " + code, "}"]
        runs += ["", "MCCUDA_HD_FN void run_feature(FeatureLevel& l, FeatureRandom& r, int f, Pos p) {", "    switch (f) {"]
        runs += [f"    case {i}: feature_{i}(l, r, f, p); break;" for i, _, _ in cases] + ["    }", "}", "", "} // namespace mccuda", ""]
        words = (max(self.blocks.values()) >> 6) + 1
        sets = ["template <int SET> MCCUDA_HD bool block_in(uint16_t b);"]
        for ids, i in self.sets.items():
            bits = [0] * words
            for b in ids:
                bits[b >> 6] |= 1 << (b & 63)
            sets.append(f"template <> MCCUDA_HD bool block_in<{i}>(uint16_t b) {{ constexpr uint64_t s[] = {{{', '.join(f'{v:#x}ull' for v in bits)}}}; return s[b >> 6] >> (b & 63) & 1; }}")
        return "\n".join(out + sets + [""] + ores + heights + runs), [n for n, w in names if not w], missing


def main(jar: str, biomes: list[str], order: list[str]) -> None:
    c = FeatureCompiler(jar, biomes)
    text, left, missing = c.compile(order)
    OUT_HPP.write_text(text, encoding="utf-8", newline="\n")
    print(f"Compiled {text.count('MCCUDA_HD_FN void feature_')} decorations, {len(left)} left: " + ", ".join(f"{k} {v}" for k, v in missing.most_common()))


if __name__ == "__main__":
    raise SystemExit("run verify/update_worldgen.py")
