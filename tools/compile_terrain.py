"""Material rules, biomes and biome search tree of Minecraft 26.4.1 -> include/mccuda/generated/terrain_rules.hpp.

The rules are the JSON of the game's own data pack turned into nested ifs; the search tree is the game's (order matters where two
biomes are equally close), written out by verify/World.java.
"""
from __future__ import annotations

import json
from pathlib import Path
from typing import Any

from compile_noiserouter import NoiseRouterCompiler, _c_ident, _f32, _f64, _strip_ns

ROOT = Path(__file__).resolve().parent.parent
OUT_HPP = ROOT / "include" / "mccuda" / "generated" / "terrain_rules.hpp"
DIMS = {"overworld": "ow", "nether": "ne", "end": "en"}


class RuleCompiler:
    def __init__(self, noises: NoiseRouterCompiler, biomes: list[str]) -> None:
        self.nr = noises
        self.biomes = [_strip_ns(b) for b in biomes]
        self.rules, self.conditions = {}, {}
        for name in self.nr.zf.namelist():
            for kind, into in (("material_rule/", self.rules), ("material_condition/", self.conditions)):
                k = "data/minecraft/worldgen/" + kind
                if name.startswith(k) and name.endswith(".json"):
                    into[name[len(k):-5]] = json.loads(self.nr.zf.read(name))
        self.done: dict[str, str] = {}
        self.functions: list[str] = []
        self.flat: dict[str, list[str]] = {d: [] for d in DIMS}      # noises asked once a column
        self.random: dict[str, list[str]] = {d: ["aquifer", "ore"] for d in DIMS}

    def anchor(self, a: dict[str, int]) -> str:
        (kind, v), = a.items()
        return {"absolute": f"{v}", "above_bottom": f"(c.low + {v})", "below_top": f"(c.high - {v})"}[kind]

    def condition(self, dim: str, n: Any) -> str:
        if isinstance(n, str):
            return self.condition(dim, self.conditions[_strip_ns(n)])
        t, p = _strip_ns(n["type"]), DIMS[dim]
        if t == "biome":
            names = n["biome_is"] if isinstance(n["biome_is"], list) else [n["biome_is"]]
            mask = [0, 0]
            for b in names:
                i = self.biomes.index(_strip_ns(b))
                mask[i // 64] |= 1 << (i % 64)
            return f"c.biome_in({mask[0]:#x}ull, {mask[1]:#x}ull)"
        if t == "noise_threshold":
            i = self.nr._reg_noise(dim, n["noise"])
            if n.get("is_3d"):
                v = f"c.noise3(c.t.nr.{p}_noises[{i}])"
            else:
                k = _strip_ns(n["noise"])
                if k not in self.flat[dim]:
                    self.flat[dim].append(k)
                v = f"c.noise2({self.flat[dim].index(k)}, c.t.nr.{p}_noises[{i}])"
            return f"between({v}, {_f64(n['min_threshold'])}, {_f64(n['max_threshold'])})"
        if t == "not":
            return f"!({self.condition(dim, n['invert'])})"
        if t == "hole":
            return "c.surface_depth <= 0"
        if t == "steep":
            return "(c.slope_x <= -4 || c.slope_z >= 4)"
        if t == "above_preliminary_surface":
            return "c.y >= c.min_surface()"
        if t == "temperature":
            return "c.cold()"
        if t == "stone_depth":
            depth = "c.below" if n["surface_type"] == "ceiling" else "c.above"
            more = " + c.surface_depth" if n["add_surface_depth"] else ""
            more += f" + c.secondary({n['secondary_depth_range']})" if n["secondary_depth_range"] else ""
            return f"{depth} <= {1 + n['offset']}{more}"
        if t == "water":
            stone = " + c.above" if n["add_stone_depth"] else ""
            return f"(c.water == NO_WATER || c.y{stone} >= c.water + {n['offset']} + c.surface_depth * {n['surface_depth_multiplier']})"
        if t == "y_above":
            stone = " + c.above" if n["add_stone_depth"] else ""
            return f"c.y{stone} >= {self.anchor(n['anchor'])} + c.surface_depth * {n['surface_depth_multiplier']}"
        if t == "vertical_gradient":
            return f"c.fades(c.t.{p}_random[{self.rng(dim, n['random_name'])}], {self.anchor(n['true_at_and_below'])}, {self.anchor(n['false_at_and_above'])})"
        raise ValueError(f"unknown material condition {t}")

    def rng(self, dim: str, name: str) -> int:
        k = _strip_ns(name)
        if k not in self.random[dim]:
            self.random[dim].append(k)
        return self.random[dim].index(k)

    def block(self, state: Any) -> str:
        if not isinstance(state, str):
            raise ValueError(f"block with properties {state}")
        return f"BlockId::{_strip_ns(state).upper()}"

    def rule(self, dim: str, n: Any, pad: str) -> list[str]:
        if isinstance(n, str):
            return [f"{pad}if (int r = {self.named(dim, n)}(c); r >= 0) return r;"]
        t, p = _strip_ns(n["type"]), DIMS[dim]
        if t == "sequence":
            return [line for r in n["sequence"] for line in self.rule(dim, r, pad)]
        if t == "condition":
            return [f"{pad}if ({self.condition(dim, n['if_true'])}) {{"] + self.rule(dim, n["then_run"], pad + "    ") + [pad + "}"]
        if t == "block":
            return [f"{pad}return {self.block(n['result_state'])};"]
        if t == "bandlands":
            return [f"{pad}return c.band();"]
        if t == "ore_vein":
            f = [f"nr_{p}_{_c_ident(n[k])}" for k in ("density", "richness", "filler_gap")]
            b = ", ".join(self.block(n[k]) for k in ("ore_block", "raw_ore_block", "filler_block"))
            return [f"{pad}if (int r = c.vein(c.t.{p}_random[1], {', '.join(f)}, {b}, {_f32(n['raw_ore_chance'])}); r >= 0) return r;"]
        raise ValueError(f"unknown material rule {t}")

    def named(self, dim: str, ref: str) -> str:
        k = _strip_ns(ref)
        fn = f"rule_{DIMS[dim]}_{_c_ident(k)}"
        if fn not in self.done:
            self.done[fn] = k
            body = self.rule(dim, self.rules[k], "    ")
            self.functions.append("\n".join([f"MCCUDA_HD_FN int {fn}(Column& c) {{"] + body + ([] if body[-1].startswith("    return ") else ["    return -1;"]) + ["}"]))
        return fn


def main(tables: str, biomes: list[str]) -> None:
    nr = NoiseRouterCompiler()
    c = RuleCompiler(nr, biomes)
    roots = {d: c.named(d, nr.settings[d]["material_rule"]) for d in DIMS}
    extra = ["surface", "surface_secondary", "clay_bands_offset", "badlands_pillar", "badlands_pillar_roof", "badlands_surface",
             "iceberg_pillar", "iceberg_pillar_roof", "iceberg_surface"]
    own = {d: {n: nr._reg_noise(d, n) for n in (extra if d == "overworld" else extra[:2] if d == "nether" else [])} for d in DIMS}
    nr.compile_all()

    climate = {}
    for b in c.biomes:
        j = json.loads(nr.zf.read(f"data/minecraft/worldgen/biome/{b}.json"))
        climate[b] = (j["temperature"], j.get("temperature_modifier", "none") == "frozen", j["has_precipitation"])
    trees, lines, at = {}, Path(tables).read_text().splitlines(), 0
    while at < len(lines):
        name, count = lines[at].split()
        nodes = []
        for line in lines[at + 1: at + 1 + int(count)]:
            v = line.split()
            box = [int(x) for x in v[1:15]]
            nodes.append((box, int(v[0]), c.biomes.index(_strip_ns(v[15])) if len(v) > 15 else -1))
        trees[name.replace("the_", "")] = nodes
        at += 1 + int(count)

    out = ["#pragma once",
           "// AUTO-GENERATED BY tools/compile_terrain.py from the data of Minecraft 26.4.1",
           '#include "mccuda/generated/ids.hpp"', '#include "mccuda/generated/noiserouter.hpp"', "", "namespace mccuda {", "",
           "namespace Biome {  // in the order of the game's registry", "enum : int16_t {"]
    out += ["    " + ", ".join(b.upper() for b in c.biomes) + ", COUNT", "};",
            f"MCCUDA_HD float temperature(int b) {{ constexpr float t[] = {{{', '.join(_f32(climate[b][0]) for b in c.biomes)}}}; return t[b]; }}",
            f"MCCUDA_HD bool patchy_ice(int b) {{ return {' || '.join('b == ' + b.upper() for b in c.biomes if climate[b][1])}; }}",
            f"MCCUDA_HD bool rains(int b) {{ constexpr bool t[] = {{{', '.join(str(climate[b][2]).lower() for b in c.biomes)}}}; return t[b]; }}   // or snows",
            "inline const char* name(int b) { static const char* const n[] = {" + ", ".join(f'"{b}"' for b in c.biomes) + "}; return b < COUNT ? n[b] : nullptr; }",
            "}", "",
            "// The game's search tree, a node before its children: box of the seven climate values, where the node after it starts, biome (-1: has children)",
            "struct BiomeNode { int16_t low_high[14]; int16_t next, biome; };"]
    for name, nodes in trees.items():
        out.append(f"constexpr int {name.upper()}_BIOME_NODES = {len(nodes)};")
        out.append(f"inline const BiomeNode* {name}_biome_nodes() {{")
        out.append("    static const BiomeNode n[] = {")
        out += ["        " + ", ".join("{{%s}, %d, %d}" % (", ".join(map(str, b)), nx, bi) for b, nx, bi in nodes[i:i + 4]) + "," for i in range(0, len(nodes), 4)]
        out += ["    };", "    return n;", "}"]
    out.append("")
    for d, p in DIMS.items():
        for n, i in own[d].items():
            out.append(f"constexpr int {p.upper()}_{n.upper()} = {i};")
        out.append(f"constexpr int {p.upper()}_NUM_RANDOM = {len(c.random[d])};")
        out.append(f"inline const char* {p}_random_name(int i) {{ static const char* const n[] = {{{', '.join(chr(34) + 'minecraft:' + r + chr(34) for r in c.random[d])}}}; return n[i]; }}")
    out += [f"constexpr int MAX_FLAT_NOISES = {max(1, *(len(v) for v in c.flat.values()))};",
            "} // namespace mccuda", "", '#include "mccuda/terrain_column.hpp"', "", "namespace mccuda {", ""]
    out += [f"MCCUDA_HD_FN int {f}(Column& c);" for f in c.done]
    out += [""] + c.functions + [""]
    out.append("MCCUDA_HD int material(int dim, Column& c) { return dim == 0 ? %s(c) : dim == 1 ? %s(c) : %s(c); }" % (roots["overworld"], roots["nether"], roots["end"]))
    out += ["", "} // namespace mccuda", ""]
    OUT_HPP.write_text("\n".join(out), encoding="utf-8", newline="\n")
    print(f"Compiled {len(c.done)} material rules, {len(c.biomes)} biomes -> {OUT_HPP}")
