"""The buildings of Minecraft 26.4.1: pieces, pools they are drawn from, and what changes their blocks as they are placed.

Two outputs. The rules go to include/mccuda/generated/structure_rules.hpp. The pieces themselves are Mojang's work and stay out of the repository:
they are converted here, from the jar of whoever runs this, into build/structures.bin, which MCSim loads (include/mccuda/structure_data.hpp).
"""
from __future__ import annotations

import gzip
import json
import re
import struct
from pathlib import Path
from typing import Any

from compile_features import DATA, FACING, FeatureCompiler, bare, flt

ROOT = Path(__file__).resolve().parent.parent
OUT_HPP = ROOT / "include" / "mccuda" / "generated" / "structure_rules.hpp"
OUT_BIN = ROOT / "build" / "structures.bin"
HAS_NBT, IS_JIGSAW, IS_MARK = 1, 2, 4
FULL_CUBE, DYNAMIC = 2, 60


def read_nbt(b: bytes) -> Any:
    b = gzip.decompress(b) if b[:2] == b"\x1f\x8b" else b
    at = 0

    def take(f: str) -> Any:
        nonlocal at
        v = struct.unpack_from(f, b, at)[0]
        at += struct.calcsize(f)
        return v

    def text() -> str:
        nonlocal at
        n = take(">H")
        at += n
        return b[at - n:at].decode("utf8", "replace")

    def value(t: int) -> Any:
        if t < 7:
            return take((">b", ">h", ">i", ">q", ">f", ">d")[t - 1])
        if t == 8:
            return text()
        if t == 9:
            k, n = take(">b"), take(">i")
            return [value(k) for _ in range(n)]
        if t == 10:
            d = {}
            while k := take(">b"):
                name = text()
                d[name] = value(k)
            return d
        return [take({7: ">b", 11: ">i", 12: ">q"}[t]) for _ in range(take(">i"))]

    take(">b")
    text()
    return value(10)


def written(s: str) -> dict[str, Any]:
    """A block state as commands write it"""
    name, _, props = s.rstrip("]").partition("[")
    return {"id": name, "properties": dict(p.split("=") for p in props.split(",") if p)}


class StructureCompiler:
    def __init__(self, c: FeatureCompiler) -> None:
        self.c, self.zf, self.states = c, c.zf, c.states
        names = self.zf.namelist()
        self.templates = sorted(n[len(DATA) + 10:-4] for n in names if n.startswith(DATA + "structure/") and n.endswith(".nbt"))
        self.template_id = {n: i for i, n in enumerate(self.templates)}
        self.pools = sorted(n[len(DATA) + 23:-5] for n in names if n.startswith(DATA + "worldgen/template_pool/") and n.endswith(".json"))
        self.pool_id = {n: i for i, n in enumerate(self.pools)}         # then the names that only stand for a pool
        self.names: dict[str, int] = {"empty": 0}
        self.lists: dict[str, int] = {}
        self.list_code: list[str] = []
        self.capped: list[str] = []
        self.marks: dict[str, int] = {}
        self.features: dict[str, int] = {}

    # ------------------------------------------------------------------------------------------------ which structure starts

    def biomes(self, v: str, ids: dict[str, int]) -> set[int]:
        if not v.startswith("#"):
            return {ids[bare(v)]}
        out: set[int] = set()
        for x in self.c.data("tags/worldgen/biome", v[1:])["values"]:
            out |= self.biomes(x if isinstance(x, str) else x["id"], ids)
        return out

    def starts(self, ids: dict[str, int]) -> str:
        """For each structure, what decides whether it starts: its kind, its biomes, and for jigsaws where the first piece goes"""
        kinds = ["jigsaw", "desert_pyramid", "jungle_temple", "swamp_hut", "igloo", "ocean_ruin", "shipwreck", "buried_treasure", "ocean_monument",
                 "woodland_mansion", "mineshaft", "fortress", "nether_fossil", "end_city", "stronghold", "ruined_portal"]
        names = sorted(n[len(DATA) + 19:-5] for n in self.zf.namelist() if n.startswith(DATA + "worldgen/structure/") and n.endswith(".json"))
        mask = lambda s: "{0x%xull, 0x%xull}" % (sum(1 << i for i in s) & 2**64 - 1, sum(1 << i for i in s) >> 64)
        rows, in_step = [], {}
        steps = ["raw_generation", "lakes", "local_modifications", "underground_structures", "surface_structures", "strongholds", "underground_ores",
                 "underground_decoration", "fluid_springs", "vegetal_decoration", "top_layer_modification"]
        for n in names:
            d = self.c.data("worldgen/structure", n)
            step = steps.index(d["step"])
            index = in_step.get(step, 0)
            in_step[step] = index + 1
            kind, pool, anchor, y, span, project = bare(d["type"]), -1, -1, 0, 1, 0
            if kind == "jigsaw":
                pool = self.pool_id[bare(d["start_pool"])]
                if "start_jigsaw_name" in d:
                    anchor = self.name(d["start_jigsaw_name"])
                h = d["start_height"]
                if "absolute" in h:
                    y = h["absolute"]
                else:
                    assert bare(h["type"]) == "uniform", h
                    y, span = h["min_inclusive"]["absolute"], h["max_inclusive"]["absolute"] - h["min_inclusive"]["absolute"] + 1
                assert d.get("project_start_to_heightmap", "WORLD_SURFACE_WG") == "WORLD_SURFACE_WG"
                project = int("project_start_to_heightmap" in d)
            variant = int(d.get("is_beached", False)) or int(d.get("mineshaft_type") == "mesa")
            rows.append(f'    {{"{n}", START_{kinds.index(kind)}, {mask(self.biomes(d["biomes"], ids))}, {pool}, {anchor}, {y}, {span}, {project}, {variant}, {step}, {index}}},')
        sets = []
        for n in sorted(n[len(DATA) + 23:-5] for n in self.zf.namelist() if n.startswith(DATA + "worldgen/structure_set/") and n.endswith(".json")):
            members = self.c.data("worldgen/structure_set", n)["structures"]
            sets.append((n, [(names.index(bare(m["structure"])), m["weight"]) for m in members]))
        most = max(len(m) for _, m in sets)
        out = ["// Made by tools/compile_structures.py from the game's data: do not edit", "#pragma once", '#include "mccuda/structure_starts.hpp"', "", "namespace mccuda {", "",
               "enum StartKind : int { " + ", ".join(f"START_{k.upper()} = {i}" for i, k in enumerate(kinds)) + " };"]
        out += [r.replace(f"START_{i},", f"START_{k.upper()},") for r in [] for i, k in enumerate(kinds)]
        for i, k in reversed(list(enumerate(kinds))):
            rows = [r.replace(f"START_{i},", f"START_{k.upper()},") for r in rows]
        required = mask(self.biomes("#required_ocean_monument_surrounding", ids))
        places = ["on_land_surface", "partly_buried", "on_ocean_floor", "in_mountain", "underground", "in_nether"]
        portals = [self.template_id[f"ruined_portal/portal_{i}"] for i in range(1, 11)] + [self.template_id[f"ruined_portal/giant_portal_{i}"] for i in range(1, 4)]
        setups = []
        for i, n in enumerate(names):
            d = self.c.data("worldgen/structure", n)
            if bare(d["type"]) == "ruined_portal":
                setups += [f"    {{{i}, {places.index(u['placement'])}, {flt(u['air_pocket_probability'])}, {flt(u['weight'])}}}," for u in d["setups"]]
        ships = lambda names: ", ".join(str(self.template_id["shipwreck/" + v]) for v in names.split())
        beached = "with_mast sideways_full sideways_fronthalf sideways_backhalf rightsideup_full rightsideup_fronthalf rightsideup_backhalf"
        ocean = "with_mast upsidedown_full upsidedown_fronthalf upsidedown_backhalf sideways_full sideways_fronthalf sideways_backhalf rightsideup_full rightsideup_fronthalf rightsideup_backhalf"
        beached += " with_mast_degraded rightsideup_full_degraded rightsideup_fronthalf_degraded rightsideup_backhalf_degraded"
        ocean += " " + " ".join(v + "_degraded" for v in ocean.split())
        out += ["", f"inline const int SHIPS_BEACHED[{len(beached.split())}] = {{{ships(beached)}}};", f"inline const int SHIPS_OCEAN[{len(ocean.split())}] = {{{ships(ocean)}}};"]
        out += [f"inline const int IGLOO_PIECES[3] = {{{', '.join(str(self.template_id['igloo/' + v]) for v in ('top', 'middle', 'bottom'))}}};"]
        out += ["", "enum PortalPlace : int { " + ", ".join(f"PORTAL_{v.upper()} = {i}" for i, v in enumerate(places)) + " };",
                f"inline const int PORTAL_PIECES[13] = {{{', '.join(map(str, portals))}}};       // ten, then the three giants",
                f"constexpr int PORTAL_SETUPS = {len(setups)};", "inline const PortalSetup PORTAL_SETUP[PORTAL_SETUPS] = {", *setups, "};", ""]
        out += [f"constexpr int STRUCTURES = {len(names)};", f"inline const StructureInfo STRUCTURE_INFO[STRUCTURES] = {{", *rows, "};",
                f"inline const BiomeMask MONUMENT_SURROUNDING = {required};", "",
                "// The sets in alphabetical order, which is that of StructureSetKind except that the strongholds are among them",
                f"struct StructureSetInfo {{ const char* name; int count; int member[{most}]; int weight[{most}]; }};",
                f"constexpr int STRUCTURE_SET_COUNT = {len(sets)};", f"inline const StructureSetInfo STRUCTURE_SET_INFO[STRUCTURE_SET_COUNT] = {{"]
        out += [f'    {{"{n}", {len(m)}, {{{", ".join(str(a) for a, _ in m)}}}, {{{", ".join(str(b) for _, b in m)}}}}},' for n, m in sets]
        out += ["};", "", "} // namespace mccuda", ""]
        return "\n".join(out)

    # ------------------------------------------------------------------------------------------------ what changes blocks

    def processors(self, p: Any) -> int:
        """The number of a list of processors, a case of process_blocks; -1: none"""
        if isinstance(p, str):
            p = self.c.data("worldgen/processor_list", p)
        p = p["processors"] if isinstance(p, dict) else p
        if isinstance(p, str):
            return self.processors(p)
        if not p:
            return -1
        key = json.dumps(p, sort_keys=True)
        if key not in self.lists:
            self.lists[key] = len(self.lists)
            caps = [q for q in p if bare(q["processor_type"]) == "capped"]
            self.list_code.append("".join(self.processor(q) for q in p if q not in caps) + "return true;")
            self.capped.append(" ".join(f"if (k == {k}) {{ limit = {self.limit(q['limit'])}; {self.processor(q['delegate'])}return true; }}" for k, q in enumerate(caps)))
        return self.lists[key]

    def limit(self, n: Any) -> int:
        assert isinstance(n, int), n
        return n

    def processor(self, p: dict[str, Any]) -> str:
        t = bare(p["processor_type"])
        if t == "protected_blocks":
            return f"if ({self.c.is_in(self.c.block_list(p['value']), 'l.block(b.p)')}) return false; "
        if t == "block_rot":
            some = f"{self.c.is_in(self.c.block_list(p['rottable_blocks']), 'state_block(b.state)')} && " if "rottable_blocks" in p else ""
            return f"if ({some}!(b.roll() <= {flt(p['integrity'])})) return false; "
        if t == "rule":
            code = "{ LegacyRandomSource r = LegacyRandomSource::from_seed(position_seed(b.p.x, b.p.y, b.p.z)); "
            for q in p["rules"]:
                tests = [self.rule(q["input_predicate"], "b.state"), self.rule(q["location_predicate"], "l.at(b.p)")]
                if "position_predicate" in q:
                    tests.append(self.place(q["position_predicate"]))
                nbt = "b.nbt = true; " if bare(q.get("block_entity_modifier", {}).get("type", "passthrough")) == "append_loot" else ""
                assert bare(q.get("block_entity_modifier", {}).get("type", "passthrough")) in ("passthrough", "append_loot")
                code += f"if ({' && '.join(v for v in tests if v != 'true') or 'true'}) {{ b.state = {self.states.of(q['output_state'])}; {nbt}}} else "
            return code.removesuffix(" else ") + " } "
        raise NotImplementedError(t)

    def rule(self, n: dict[str, Any], state: str) -> str:
        t = bare(n["predicate_type"])
        if t == "always_true":
            return "true"
        if t == "block_match":
            return f"state_block({state}) == {self.c.blocks[bare(n['block'])]}"
        if t == "random_block_match":
            return f"state_block({state}) == {self.c.blocks[bare(n['block'])]} && next_float(r) < {flt(n['probability'])}"
        if t == "blockstate_match":
            return f"{state} == {self.states.of(n['block_state'])}"
        if t == "random_blockstate_match":
            return f"{state} == {self.states.of(n['block_state'])} && next_float(r) < {flt(n['probability'])}"
        if t == "tag_match":
            return self.c.is_in(self.c.tag(n["tag"]), f"state_block({state})")
        raise NotImplementedError(t)

    def place(self, n: dict[str, Any]) -> str:
        t = bare(n["predicate_type"])
        if t == "always_true":
            return "true"
        if t == "axis_aligned_linear_pos":
            k = n.get("axis", "y")
            return (f"next_float(r) <= clamped_lerp_f(inverse_lerp_f(static_cast<float>(iabs(b.p.{k} - b.reference.{k})), {flt(n.get('min_dist', 0))}, {flt(n.get('max_dist', 0))}), "
                    f"{flt(n.get('min_chance', 0))}, {flt(n.get('max_chance', 0))})")
        raise NotImplementedError(t)

    # ------------------------------------------------------------------------------------------------ pieces

    def template(self, name: str) -> int:
        """The game's data asks for a few pieces that are not there: to the game they are empty ones"""
        if bare(name) not in self.template_id:
            self.template_id[bare(name)] = len(self.template_id)
            self.heights.append(2)
        return self.template_id[bare(name)]

    def pool(self, name: str) -> int:
        name = bare(name)
        return self.pool_id.setdefault(name, len(self.pool_id))

    def name(self, name: str) -> int:
        return self.names.setdefault(bare(name), len(self.names))

    def pieces(self) -> list[bytes]:
        infos, blocks, jigsaws, marks = [], [], [], []
        self.heights = []
        count = 0
        for name in self.templates:
            t = read_nbt(self.zf.read(f"{DATA}structure/{name}.nbt"))
            sx, sy, sz = t["size"]
            assert max(sx, sy, sz) < 256
            self.heights.append(sy)
            palettes = t["palettes"] if "palettes" in t else [t["palette"]]
            start, first_jigsaw, first_mark = count, len(jigsaws), len(marks)
            for k, palette in enumerate(palettes):
                state = [self.states.of(s) for s in palette]
                rows, joints = [], []
                for b in t["blocks"]:
                    s, nbt = state[b["state"]], b.get("nbt")
                    x, y, z = b["pos"]
                    flags = self.states.flags[s]
                    rows.append((2 if nbt is not None else 0 if flags >> FULL_CUBE & 1 and not flags >> DYNAMIC & 1 else 1, y, x, z, s, nbt))
                rows.sort(key=lambda r: r[:4])
                for _, y, x, z, s, nbt in rows:
                    kind, (block, props) = HAS_NBT if nbt is not None else 0, self.states.read(s)
                    if block == "jigsaw":
                        kind |= IS_JIGSAW
                        front, top = props["orientation"].split("_")
                        joint = nbt.get("joint", "rollable" if front in ("up", "down") else "aligned")
                        joints.append(struct.pack("<8B4H2h", x, y, z, FACING.index(front), FACING.index(top), joint == "rollable", 0, 0, self.name(nbt.get("name", "empty")),
                                                  self.name(nbt.get("target", "empty")), self.pool(nbt.get("pool", "empty")), self.states.of(written(nbt.get("final_state", "minecraft:air"))),
                                                  nbt.get("placement_priority", 0), nbt.get("selection_priority", 0)))
                    if block == "structure_block" and nbt.get("mode") == "DATA":
                        kind |= IS_MARK
                        if k == 0:
                            marks.append(struct.pack("<4B", x, y, z, self.marks.setdefault(nbt.get("metadata", "").lower(), len(self.marks))))
                    blocks.append(struct.pack("<4BH", x, y, z, kind, s))
                assert k == 0 or joints == jigsaws[first_jigsaw:], name
                if k == 0:
                    jigsaws += joints
            count += len(t["blocks"]) * len(palettes)
            infos.append(struct.pack("<10i", sx, sy, sz, start, len(t["blocks"]), len(palettes), first_jigsaw, len(jigsaws) - first_jigsaw, first_mark, len(marks) - first_mark))
        return [b"".join(v) for v in (infos, blocks, jigsaws, marks)]

    def pool_tables(self) -> list[bytes]:
        pools, weighted, elements, parts = [], [], [], []

        def part(e: dict[str, Any]) -> bytes:
            t = bare(e["element_type"])
            assert t in ("single_pool_element", "legacy_single_pool_element") and "corner_constraint" not in e and "override_liquid_settings" not in e, e
            return struct.pack("<HhH", self.template(e["location"]), self.processors(e["processors"]), t[0] == "l")

        for name in self.pools:
            j = self.c.data("worldgen/template_pool", name)
            first, tallest = len(weighted), 0
            for e in j["elements"]:
                x = e["element"]
                t, start, feature = bare(x["element_type"]), len(parts), -1
                if t == "feature_pool_element":
                    feature, tall = self.features.setdefault(x["feature"], len(self.features)), 1
                elif t == "list_pool_element":
                    parts += [part(y) for y in x["elements"]]
                elif t != "empty_pool_element":
                    parts.append(part(x))
                own = [struct.unpack("<HhH", p)[0] for p in parts[start:]]
                tallest = max(tallest, max([self.heights[i] for i in own] + [int(feature >= 0)]))
                elements.append(struct.pack("<4i", 0 if t == "empty_pool_element" else 2 if feature >= 0 else 1, x.get("projection", "rigid") == "rigid", start if feature < 0 else feature, len(own)))
                weighted += [len(elements) - 1] * e["weight"]
            pools.append(struct.pack("<4i", first, len(weighted) - first, self.pool(j["fallback"]), tallest))
        pools += [struct.pack("<4i", 0, -1, 0, 0)] * (len(self.pool_id) - len(pools))        # names no pool has
        return [b"".join(pools), struct.pack(f"<{len(weighted)}H", *weighted), b"".join(elements), b"".join(parts)]

    # ------------------------------------------------------------------------------------------------ all together

    def write(self) -> None:
        """The data to its file"""
        sections = self.pieces() + self.pool_tables()
        missing = len(self.template_id) - len(self.templates)
        sections[0] += bytes(40 * missing)
        at, head = 4 * (2 + len(sections)), []
        for s in sections:
            at = at + 15 & ~15
            head.append(at)
            at += len(s)
        out = bytearray(at)
        struct.pack_into(f"<{len(sections) + 2}i", out, 0, 0x4D435354, at, *head)
        for h, s in zip(head, sections):
            out[h:h + len(s)] = s
        OUT_BIN.parent.mkdir(exist_ok=True)
        OUT_BIN.write_bytes(out)
        print(f"Compiled {len(self.templates)} pieces ({missing} more are missing in the game), {len(self.pools)} pools ({at / 1e6:.1f} MB)")

    def rules(self) -> str:
        """The lists of processors as code, once everything that has one was compiled"""
        word = lambda n: re.sub(r"\W+", "_", n).upper()
        rows = ["// Made by tools/compile_structures.py from the game's data: do not edit", "#pragma once", '#include "mccuda/templates.hpp"', "", "namespace mccuda {", "",
                f"constexpr int TEMPLATES = {len(self.template_id)}, POOLS = {len(self.pool_id)};",
                "enum MarkKind : int { " + ", ".join(f"MARK_{word(m) or 'NONE'} = {i}" for m, i in self.marks.items()) + " };", "",
                "// A block of a piece about to be placed, as a list of processors changes it; false: not placed",
                "MCCUDA_HD_FN bool process_block(int list, const FeatureLevel& l, PieceBlock& b) {", "    switch (list) {"]
        rows += [f"    case {i}: {c}" for i, c in enumerate(self.list_code)] + ["    }", "    return true;", "}", ""]
        rows += ["// Then the changes that happen to so many blocks only: the k-th of the list, tried on one block; false: no such change",
                 "MCCUDA_HD_FN bool process_some(int list, int k, const FeatureLevel& l, PieceBlock& b, int& limit) {", "    switch (list) {"]
        rows += [f"    case {i}: {c} break;" for i, c in enumerate(self.capped) if c] + ["    }", "    return false;", "}", "", "} // namespace mccuda", ""]
        return "\n".join(rows)
