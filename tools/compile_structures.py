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

from compile_features import DATA, FACING, FeatureCompiler, bare, flt, yes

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

    # ------------------------------------------------------------------------------------------------ what is built where

    def biome_bits(self, b: Any) -> list[int]:
        def names(v: Any) -> set[str]:
            if isinstance(v, list):
                return set().union(*map(names, v))
            v = v if isinstance(v, str) else v["id"]
            return names(self.c.data("tags/worldgen/biome", v[1:])["values"]) if v[0] == "#" else {bare(v)}
        bits = sum(1 << self.c.biomes.index(n) for n in names(b))
        return [bits & (1 << 64) - 1, bits >> 64]

    def height(self, h: dict[str, Any]) -> tuple[int, int]:
        """The lowest and the highest it may start; the Nether is 128 blocks high to its generator"""
        if "type" not in h:
            return (h["absolute"], h["absolute"])
        assert bare(h["type"]) == "uniform"
        return tuple(h[k]["absolute"] if "absolute" in h[k] else 127 - h[k]["below_top"] for k in ("min_inclusive", "max_inclusive"))

    def structures(self, order: list[str]) -> str:
        """order: the game's structures, then its sets of structures, as its registries have them"""
        names, sets = [[bare(n) for n in line.split()[1:]] for line in order]
        steps = ("raw_generation", "lakes", "local_modifications", "underground_structures", "surface_structures", "strongholds", "underground_ores", "underground_decoration",
                 "fluid_springs", "vegetal_decoration", "top_layer_modification")
        count: dict[str, int] = {}
        rows, setups = [], []
        placements = ("on_land_surface", "partly_buried", "on_ocean_floor", "in_mountain", "underground", "in_nether")
        for n in names:
            j = self.c.data("worldgen/structure", n)
            kind, step = bare(j["type"]), j["step"]
            index = count[step] = count.get(step, -1) + 1
            low, high = self.height(j.get("start_height", j.get("height", {"absolute": 0})))
            first, variant = 0, 0
            if kind == "ruined_portal":
                first, variant = len(setups), len(j["setups"])
                setups += [f"{{PortalPlace({placements.index(s['placement'])}), {flt(s['air_pocket_probability'])}, {flt(s['mossiness'])}, {', '.join(yes(s[k]) for k in ('overgrown', 'vines', 'can_be_cold', 'replace_with_blackstone'))}, {flt(s['weight'])}}}" for s in j["setups"]]
            variant += j.get("mineshaft_type") == "mesa" or j.get("biome_temp") == "warm" or j.get("is_beached", False)
            assert j.get("project_start_to_heightmap", "WORLD_SURFACE_WG") == "WORLD_SURFACE_WG"
            assert "pool_aliases" not in j or n == "trial_chambers"
            b = self.biome_bits(j["biomes"])
            rows.append(f"        {{BUILD_{kind.upper()}, {steps.index(step)}, {index}, ADAPT_{j.get('terrain_adaptation', 'none').upper()}, {{0x{b[0]:x}ull, 0x{b[1]:x}ull}}, "
                        f"{self.pool(j['start_pool']) if 'start_pool' in j else 0}, {self.name(j['start_jigsaw_name']) if 'start_jigsaw_name' in j else -1}, {j.get('size', 0)}, {low}, {high}, "
                        f"{j.get('max_distance_from_center', 0)}, {j.get('dimension_padding', 0)}, {yes('project_start_to_heightmap' in j)}, {yes(j.get('use_expansion_hack', False))}, "
                        f"{yes(j.get('liquid_settings') == 'ignore_waterlogging')}, {yes('pool_aliases' in j)}, {first}, {variant}, {flt(j.get('large_probability', 0))}, {flt(j.get('cluster_probability', 0))}}},   // {n}")
        set_rows, entries = [], []
        methods = ("default", "legacy_type_1", "legacy_type_2", "legacy_type_3")
        nether, end = ({self.c.biomes.index(x) for x in v} for v in (("nether_wastes", "soul_sand_valley", "crimson_forest", "warped_forest", "basalt_deltas"),
                                                                    ("the_end", "end_highlands", "end_midlands", "small_end_islands", "end_barrens")))
        preferred = [0, 0]
        for n in sets:
            j = self.c.data("worldgen/structure_set", n)
            q, first, where = j["placement"], len(entries), set()
            for e in j["structures"]:
                entries.append(f"{{{names.index(bare(e['structure']))}, {e['weight']}}}")
                b = self.biome_bits(self.c.data("worldgen/structure", bare(e["structure"]))["biomes"])
                for i in range(len(self.c.biomes)):
                    if b[i >> 6] >> (i & 63) & 1:
                        where.add(1 if i in nether else 2 if i in end else 0)
            ring = bare(q["type"]) == "concentric_rings"
            if ring:
                assert (q["distance"], q["spread"], q["count"]) == (32, 3, 128)
                preferred = self.biome_bits(q["preferred_biomes"])
            zone = q.get("exclusion_zone")
            set_rows.append(f"        {{{yes(ring)}, {yes(q.get('spread_type') == 'triangular')}, {methods.index(q.get('frequency_reduction_method', 'default'))}, "
                            f"{sets.index(bare(zone['other_set'])) if zone else -1}, {zone['chunk_count'] if zone else 0}, {q.get('spacing', 0)}, {q.get('separation', 0)}, {q['salt']}, "
                            f"{flt(q.get('frequency', 1))}, {first}, {len(entries) - first}, {sum(1 << d for d in where)}}},   // {n}")
        table = lambda t, f, r: [f"MCCUDA_HD {t} {f}(int i) {{", f"    static constexpr {t} s[] = {{"] + r + ["    };", "    return s[i];", "}"]
        out = [f"constexpr int STRUCTURES = {len(names)}, STRUCTURE_SETS = {len(sets)}, POOL_EMPTY = {self.pool('empty')};"]
        out += table("StructureRule", "structure_rule", rows) + table("SetRule", "set_rule", set_rows) + table("SetEntry", "set_entry", ["        " + ", ".join(entries)]) + table("PortalSetup", "portal_setup", ["        " + ", ".join(setups)])
        out += [f"constexpr uint64_t STRONGHOLD_BIOMES[2] = {{0x{preferred[0]:x}ull, 0x{preferred[1]:x}ull}};"]
        out += ["inline const char* structure_name(int i) {", "    static const char* const s[] = {" + ", ".join(f'"{n}"' for n in names) + "};", "    return s[i];", "}"]
        # The names of trial chambers' spawners that stand for other pools, drawn once for each
        draws, cases = [], []
        for k, a in enumerate(self.c.data("worldgen/structure", "trial_chambers")["pool_aliases"]):
            if bare(a["type"]) == "random_group":
                draws.append(len(a["groups"]))
                alias: dict[str, list[int]] = {}
                for g in a["groups"]:
                    for d in g["data"]:
                        alias.setdefault(d["alias"], []).append(self.pool(d["target"]))
            else:
                draws.append(len(a["targets"]))
                alias = {a["alias"]: [self.pool(d["data"]) for d in a["targets"]]}
            assert all(d.get("weight", 1) == 1 for d in a.get("groups", a.get("targets")))
            cases += [f"    case {self.pool(n)}: {{ constexpr int16_t to[] = {{{', '.join(map(str, v))}}}; return to[pick[{k}]]; }}" for n, v in alias.items()]
        out += [f"constexpr int POOL_ALIAS_COUNT = {len(draws)};", f"MCCUDA_HD int pool_alias_draws(int i) {{ constexpr int n[] = {{{', '.join(map(str, draws))}}}; return n[i]; }}", "MCCUDA_HD int pool_alias(int pool, const int* pick) {", "    switch (pool) {"] + cases + ["    }", "    return pool;", "}"]
        known = [n for n in self.templates if n.split("/")[0] in ("igloo", "shipwreck", "underwater_ruin", "nether_fossils", "ruined_portal", "end_city", "woodland_mansion")]
        out += ["namespace Piece {  // those placed by code", "constexpr uint16_t " + ", ".join(f"{re.sub(r'[^a-z0-9]+', '_', n).upper()} = {self.template_id[n]}" for n in known) + ";", "}"]
        for name, frm, to in (("RUIN_COLD", "gravel", "suspicious_gravel"), ("RUIN_WARM", "sand", "suspicious_sand")):
            rule = {"input_predicate": {"predicate_type": "block_match", "block": frm}, "location_predicate": {"predicate_type": "always_true"}, "output_state": {"id": to}, "block_entity_modifier": {"type": "append_loot"}}
            out.append(f"constexpr int {name}_RULES = {self.processors([{'processor_type': 'capped', 'limit': 5, 'delegate': {'processor_type': 'rule', 'rules': [rule]}}])};")
        self.portals(out)
        return "\n".join(out)

    def portals(self, out: list[str]) -> None:
        """What changes a ruined portal, by how it stands: on the ocean floor, cold, or neither"""
        def swap(frm: str, to: str, chance: float | None = None) -> dict[str, Any]:
            test = {"predicate_type": "block_match", "block": frm} if chance is None else {"predicate_type": "random_block_match", "block": frm, "probability": chance}
            return {"input_predicate": test, "location_predicate": {"predicate_type": "always_true"}, "output_state": {"id": to}}
        ids = []
        for ocean in (False, True):
            for cold in (False, True):
                lava = swap("lava", "magma_block") if ocean else swap("lava", "netherrack") if cold else swap("lava", "magma_block", 0.2)
                rules = [swap("gold_block", "air", 0.3), lava] + ([] if cold else [swap("netherrack", "magma_block", 0.07)])
                ids.append(self.processors([{"processor_type": "rule", "rules": rules}]))
        guard = self.processors([{"processor_type": "protected_blocks", "value": "#minecraft:features_cannot_replace"}])
        out.append(f"constexpr int PORTAL_GUARD = {guard};", f"MCCUDA_HD int portal_rules(int ocean, int cold) {{ constexpr int id[] = {{{ids[0]}, {ids[1]}, {ids[2]}, {ids[3]}}}; return id[ocean * 2 + cold]; }}")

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

    def rules(self, order: list[str]) -> str:
        """Where buildings go, and the lists of processors as code, once everything that has one was compiled"""
        built = self.structures(order)
        word = lambda n: re.sub(r"\W+", "_", n).upper()
        rows = ["// Made by tools/compile_structures.py from the game's data: do not edit", "#pragma once", '#include "mccuda/templates.hpp"', '#include "mccuda/structure_kinds.hpp"', "", "namespace mccuda {", "",
                f"constexpr int TEMPLATES = {len(self.template_id)}, POOLS = {len(self.pool_id)};",
                "enum MarkKind : int { " + ", ".join(f"MARK_{word(m) or 'NONE'} = {i}" for m, i in self.marks.items()) + " };", "", built, "",
                "// A block of a piece about to be placed, as a list of processors changes it; false: not placed",
                "MCCUDA_HD_FN bool process_block(int list, const FeatureLevel& l, PieceBlock& b) {", "    switch (list) {"]
        rows += [f"    case {i}: {c}" for i, c in enumerate(self.list_code)] + ["    }", "    return true;", "}", ""]
        rows += ["// Then the changes that happen to so many blocks only: the k-th of the list, tried on one block; false: no such change",
                 "MCCUDA_HD_FN bool process_some(int list, int k, const FeatureLevel& l, PieceBlock& b, int& limit) {", "    switch (list) {"]
        rows += [f"    case {i}: {c} break;" for i, c in enumerate(self.capped) if c] + ["    }", "    return false;", "}", "", "} // namespace mccuda", ""]
        return "\n".join(rows)
