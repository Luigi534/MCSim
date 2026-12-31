"""Decorations of Minecraft 26.4.1 (placed features) -> include/mccuda/generated/feature_table.hpp: where each one goes and what it is, as code;
and generated/block_sets.hpp: which blocks belong together, and which rule each follows to stay where it is.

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

from compile_states import States

ROOT = Path(__file__).resolve().parent.parent
INCLUDE = ROOT / "include" / "mccuda"
OUT_HPP = INCLUDE / "generated" / "feature_table.hpp"
SETS_HPP = INCLUDE / "generated" / "block_sets.hpp"
DIMS = ("overworld", "the_nether", "the_end")
DATA = "data/minecraft/"
FACING = ("down", "up", "north", "south", "west", "east")
HAND_WRITTEN = ("features.hpp", "block_rules.hpp", "feature_kinds.hpp", "shape_rules.hpp", "trees.hpp", "templates.hpp", "structures.hpp")

# How a block of a class stays in place (the first class found going up counts), and the tag it asks for
SURVIVES: dict[str, tuple[str, str | None]] = {
    "DryVegetationBlock": ("ON_SET", "supports_dry_vegetation"), "WitherRoseBlock": ("ON_SET", "supports_wither_rose"), "CropBlock": ("ON_SET", "supports_crops"),
    "PitcherCropBlock": ("ON_SET", "supports_crops"), "TorchflowerCropBlock": ("ON_SET", "supports_crops"), "NetherWartBlock": ("ON_SET", "supports_nether_wart"),
    "NetherSproutsBlock": ("ON_SET", "supports_nether_sprouts"), "AzaleaBlock": ("ON_SET", "supports_azalea"), "BambooStalkBlock": ("ON_SET", "supports_bamboo"),
    "BambooSaplingBlock": ("ON_SET", "supports_bamboo"), "SoulFireBlock": ("ON_SET", "soul_fire_base_blocks"), "MushroomBlock": ("ON_CENTER", None), "BaseTorchBlock": ("ON_CENTER", None),
    "LeafLitterBlock": ("ON_STURDY", None), "BaseCoralPlantTypeBlock": ("ON_STURDY", None), "CarpetBlock": ("ON_ANYTHING", None), "MossyCarpetBlock": ("MOSS_CARPET", None),
    "TallSeagrassBlock": ("TALL_SEAGRASS", "cannot_support_seagrass"), "SeagrassBlock": ("SEAGRASS", "cannot_support_seagrass"), "SmallDripleafBlock": ("SMALL_DRIPLEAF", "supports_small_dripleaf"),
    "DoublePlantBlock": ("DOUBLE_PLANT", "supports_vegetation"), "CactusBlock": ("CACTUS", "supports_cactus"), "CactusFlowerBlock": ("CACTUS_FLOWER", "support_override_cactus_flower"),
    "SugarCaneBlock": ("SUGAR_CANE", "supports_sugar_cane"), "LilyPadBlock": ("LILY_PAD", "supports_lily_pad"), "KelpBlock": ("GROWS_UP", None), "KelpPlantBlock": ("GROWS_UP", None),
    "TwistingVinesBlock": ("GROWS_UP", None), "TwistingVinesPlantBlock": ("GROWS_UP", None), "WeepingVinesBlock": ("HANGS_DOWN", None), "WeepingVinesPlantBlock": ("HANGS_DOWN", None),
    "CaveVinesBlock": ("HANGS_DOWN", None), "CaveVinesPlantBlock": ("HANGS_DOWN", None), "FireBlock": ("FIRE", None), "AbstractCrystalClusterBlock": ("FROM_WALL", None),
    "BaseCoralWallFanBlock": ("FROM_WALL", None), "ShelfMushroomBlock": ("FROM_WALL", None), "WallTorchBlock": ("FROM_WALL", None), "LadderBlock": ("FROM_WALL", None),
    "SeaPickleBlock": ("SEA_PICKLE", None), "SporeBlossomBlock": ("SPORE_BLOSSOM", None), "BigDripleafBlock": ("BIG_DRIPLEAF", "supports_big_dripleaf"),
    "BigDripleafStemBlock": ("DRIPLEAF_STEM", "supports_big_dripleaf"), "HangingRootsBlock": ("UNDER_STURDY", None), "MangrovePropaguleBlock": ("PROPAGULE", "supports_mangrove_propagule"),
    "HangingMossBlock": ("HANGING_MOSS", None), "MultifaceBlock": ("MULTIFACE", None), "VineBlock": ("VINE", None), "SnowLayerBlock": ("SNOW", None), "SpeleothemBlock": ("SPELEOTHEM", None),
    "CocoaBlock": ("COCOA", "supports_cocoa"), "ChorusPlantBlock": ("CHORUS_PLANT", "supports_chorus_plant"), "ChorusFlowerBlock": ("CHORUS_FLOWER", "supports_chorus_flower"),
    "LanternBlock": ("LANTERN", None), "DoorBlock": ("DOOR", None), "BellBlock": ("BELL", None), "FaceAttachedHorizontalDirectionalBlock": ("ATTACHED", None),
    "StandingSignBlock": ("OVER_SOLID", None), "BannerBlock": ("OVER_SOLID", None), "CakeBlock": ("OVER_SOLID", None), "CandleCakeBlock": ("OVER_SOLID", None),
    "WallSignBlock": ("BESIDE_SOLID", None), "WallBannerBlock": ("BESIDE_SOLID", None), "CeilingHangingSignBlock": ("UNDER_CENTER", None), "CandleBlock": ("ON_CENTER", None),
    "BasePressurePlateBlock": ("PLATE", None), "BaseRailBlock": ("ON_RIGID", None), "DiodeBlock": ("ON_RIGID", None), "TripWireHookBlock": ("FROM_WALL", None),
    "RedstoneWallTorchBlock": ("FROM_WALL", None), "RedstoneWireBlock": ("WIRE", None), "PistonHeadBlock": ("PISTON_HEAD", None), "VegetationBlock": ("ON_SET", "supports_vegetation"),
}
BY_NAME = {n: ("ON_SET", "supports_" + n) for n in ("crimson_fungus", "warped_fungus", "crimson_roots", "warped_roots", "melon_stem", "pumpkin_stem")}
BY_NAME |= {"attached_" + n: ("ON_SET", "supports_" + n) for n in ("melon_stem", "pumpkin_stem")}
FAMILIES = (("kelp", "kelp_plant"), ("twisting_vines", "twisting_vines_plant"), ("weeping_vines", "weeping_vines_plant"), ("cave_vines", "cave_vines_plant"))

# What a block of a class becomes when a neighbour changes (shape_rules.hpp); a class with no rule stays as it is
SHAPES: dict[str, str] = {
    "TallSeagrassBlock": "DOUBLE_PLANT", "DoublePlantBlock": "DOUBLE_PLANT", "VegetationBlock": "ALIVE", "CarpetBlock": "ALIVE", "SnowLayerBlock": "ALIVE", "FrogspawnBlock": "ALIVE",
    "SoulFireBlock": "ALIVE", "BaseCoralPlantTypeBlock": "FROM_BELOW", "BasePressurePlateBlock": "FROM_BELOW", "BaseTorchBlock": "FROM_BELOW", "CakeBlock": "FROM_BELOW",
    "CandleCakeBlock": "FROM_BELOW", "FlowerPotBlock": "FROM_BELOW", "BannerBlock": "FROM_BELOW", "StandingSignBlock": "FROM_BELOW", "DiodeBlock": "FROM_BELOW",
    "AbstractCrystalClusterBlock": "FROM_BACK", "BaseCoralWallFanBlock": "FROM_BACK", "WallTorchBlock": "FROM_BACK", "RedstoneWallTorchBlock": "FROM_BACK", "LadderBlock": "FROM_BACK",
    "ShelfMushroomBlock": "FROM_BACK", "WallBannerBlock": "FROM_BACK", "WallSignBlock": "FROM_BACK", "TripWireHookBlock": "FROM_BACK", "CocoaBlock": "FROM_FRONT",
    "HangingRootsBlock": "FROM_ABOVE", "SporeBlossomBlock": "FROM_ABOVE", "CeilingHangingSignBlock": "FROM_ABOVE", "BambooSaplingBlock": "BAMBOO_SAPLING", "BambooStalkBlock": "BAMBOO",
    "BigDripleafBlock": "BIG_DRIPLEAF", "ChorusPlantBlock": "CHORUS_PLANT", "GrowingPlantBodyBlock": "GROWING_BODY", "GrowingPlantHeadBlock": "GROWING_HEAD", "HangingMossBlock": "HANGING_MOSS",
    "HugeMushroomBlock": "HUGE_MUSHROOM", "LanternBlock": "LANTERN", "MossyCarpetBlock": "MOSS_CARPET", "MultifaceBlock": "MULTIFACE", "SnowyBlock": "SNOWY", "SpeleothemBlock": "SPELEOTHEM",
    "VineBlock": "VINE", "FireBlock": "FIRE", "AbstractBedBlock": "BED", "AttachedStemBlock": "ATTACHED_STEM", "BellBlock": "BELL", "CampfireBlock": "CAMPFIRE", "CopperChestBlock": "COPPER_CHEST",
    "ChestBlock": "CHEST", "DoorBlock": "DOOR", "FenceBlock": "FENCE", "FenceGateBlock": "GATE", "IronBarsBlock": "BARS", "NoteBlock": "NOTE", "PitcherCropBlock": "PITCHER_CROP",
    "PotentSulfurBlock": "POTENT_SULFUR", "RedstoneWireBlock": "WIRE", "StairBlock": "STAIRS", "TripWireBlock": "TRIPWIRE", "WallBlock": "WALL",
    "FaceAttachedHorizontalDirectionalBlock": "ATTACHED", "PistonHeadBlock": "FROM_BACK", "ConcretePowderBlock": "CONCRETE_POWDER",
}


def bare(n: str) -> str:
    return n.removeprefix("minecraft:")


def flt(v: float) -> str:
    return repr(float(v)) + "f"


def yes(v: bool) -> str:
    return "true" if v else "false"


class NotYet(Exception):
    pass


class FeatureCompiler:
    def __init__(self, jar: str, biomes: list[str], states: States) -> None:
        self.zf = zipfile.ZipFile(jar)
        self.biomes = [bare(b) for b in biomes]
        self.states = states
        self.blocks = states.ids
        self.sets: dict[tuple[int, ...], int] = {}
        self.ores: dict[str, int] = {}
        self.numbers: dict[str, int] = {}
        self.tests: dict[str, int] = {}
        self.providers: dict[str, int] = {}
        self.noises: dict[tuple, int] = {}
        self.functions: dict[str, tuple[int, str, str]] = {}      # features and places, by what they are
        self.names = 0

    def data(self, kind: str, name: str) -> Any:
        return json.loads(self.zf.read(f"{DATA}{kind}/{bare(name)}.json"))

    # ------------------------------------------------------------------------------------------------ blocks

    def tag(self, name: str) -> list[int]:
        """In the order of the game's data, which is the one a random block of a tag is drawn from"""
        out: dict[int, None] = {}
        for v in self.data("tags/block", name)["values"]:
            v = v if isinstance(v, str) else v["id"]
            out |= dict.fromkeys(self.tag(v[1:]) if v.startswith("#") else [self.blocks[bare(v)]])
        return list(out)

    def block_list(self, b: Any) -> list[int]:
        if isinstance(b, list):
            return list(dict.fromkeys(i for x in b for i in self.block_list(x)))
        return self.tag(b[1:]) if b.startswith("#") else [self.blocks[bare(b)]]

    def set_id(self, ids) -> int:
        return self.sets.setdefault(tuple(sorted(ids)), len(self.sets))

    def is_in(self, ids, block: str) -> str:
        """Code that says whether a block is one of some"""
        ids = list(ids)
        return f"{block} == {ids[0]}" if len(ids) == 1 else f"block_in({self.set_id(ids)}, {block})"

    def array(self, states: list[Any]) -> str:
        return "static constexpr uint16_t s[] = {" + ", ".join(str(self.states.of(s)) for s in states) + "};"

    # ------------------------------------------------------------------------------------------------ numbers

    def anchor(self, a: dict[str, int]) -> str:
        (kind, v), = a.items()
        return {"absolute": f"{v}", "above_bottom": f"(l.low + {v})", "below_top": f"(l.low + l.height - 1 - {v})", "relative_to_sea_level": f"(l.sea + {v})"}[kind]

    def integer(self, n: Any) -> str:
        """An IntProvider, as an expression that draws from r"""
        if isinstance(n, int):
            return str(n)
        t = bare(n.get("type", "uniform"))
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
        if t == "clamped_normal":
            return f"static_cast<int>(clamped_normal(r, {flt(n['mean'])}, {flt(n['deviation'])}, {flt(n['min_inclusive'])}, {flt(n['max_inclusive'])}))"
        if t == "weighted_list":
            total, code, at = sum(e["weight"] for e in n["distribution"]), "", 0
            for e in n["distribution"][:-1]:
                at += e["weight"]
                code += f"w < {at} ? {self.integer(e['data'])} : "
            return f"([&]() -> int {{ int w = r.next_int({total}); return {code}{self.integer(n['distribution'][-1]['data'])}; }}())"
        raise NotYet("number " + t)

    def number(self, n: Any) -> int:
        """The same as a number to hand over: itself, or a case of number_case"""
        code = self.integer(n)
        if re.fullmatch(r"-?\d+", code):
            assert int(code) > -1000
            return int(code)
        return -1000 - self.numbers.setdefault(code, len(self.numbers))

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

    def floats(self, n: Any) -> tuple[str, str]:
        """A FloatProvider that is uniform, as its two ends"""
        if isinstance(n, (int, float)):
            return flt(n), flt(n)
        if bare(n["type"]) != "uniform":
            raise NotYet("float " + n["type"])
        return flt(n["min_inclusive"]), flt(n["max_exclusive"])

    # ------------------------------------------------------------------------------------------------ conditions

    def condition(self, n: Any) -> str:
        """A BlockPredicate at p"""
        t = bare(n["type"])
        x, y, z = n.get("offset", (0, 0, 0))
        p = f"off(p, {x}, {y}, {z})" if (x, y, z) != (0, 0, 0) else "p"
        if t in ("true", "unobstructed"):
            return "true"
        if t == "not":
            return f"!({self.condition(n['predicate'])})"
        if t in ("all_of", "any_of"):
            return "(" + (" && " if t == "all_of" else " || ").join(self.condition(c) for c in n["predicates"]) + ")"
        if t == "matching_blocks":
            return self.is_in(self.block_list(n["blocks"]), f"l.block({p})")
        if t == "matching_block_tag":
            return self.is_in(self.tag(n["tag"]), f"l.block({p})")
        if t == "matching_fluids":
            which = {"water": f"l.is({p}, IS_WATER)", "lava": f"l.is({p}, IS_LAVA)", "empty": f"fluid_of(l.at({p})) == 0"}
            return which[bare(n["fluids"])]
        if t == "has_sturdy_face":
            return f"sturdy(l, {p}, {FACING.index(n['direction'])})"
        if t == "solid":
            return f"l.is({p}, IS_SOLID)"
        if t == "replaceable":
            return f"l.is({p}, IS_REPLACEABLE)"
        if t == "would_survive":
            return f"can_survive(l, {self.states.of(n['state'])}, {p})"
        if t == "inside_world_bounds":
            return f"!l.outside({p}.y)"
        if t == "below_heightmap":
            return f"{p}.y < l.top({n['heightmap']}, {p}.x, {p}.z)"
        if t == "height_range":
            return f"({p}.y >= {self.anchor(n['min_inclusive'])} && {p}.y <= {self.anchor(n['max_inclusive'])})"
        if t == "volume_match":
            (x0, y0, z0), (x1, y1, z1) = n["min"], n["max"]
            return (f"([&]() {{ Pos o = {p}; for (int x = {x0}; x <= {x1}; x++) for (int z = {z0}; z <= {z1}; z++) for (int y = {y0}; y <= {y1}; y++) {{ "
                    f"Pos p = off(o, x, y, z); if (!({self.condition(n['match'])})) return false; }} return true; }}())")
        raise NotYet("condition " + t)

    def test(self, n: Any) -> int:
        return self.tests.setdefault(self.condition(n), len(self.tests))

    def test_or_any(self, n: Any) -> int:
        return -1 if n is None or bare(n["type"]) == "true" else self.test(n)

    # ------------------------------------------------------------------------------------------------ block states

    def noise(self, n: dict[str, Any], seed: int) -> str:
        assert set(n) == {"base_octave", "base_amplitude"}, n
        return f"l.work->noises[{1 + self.noises.setdefault((seed, n['base_octave'], n['base_amplitude']), len(self.noises))}]"

    def provider(self, n: Any) -> int:
        """A BlockStateProvider: the state itself, or a case of provide_case. A name is one of the game's, or a block"""
        if isinstance(n, str):
            if f"{DATA}worldgen/block_state_provider/{bare(n)}.json" not in self.zf.namelist():
                return self.states.of(n)
            n = self.data("worldgen/block_state_provider", n)
        if "id" in n:
            return self.states.of(n)
        t = bare(n["type"])
        if t == "weighted":
            total, code, at = sum(e["weight"] for e in n["entries"]), "", 0
            if len({e["weight"] for e in n["entries"]}) == 1:
                w = n["entries"][0]["weight"]
                code = self.array([e["data"] for e in n["entries"]]) + f" return s[r.next_int({total}){f' / {w}' if w > 1 else ''}];"
            else:
                code = f"int w = r.next_int({total}); "
                for e in n["entries"]:
                    at += e["weight"]
                    code += f"if (w < {at}) return {self.states.of(e['data'])}; " if at < total else f"return {self.states.of(e['data'])};"
        elif t == "random_block":
            ids = self.block_list(n["blocks"])
            code = f"static constexpr uint16_t b[] = {{{', '.join(map(str, ids))}}}; return block_state(b[r.next_int({len(ids)})]);"
        elif t == "rotated":
            d = FACING.index(n["direction"]) if "direction" in n else "r.direction()"
            code = f"int d = {d}; return state_turned(provide({self.provider(n['state'])}, l, r, p), d);"
        elif t == "randomized_int":
            q = "P_" + n["property"].upper()
            code = f"int s = maybe({self.provider(n['source'])}, l, r, p); if (s != NO_STATE && state_has(s, {q})) s = state_with(s, {q}, number({self.number(n['values'])}, r)); return s;"
        elif t == "rule_based":
            code = "".join(f"if ({self.condition(e['if_true'])}) return maybe({self.provider(e['then'])}, l, r, p); " for e in n["rules"])
            code += f"return maybe({self.provider(n['fallback'])}, l, r, p);" if "fallback" in n else "return NO_STATE;"
        elif t == "noise":
            code = f"{self.array(n['states'])} return random_state(s, {len(n['states'])}, noise_at({self.noise(n['noise'], n['seed'])}, p, {flt(n['scale'])}));"
        elif t == "noise_threshold":
            code = (f"if (noise_at({self.noise(n['noise'], n['seed'])}, p, {flt(n['scale'])}) < {flt(n['threshold'])}) {{ {self.array(n['low_states'])} return s[r.next_int({len(n['low_states'])})]; }} "
                    f"if (r.next_float() < {flt(n['high_chance'])}) {{ {self.array(n['high_states'])} return s[r.next_int({len(n['high_states'])})]; }} return {self.states.of(n['default_state'])};")
        elif t == "dual_noise":
            low, high = n["variety"]
            slow, fast = self.noise(n["slow_noise"], n["seed"]), self.noise(n["noise"], n["seed"])
            code = (f"{self.array(n['states'])} int kinds = static_cast<int>(clamped_map(slow_noise_at({slow}, p, {flt(n['slow_scale'])}), -1.0, 1.0, {low}, {high + 1})); "
                    f"uint16_t some[{high + 1}]; for (int i = 0; i < kinds; i++) some[i] = static_cast<uint16_t>(random_state(s, {len(n['states'])}, slow_noise_at({slow}, off(p, i * 54545, 0, i * 34234), {flt(n['slow_scale'])}))); "
                    f"return random_state(some, kinds, noise_at({fast}, p, {flt(n['scale'])}));")
        else:
            raise NotYet("provider " + t)
        return -2 - self.providers.setdefault(code, len(self.providers))

    # ------------------------------------------------------------------------------------------------ features

    def rule(self, n: Any) -> str:
        t = bare(n["predicate_type"])
        if t == "always_true":
            return "true"
        if t == "tag_match":
            return self.is_in(self.tag(n["tag"]), "b")
        if t == "block_match":
            return self.is_in([self.blocks[bare(n["block"])]], "b")
        if t == "height_match":
            return f"(y >= {n['min_inclusive']} && y <= {n['max_inclusive']})"
        if t in ("all_of", "any_of"):
            return "(" + (" && " if t == "all_of" else " || ").join(self.rule(x) for x in n["rules"]) + ")"
        raise NotYet("rule " + t)

    def function(self, key: Any, name: str, make) -> str:
        """A piece of code as a function of its own, once for all who use it"""
        key = json.dumps(key, sort_keys=True)
        if key not in self.functions:
            code = make()
            self.functions[key] = (len(self.functions), name, code)
        return f"part_{self.functions[key][0]}"

    def feature(self, n: Any, name: str = "") -> str:
        """The function that puts a feature at p, and is true if it says it did"""
        if isinstance(n, str):
            name, n = bare(n), self.data("worldgen/feature", n)
        return self.function(n, name or bare(n["type"]), lambda: self.feature_code(n))

    def feature_code(self, n: dict[str, Any]) -> str:
        t = bare(n["type"])
        block, number, state, test = lambda b: self.blocks[bare(b)], self.number, self.provider, self.test
        one_of = lambda b: self.set_id(self.block_list(b))
        side = lambda k, d: FACING.index(n.get(k, d))
        call = lambda f: f"{self.placed(f)}(l, r, f, p)"
        if t == "no_op":
            return "return true;"
        if t in ("ore", "scattered_ore"):
            code = "".join(f" if ({self.rule(e['target'])}) return {self.states.of(e['state'])};" for e in n["targets"])
            i = self.ores.setdefault(code, len(self.ores))
            return f"return place_{t}(l, r, p, {i}, {n['size']}, {flt(n['discard_chance_on_air_exposure'])});"
        if t == "sequence":
            return "".join(f"if (!{call(f)}) return false; " for f in n["features"]) + "return true;"
        if t == "overlay":
            return "bool any = false; " + "".join(f"any |= {call(f)}; " for f in n["features"]) + "return any;"
        if t == "weighted_random_selector":
            total, at = sum(e["weight"] for e in n["features"]), 0
            code = f"int w = r.next_int({total}); "
            for e in n["features"]:
                at += e["weight"]
                code += (f"if (w < {at}) " if at < total else "") + f"return {call(e['data'])}; "
            return code
        if t == "random_selector":
            return "".join(f"if (r.next_float() < {flt(e['chance'])}) return {call(e['feature'])}; " for e in n["features"]) + f"return {call(n['default'])};"
        if t == "random_boolean_selector":
            return f"return r.next_boolean() ? {call(n['feature_true'])} : {call(n['feature_false'])};"
        if t == "simple_random_selector":
            fs = n["features"]
            fs = self.data("tags/worldgen/placed_feature", fs[1:])["values"] if isinstance(fs, str) else fs
            return f"switch (r.next_int({len(fs)})) {{ " + "".join(f"case {i}: return {call(f)}; " for i, f in enumerate(fs)) + "} return false;"
        if t == "simple_block":
            return f"return place_simple_block(l, r, p, {state(n['to_place'])});"
        if t == "block_column":
            layers = ", ".join(f"{{number({number(e['height'])}, r), {state(e['provider'])}}}" for e in n["layers"])
            return (f"ColumnLayer c[] = {{{layers}}}; return place_block_column(l, r, p, c, {len(n['layers'])}, {side('direction', 'up')}, "
                    f"{test(n['allowed_placement'])}, {yes(n['prioritize_tip'])});")
        if t == "spring_feature":
            return f"return place_spring_feature(l, p, {state(n['state'])}, {yes(n.get('requires_block_below', True))}, {n.get('rock_count', 4)}, {n.get('hole_count', 1)}, {one_of(n['valid_blocks'])});"
        if t == "disk":
            return f"int radius = number({number(n['radius'])}, r); return place_disk(l, r, p, {state(n['state_provider'])}, {test(n['target'])}, radius, {n['half_height']});"
        if t == "block_pile":
            return f"return place_block_pile(l, r, p, {state(n['state_provider'])});"
        if t in ("vines", "freeze_top_layer", "end_gateway", "end_platform"):
            return f"return place_{t}(l, p);"
        if t in ("monster_room", "blue_ice", "end_island", "chorus_plant", "end_spike"):
            return f"return place_{t}(l, r, p);"
        if t == "multiface_growth":
            return (f"return place_multiface_growth(l, r, p, {block(n.get('block', 'glow_lichen'))}, {n.get('search_range', 10)}, {yes(n.get('can_place_on_floor', False))}, "
                    f"{yes(n.get('can_place_on_ceiling', False))}, {yes(n.get('can_place_on_wall', False))}, {flt(n.get('chance_of_spreading', 0.5))}, {one_of(n['can_be_placed_on'])});")
        if t == "sculk_patch":
            return f"return place_sculk_patch(l, r, p, {n['charge_count']}, {n['amount_per_charge']}, {n['spread_attempts']}, {n['growth_rounds']}, {n['spread_rounds']});"
        if t in ("vegetation_patch", "waterlogged_vegetation_patch"):
            return (f"return place_vegetation_patch(l, r, p, VegetationPatch{{{one_of(n['replaceable'])}, {state(n['ground_state'])}, {yes(n['surface'] == 'ceiling')}, {number(n['depth'])}, "
                    f"{flt(n['extra_bottom_block_chance'])}, {n['vertical_range']}, {flt(n['vegetation_chance'])}, {number(n['xz_radius'])}, {flt(n['extra_edge_column_chance'])}, {yes(t[0] == 'w')}}}, "
                    f"[&](Pos p) {{ return {call(n['vegetation_feature'])}; }});")
        if t == "root_system":
            return (f"return place_root_system(l, r, p, RootSystem{{{n['required_vertical_space_for_tree']}, {n['level_test_distance']}, {n['max_level_deviation']}, {n['root_radius']}, {one_of(n['root_replaceable'])}, "
                    f"{state(n['root_state_provider'])}, {n['root_placement_attempts']}, {n['root_column_max_height']}, {n['hanging_root_radius']}, {n['hanging_roots_vertical_span']}, "
                    f"{state(n['hanging_root_state_provider'])}, {n['hanging_root_placement_attempts']}, {n['allowed_vertical_water_for_tree']}, {test(n['allowed_tree_position'])}}}, "
                    f"[&](Pos p) {{ return {call(n['feature'])}; }});")
        if t == "single_block_pillar":
            cap = f"{call(n['cap_feature'])};" if "cap_feature" in n else ""
            return (f"return place_single_block_pillar(l, r, p, {state(n['block'])}, {self.test(n['can_replace']) if 'can_replace' in n else self.test({'type': 'true'})}, {side('direction', 'down')}, "
                    f"{flt(n.get('chance_to_continue', 1.0))}, [&](Pos p) {{ {cap} }});")
        if t == "projected_random_patchy_square":
            return f"return place_projected_random_patchy_square(l, r, p, {state(n['block'])}, {test(n['project_through'])}, {n['size']}, {n['max_projection_height']});"
        if t == "random_neighbor_spread":
            draw = lambda k: f"[&]() {{ return {self.integer(n[k])}; }}"
            return (f"return place_random_neighbor_spread(l, r, p, {state(n['block'])}, {one_of(n['accepted_neighbors'])}, {test(n['can_replace'])}, "
                    f"{draw('attempts')}, {draw('xz_offset')}, {draw('y_offset')});")
        if t == "bamboo":
            return f"return place_bamboo(l, r, p, {flt(n['probability'])});"
        if t == "lake":
            return (f"return place_lake(l, r, p, {state(n['fluid'])}, {state(n['barrier'])}, {test(n['can_place_feature'])}, {test(n['can_replace_with_air_or_fluid'])}, "
                    f"{test(n['can_replace_with_barrier'])});")
        if t == "spike":
            return f"return place_spike(l, r, p, {state(n['state'])}, {test(n['can_place_on'])}, {test(n['can_replace'])});"
        if t == "block_blob":
            return f"return place_block_blob(l, r, p, {state(n['state'])}, {test(n['can_place_on'])});"
        if t == "netherrack_replace_blobs":
            return f"return place_netherrack_replace_blobs(l, r, p, {block(n['target'])}, {state(n['state'])}, {number(n['radius'])});"
        if t == "delta_feature":
            return f"return place_delta_feature(l, r, p, {state(n['contents'])}, {state(n['rim'])}, {number(n['size'])}, {number(n['rim_size'])});"
        if t == "stepped_column_cluster":
            return (f"return place_stepped_column_cluster(l, r, p, Columns{{{state(n['block'])}, {test(n['continue_through'])}, {test(n['can_replace'])}, {one_of(n['cannot_place_on'])}, "
                    f"{number(n['cluster_reach'])}, {number(n['column_count'])}, {number(n['column_reach'])}, {number(n['height'])}}});")
        if t == "underwater_magma":
            return f"return place_underwater_magma(l, r, p, {n['floor_search_range']}, {n['placement_radius_around_floor']}, {flt(n['placement_probability_per_valid_position'])});"
        if t == "iceberg":
            return f"return place_iceberg(l, r, p, {state(n['state'])});"
        if t == "geode":
            b, c, y = n["blocks"], n["crack"], n["layers"]
            wall = n.get("outer_wall_distance", {"type": "uniform", "min_inclusive": 4, "max_inclusive": 5})
            return (self.array(b["inner_placements"]) + f" return place_geode(l, r, p, Geode{{{state(b['filling_provider'])}, {state(b['inner_layer_provider'])}, {state(b['alternate_inner_layer_provider'])}, "
                    f"{state(b['middle_layer_provider'])}, {state(b['outer_layer_provider'])}, {one_of(b['cannot_replace'])}, {one_of(b['invalid_blocks'])}, "
                    f"{y.get('filling', 1.7)}, {y.get('inner_layer', 2.2)}, {y.get('middle_layer', 3.2)}, {y.get('outer_layer', 4.2)}, {c.get('generate_crack_chance', 1.0)}, {c.get('base_crack_size', 2.0)}, "
                    f"{c.get('crack_point_offset', 2)}, {n.get('use_potential_placements_chance', 0.35)}, {n.get('use_alternate_layer0_chance', 0.0)}, {yes(n.get('placements_require_layer0_alternate', True))}, "
                    f"{number(wall)}, {wall['max_inclusive']}, {number(n.get('distribution_points', {'type': 'uniform', 'min_inclusive': 3, 'max_inclusive': 4}))}, "
                    f"{number(n.get('point_offset', {'type': 'uniform', 'min_inclusive': 1, 'max_inclusive': 2}))}, {n.get('min_gen_offset', -16)}, {n.get('max_gen_offset', 16)}, "
                    f"{n.get('noise_multiplier', 0.05)}, {n['invalid_blocks_threshold']}, s, {len(b['inner_placements'])}}});")
        if t == "speleothem":
            return (f"return place_speleothem(l, r, p, {block(n['base_block'])}, {block(n['pointed_block'])}, {one_of(n['replaceable_blocks'])}, {flt(n.get('chance_of_taller_generation', 0.2))}, "
                    f"{flt(n.get('chance_of_directional_spread', 0.7))}, {flt(n.get('chance_of_spread_radius2', 0.5))}, {flt(n.get('chance_of_spread_radius3', 0.5))});")
        if t == "speleothem_cluster":
            w, o = n["wetness"], n.get("placement_options", {})
            low, high = self.floats(n["density"])
            if isinstance(w, (int, float)):
                w = {"mean": 0, "deviation": 0, "min": w, "max": w}
            return (f"return place_speleothem_cluster(l, r, p, SpeleothemCluster{{{block(n['base_block'])}, {block(n['pointed_block'])}, {one_of(n['replaceable_blocks'])}, {n['floor_to_ceiling_search_range']}, "
                    f"{number(n['height'])}, {number(n['radius'])}, {n['max_stalagmite_stalactite_height_diff']}, {n['height_deviation']}, {number(n['speleothem_block_layer_thickness'])}, {low}, {high}, "
                    f"{flt(w['mean'])}, {flt(w['deviation'])}, {flt(w['min'])}, {flt(w['max'])}, {flt(n['chance_of_speleothem_at_max_distance_from_center'])}, {n['max_distance_from_edge_affecting_chance_of_speleothem']}, "
                    f"{n['max_distance_from_center_affecting_height_bias']}, {['floor_and_ceiling', 'floor_only', 'ceiling_only'].index(o.get('placement_mode', 'floor_and_ceiling'))}, "
                    f"{yes(o.get('base_block_transformer') == 'set_attached')}, {yes(o.get('allow_water_placement', True))}}});")
        if t == "large_speleothem":
            c = n["column_radius"]                  # only its two ends count
            pairs = ", ".join(", ".join(self.floats(n[k])) for k in ("stalactite_bluntness", "stalagmite_bluntness", "wind_speed"))
            return (f"return place_large_speleothem(l, r, p, LargeSpeleothem{{{block(n['base_block'])}, {one_of(n['replaceable_blocks'])}, {n.get('floor_to_ceiling_search_range', 30)}, "
                    f"{c['min_inclusive']}, {c['max_inclusive']}, {', '.join(self.floats(n['height_scale']))}, {flt(n['max_column_radius_to_cave_height_ratio'])}, {pairs}, "
                    f"{n['min_radius_for_wind']}, {flt(n['min_bluntness_for_wind'])}}});")
        if t in ("coral_tree", "coral_claw"):
            return f"return place_{t}(r, p, [&](Pos p) {{ return {call(n['feature'])}; }});"
        if t == "tree":
            dress = "".join(self.decorator(d) for d in n.get("decorators", []))
            return f"static constexpr TreeShape c{{{self.tree_shape(n)}}}; return place_tree(l, r, p, c, [&](TreeDecorator& t) {{ {dress}}});"
        if t == "fallen_tree":
            stump, log = ("".join(self.decorator(d) for d in n.get(k, [])) for k in ("stump_decorators", "log_decorators"))
            return f"return place_fallen_tree(l, r, p, {state(n['trunk_provider'])}, {number(n['log_length'])}, [&](TreeDecorator& t) {{ {stump}}}, [&](TreeDecorator& t) {{ {log}}});"
        if t in ("huge_brown_mushroom", "huge_red_mushroom"):
            return f"return place_huge_mushroom(l, r, p, {state(n['cap_provider'])}, {state(n['stem_provider'])}, {n.get('foliage_radius', 2)}, {test(n['can_place_on'])}, {yes('red' in t)});"
        if t == "huge_fungus":
            assert not n.get("planted", False)
            depth = self.data("worldgen/noise_settings", "nether")["noise"]["height"]
            return (f"return place_huge_fungus(l, r, p, {block(n['valid_base_block'])}, {self.states.of(n['stem_state'])}, {self.states.of(n['hat_state'])}, {self.states.of(n['decor_state'])}, "
                    f"{test(n['replaceable_blocks'])}, {depth});")
        if t == "crevasse":
            return (f"return place_crevasse(l, r, p, Crevasse{{{n['max_width']}, {n['max_length']}, {n['min_footprint']}, {n['cursor_surface_search_range']}, {n['column_surface_search_range']}, "
                    f"{flt(n['twistiness'])}, {flt(n['tapering'])}, {flt(n['turn_factor'])}, {number(n['carve_depth'])}, {number(n['fill_depth'])}, {state(n['surface_block'])}, {state(n['fill_block'])}, "
                    f"{test(n['carvable_blocks'])}, {test(n['acceptable_barrier'])}}});")
        if t == "template":
            e, s = n["templates"], self.structures
            total, at, code = sum(x["weight"] for x in e), 0, ""
            rules = s.processors(n["processors"]) if "processors" in n else -1
            for x in e:
                at += x["weight"]
                turns = [("none", "clockwise_90", "180", "counterclockwise_90").index(q) for q in x["data"].get("rotations", ("none", "clockwise_90", "180", "counterclockwise_90"))]
                turn = f"r.next_int({len(turns)})" if turns == list(range(len(turns))) else "(" + "".join(f"k == {i} ? {q} : " for i, q in enumerate(turns)) + "0)"
                draw = "" if turn[0] == "r" else f"int k = r.next_int({len(turns)}); "
                code += (f"if (w < {at}) " if at < total else "") + f"{{ {draw}return place_template(l, r, p, {s.template_id[bare(x['data']['id'])]}, {turn}, {rules}); }} "
            return f"int w = r.next_int({total}); " + code
        if t == "fossil":
            s = self.structures
            rows = ["{" + ", ".join(str(s.template_id[bare(x)]) for x in n[k]) + "}" for k in ("fossil_structures", "overlay_structures")]
            return (f"static constexpr uint16_t a[] = {rows[0]}, b[] = {rows[1]}; return place_fossil(l, r, p, a, b, {len(n['fossil_structures'])}, {s.processors(n['fossil_processors'])}, "
                    f"{s.processors(n['overlay_processors'])}, {n['max_empty_corners_allowed']});")
        raise NotYet(t)

    # ------------------------------------------------------------------------------------------------ trees

    def tree_shape(self, n: dict[str, Any]) -> str:
        """The initialiser of a TreeShape (trees.hpp)"""
        number, state = self.number, self.provider
        k, f, z = n["trunk_placer"], n["foliage_placer"], n["minimum_size"]
        kind = bare(k["type"]).removesuffix("_trunk_placer")
        asks = {"straight": ("trunk_width",), "bending": ("min_height_for_leaves", "bend_length"), "cherry": ("branch_count", "branch_horizontal_length", "branch_start_offset_from_top", "second", "branch_end_offset_from_top"),
                "poplar": ("trunk_height_above_branches", "branch_amount"), "upwards_branching": ("extra_branch_steps", "extra_branch_length")}
        values = {"trunk_width": 1, "min_height_for_leaves": 1, **k}
        if kind == "cherry":
            top = k["branch_start_offset_from_top"]
            values["second"] = {"type": "uniform", "min_inclusive": top["min_inclusive"], "max_inclusive": top["max_inclusive"] - 1}
        numbers = ", ".join(str(number(values[a])) for a in asks.get(kind, ())) or "0"
        through = self.set_id(self.block_list(k["can_grow_through"])) if "can_grow_through" in k else -1
        trunk = f"{{TRUNK_{kind.upper()}, {k['base_height']}, {k['height_rand_a']}, {k['height_rand_b']}, {{{numbers}}}, {flt(k.get('place_branch_per_log_probability', 0))}, {through}}}"
        leaf = bare(f["type"]).removesuffix("_foliage_placer")
        height = {"acacia": 0, "dark_oak": 4}.get(leaf)
        height = next(f[a] for a in ("height", "crown_height", "foliage_height", "trunk_height") if a in f) if height is None else height
        chances = ("side_hole_chance",) if leaf == "poplar" else ("wide_bottom_layer_hole_chance", "corner_hole_chance", "hanging_leaves_chance", "hanging_leaves_extension_chance") if leaf == "cherry" else ()
        foliage = (f"{{FOLIAGE_{leaf.upper()}, {number(f['radius'])}, {number(f['offset'])}, {number(height)}, {f.get('leaf_placement_attempts', 0)}, "
                   f"{{{', '.join(flt(f[a]) for a in chances) or '0.0f'}}}}}")
        clipped = z.get("min_clipped_height", -1)
        if bare(z["type"]) == "two_layers_feature_size":
            size = f"{{{z.get('limit', 1)}, 0, {z.get('lower_size', 0)}, {z.get('upper_size', 1)}, {z.get('upper_size', 1)}, {clipped}}}"
        else:
            size = f"{{{z.get('limit', 1)}, {z.get('upper_limit', 1)}, {z.get('lower_size', 0)}, {z.get('middle_size', 1)}, {z.get('upper_size', 1)}, {clipped}}}"
        roots = "false, {}"
        if "root_placer" in n:
            p = n["root_placer"]
            m, a, one_of = p["mangrove_root_placement"], p.get("above_root_placement"), lambda b: self.set_id(self.block_list(b))
            on_top = f"{state(a['above_root_provider'])}, {flt(a['above_root_placement_chance'])}" if a else "NO_STATE, 0.0f"
            roots = (f"true, {{{number(p['trunk_offset_y'])}, {state(p['root_provider'])}, {on_top}, {one_of(m['can_grow_through'])}, {one_of(m['muddy_roots_in'])}, {state(m['muddy_roots_provider'])}, "
                     f"{m['max_root_width']}, {m['max_root_length']}, {flt(m['random_skew_chance'])}}}")
        return (f"{state(n['trunk_provider'])}, {state(n['foliage_provider'])}, {state(n.get('below_trunk_provider', 'soil_beneath_tree'))}, {trunk}, {foliage}, {size}, "
                f"{yes(n.get('ignore_vines', False))}, {roots}")

    def decorator(self, d: dict[str, Any]) -> str:
        """What a tree is dressed with, as a call to TreeDecorator t"""
        t, state = bare(d["type"]), self.provider
        ways = "static constexpr int d[] = {" + ", ".join(str(FACING.index(x)) for x in d.get("directions", [])) + "}; "
        if t in ("beehive", "cocoa", "creaking_heart", "leave_vine", "shelf_mushroom"):
            return f"t.{t}({flt(d['probability'])}); "
        if t == "trunk_vine":
            return "t.trunk_vine(); "
        if t == "alter_ground":
            return f"t.alter_ground({state(d['provider'])}); "
        if t == "place_on_ground":
            return f"t.place_on_ground({d.get('tries', 128)}, {d.get('radius', 2)}, {d.get('height', 1)}, {state(d['block_state_provider'])}); "
        if t == "attached_to_logs":
            return f"{{ {ways}t.attached_to_logs({flt(d['probability'])}, {state(d['block_provider'])}, d, {len(d['directions'])}); }} "
        if t == "attached_to_leaves":
            return (f"{{ {ways}t.attached_to_leaves({flt(d['probability'])}, {d['exclusion_radius_xz']}, {d['exclusion_radius_y']}, {state(d['block_provider'])}, {d['required_empty_blocks']}, "
                    f"d, {len(d['directions'])}); }} ")
        if t == "pale_moss":
            patch = self.feature("pale_moss_patch")
            return f"t.pale_moss({flt(d['leaves_probability'])}, {flt(d['trunk_probability'])}, {flt(d['ground_probability'])}, [&](Pos p) {{ {patch}(l, r, f, p); }}); "
        raise NotYet("decorator " + t)

    # ------------------------------------------------------------------------------------------------ places

    def modifiers(self, placement: list[dict[str, Any]], top: bool) -> tuple[str, str]:
        """Code that turns the place p into the places to try, and what closes its loops; SKIP leaves a place out"""
        code, end = "", ""
        for m in placement:
            t = bare(m["type"])
            self.names += 1
            i = f"n{self.names}"

            def loop(head: str, first: str = "") -> None:
                nonlocal code, end
                code += f"{{ Pos o = p; {first}{head} {{ Pos p = o; "
                end = "} }" + end

            if t == "count":
                loop(f"for (int {i} = {self.integer(m['count'])}; {i} > 0; {i}--)")
            elif t == "noise_based_count":
                f = m["noise_factor"]
                loop(f"for (int {i} = ceil_i((l.t->patches.simplex2d(o.x / {float(f)}, o.z / {float(f)}) + {float(m.get('noise_offset', 0.0))}) * {m['noise_to_count_ratio']}); {i} > 0; {i}--)")
            elif t == "noise_threshold_count":
                loop(f"for (int {i} = l.t->patches.simplex2d(o.x / 200.0, o.z / 200.0) < {float(m['noise_level'])} ? {m['below_noise']} : {m['above_noise']}; {i} > 0; {i}--)")
            elif t == "count_on_every_layer":
                loop(f"for (int {i} = 0, all = spots_on_layers(l, r, o, {self.number(m['count'])}); {i} < all; {i}++)")
                code += f"p = l.work->spots[{i}]; "
            elif t == "cuboid":
                e, k, wide = yes(m.get("include_edges", True)), yes(m.get("include_interior", True)), self.integer(m["xz_size"])
                loop(f"for (int x = 0; x < wide; x++) for (int y = 0; y < high; y++) for (int z = 0; z < deep; z++)", f"int high = {self.integer(m['y_size'])}, wide = {wide}, deep = {wide}; ")
                code += (f"bool fx = x == 0 || x == wide - 1, fy = y == 0 || y == high - 1, fz = z == 0 || z == deep - 1; "
                         f"if (!({e} || ((!fx || !fy) && (!fz || !fy) && (!fx || !fz))) || !({k} || fx || fy || fz)) SKIP; p = off(p, x, y, z); ")
            elif t == "fixed_placement":
                at = ", ".join("{%d, %d, %d}" % tuple(q) for q in m["positions"])
                loop(f"for (int {i} = 0; {i} < {len(m['positions'])}; {i}++)")
                code += f"constexpr Pos at[] = {{{at}}}; if (at[{i}].x >> 4 != p.x >> 4 || at[{i}].z >> 4 != p.z >> 4) SKIP; p = at[{i}]; "
            elif t == "in_square":
                code += "p.x += r.next_int(16); p.z += r.next_int(16); "
            elif t == "height_range":
                code += f"p.y = {self.height(m['height'])}; "
            elif t == "biome":
                assert top, "a biome is only asked for by the decoration itself"
                code += "if (!has_feature(l.biome(p), f)) SKIP; "
            elif t == "rarity_filter":
                code += f"if (!(r.next_float() < 1.0f / {m['chance']}.0f)) SKIP; "
            elif t == "random_chance":
                code += f"if (!(r.next_float() < {flt(m['chance'])})) SKIP; "
            elif t == "offset":
                code += "".join(f"p.{k} += {self.integer(m[k])}; " for k in "xyz" if m[k] != 0)
            elif t == "heightmap":
                code += f"p.y = l.top({m['heightmap']}, p.x, p.z); if (p.y <= l.low) SKIP; "
            elif t == "surface_water_depth_filter":
                code += f"if (l.top(WORLD_SURFACE, p.x, p.z) - l.top(OCEAN_FLOOR, p.x, p.z) > {m['max_water_depth']}) SKIP; "
            elif t == "surface_relative_threshold_filter":
                for k, sign in (("min_inclusive", "<"), ("max_inclusive", ">")):
                    if k in m:
                        code += f"if (p.y {sign} l.top({m['heightmap']}, p.x, p.z) + {m[k]}) SKIP; "
            elif t == "block_predicate_filter":
                code += f"if (!({self.condition(m['predicate'])})) SKIP; "
            elif t == "environment_scan":
                code += f"if (!scan_for(l, p, {FACING.index(m['direction_of_search'])}, {m['max_steps']}, {self.test(m['target_condition'])}, {self.test_or_any(m.get('allowed_search_condition'))})) SKIP; "
            elif t == "randomly_selected":
                code += f"switch (r.next_int({len(m['placements'])})) {{ "
                for k, q in enumerate(m["placements"]):
                    inner, close = self.modifiers([q], False)
                    if close or "return any" in inner:
                        raise NotYet("randomly_selected " + q["type"])
                    code += f"case {k}: {inner}break; "
                code += "} "
            else:
                raise NotYet("place " + t)
            code = code.replace("SKIP", "continue" if end else "return any")
        return code, end

    def placed(self, n: Any, top: bool = False) -> str:
        """The function that puts a feature in all its places"""
        name = ""
        if isinstance(n, str):
            name, n = bare(n), self.data("worldgen/placed_feature", n)

        def make() -> str:
            f = self.feature(n["feature"])
            code, end = self.modifiers(n["placement"], top)
            return f"bool any = false; {code}any |= {f}(l, r, f, p); {end}return any;"

        return self.function([n, top], name, make) if n["placement"] else self.feature(n["feature"], name)

    # ------------------------------------------------------------------------------------------------ all together

    def rules_of_blocks(self) -> list[str]:
        """What each block asks to stay where it is"""
        kinds = ["ANYWHERE"] + list(dict.fromkeys(k for k, _ in SURVIVES.values()))
        rows = []
        for b in sorted(self.blocks, key=self.blocks.get):
            kind, tag = next((SURVIVES[c] for c in self.states.classes[b] if c in SURVIVES), ("ANYWHERE", None))
            kind, tag = BY_NAME.get(b, (kind, tag))
            rows.append((kinds.index(kind), self.set_id(self.tag(tag)) if tag else 0, any(self.states.fire[b][:1]), next((i + 1 for i, f in enumerate(FAMILIES) if b in f), 0)))
        table = lambda kind, name, values: [f"MCCUDA_HD_FN {kind} {name}(int block) {{", f"    static constexpr {kind} t[] = {{{','.join(map(str, values))}}};", "    return t[block];", "}"]
        out = ["enum SurviveKind : int { " + ", ".join("SURVIVE_" + k for k in kinds) + " };"]
        out += table("uint8_t", "survive_kind", (r[0] for r in rows)) + table("uint16_t", "survive_set", (r[1] for r in rows))
        out += table("uint8_t", "plant_family", (r[3] for r in rows))
        shapes = ["FIXED"] + list(dict.fromkeys(SHAPES.values()))
        out += ["enum ShapeKind : int { " + ", ".join("SHAPE_" + k for k in shapes) + " };"]
        out += table("uint8_t", "shape_kind", (shapes.index(next((SHAPES[c] for c in self.states.classes[b] if c in SHAPES), "FIXED")) for b in sorted(self.blocks, key=self.blocks.get)))
        for name, c in (("fence_gate", "FenceGateBlock"), ("bars", "IronBarsBlock"), ("leaves", "LeavesBlock"), ("trapdoor", "TrapDoorBlock"), ("stairs", "StairBlock"), ("wall", "WallBlock"),
                        ("door", "DoorBlock")):
            out += [f"MCCUDA_HD bool block_is_{name}(int block) {{ return {self.is_in([i for n, i in self.blocks.items() if c in self.states.classes[n]], 'block')}; }}"]
        solid = {b[:-7]: b for b in self.blocks if b.endswith("_concrete_powder")}
        out += ["MCCUDA_HD int hardened(int powder) { return powder + " + str({self.blocks[k] - self.blocks[v] for k, v in solid.items()}.pop()) + "; }     // concrete"]
        assert len({self.blocks[k] - self.blocks[v] for k, v in solid.items()}) == 1
        out += [f"MCCUDA_HD bool block_burns(int block) {{ return {self.is_in([i for i, r in enumerate(rows) if r[2]], 'block')}; }}"]
        return out + ["MCCUDA_HD bool same_plant(int a, int b) { return a == b || (plant_family(a) && plant_family(a) == plant_family(b)); }", ""]

    def sets_header(self) -> str:
        text = "".join((INCLUDE / f).read_text(encoding="utf-8") for f in HAND_WRITTEN if (INCLUDE / f).exists())
        tags = {t: self.set_id(self.tag(t.lower())) for t in sorted(set(re.findall(r"\bTAG_([A-Z0-9_]+)", text)))}
        rules = self.rules_of_blocks()
        words = (max(self.blocks.values()) >> 6) + 1
        out = ["// Made by tools/compile_features.py from the game's data: do not edit", "#pragma once", '#include "mccuda/math_utils.hpp"', "#include <cstdint>", "", "namespace mccuda {", "",
               f"constexpr int FEATURE_NOISES = {len(self.noises) + 1};",
               "enum BlockSet : int { " + ", ".join(f"TAG_{t} = {i}" for t, i in tags.items()) + " };", "",
               "MCCUDA_HD_FN bool block_in(int set, int block) {", "    static constexpr uint64_t t[] = {"]
        for ids in self.sets:
            bits = [0] * words
            for b in ids:
                bits[b >> 6] |= 1 << (b & 63)
            out.append("        " + ",".join(f"{v:#x}ull" if v else "0" for v in bits) + ",")
        return "\n".join(out + ["    };", f"    return t[set * {words} + (block >> 6)] >> (block & 63) & 1;", "}", ""] + rules + ["} // namespace mccuda", ""])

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
                        name = self.placed(f, True)
                    except NotYet as e:
                        missing[str(e)] += 1
                        name = None
                    rows.append(f"{{{index}, {step}, {{{mask[0]:#x}ull, {mask[1]:#x}ull}}}}")
                    names.append((bare(f), name is not None))
                    if name is not None:
                        cases.append((len(rows) - 1, name))
            first.append(len(rows))
        pooled = [self.placed(f) for f in self.structures.features]
        args = "FeatureLevel& l, FeatureRandom& r, int f, Pos p"
        out = ["// Made by tools/compile_features.py from the game's data: do not edit", "#pragma once", "#include \"mccuda/features.hpp\"", "", "namespace mccuda {", "",
               "struct PlacedFeature { int index, step; uint64_t biomes[2]; };",
               f"constexpr int FEATURES = {len(rows)};",
               f"MCCUDA_HD int feature_first(int dim) {{ constexpr int f[] = {{{', '.join(map(str, first))}}}; return f[dim]; }}",
               "MCCUDA_HD_FN PlacedFeature placed_feature(int f) {", "    static constexpr PlacedFeature t[] = {" + ", ".join(rows) + "};", "    return t[f];", "}",
               "MCCUDA_HD bool has_feature(int biome, int f) { PlacedFeature p = placed_feature(f); return p.biomes[biome >> 6] >> (biome & 63) & 1; }",
               "inline const char* feature_name(int f) { static const char* n[] = {" + ", ".join(f'"{n}"' for n, _ in names) + "}; return f < FEATURES ? n[f] : nullptr; }",
               "inline bool feature_written(int f) { constexpr bool w[] = {" + ", ".join(yes(w) for _, w in names) + "}; return w[f]; }", "",
               "MCCUDA_HD_FN int ore_target(int list, int b, int y) {", "    switch (list) {"]
        out += [f"    case {i}:{c} break;" for c, i in self.ores.items()] + ["    }", "    return NO_STATE;", "}", ""]
        out += ["MCCUDA_HD_FN int number_case(int id, FeatureRandom& r) {", "    switch (id) {"] + [f"    case {i}: return {c};" for c, i in self.numbers.items()] + ["    }", "    return 0;", "}", ""]
        out += ["MCCUDA_HD_FN bool test(int id, const FeatureLevel& l, Pos p) {", "    switch (id) {"] + [f"    case {i}: return {c};" for c, i in self.tests.items()] + ["    }", "    return false;", "}", ""]
        for code, i in self.providers.items():
            out += [f"MCCUDA_HD_FN int provider_{i}(const FeatureLevel& l, FeatureRandom& r, Pos p) {{ {code} }}"]
        out += ["MCCUDA_HD_FN int provide_case(int id, const FeatureLevel& l, FeatureRandom& r, Pos p) {", "    switch (-2 - id) {"]
        out += [f"    case {i}: return provider_{i}(l, r, p);" for i in self.providers.values()] + ["    }", "    return NO_STATE;", "}", ""]
        out += ["MCCUDA_HD_FN void feature_noises(FeatureWork& w, uint64_t seed) {",
                "    auto make = [&](int i, uint64_t s, int octave, double size) {", "        LegacyRandomSource r = LegacyRandomSource::from_seed(static_cast<int64_t>(s));",
                "        w.noises[i].init_generic<LegacyRandomSource, LegacyPositional>(r, octave, size, 1, nullptr, 0, 0);", "    };", "    make(0, seed, -4, 0.955388882960065);     // geodes"]
        out += [f"    make({i + 1}, {s}, {o}, {a});" for (s, o, a), i in self.noises.items()] + ["}", ""]
        parts = sorted(self.functions.values())
        out += [f"MCCUDA_HD_FN bool part_{i}({args});" for i, _, _ in parts] + [""]
        for i, name, code in parts:
            out += [f"MCCUDA_HD_FN bool part_{i}({args}) {{" + (f"   // {name}" if name else ""), "    " + code.strip(), "}"]
        out += ["", "// A decoration that is part of a building", "MCCUDA_HD_FN bool place_pool_feature(FeatureLevel& l, FeatureRandom& r, int id, Pos p) {", "    switch (id) {"]
        out += [f"    case {i}: return {name}(l, r, -1, p);" for i, name in enumerate(pooled)] + ["    }", "    return false;", "}"]
        out += ["", f"MCCUDA_HD_FN void run_feature({args}) {{", "    switch (f) {"]
        out += [f"    case {i}: {name}(l, r, f, p); break;" for i, name in cases] + ["    }", "}", "", "} // namespace mccuda", ""]
        return "\n".join(out), [n for n, w in names if not w], missing


def main(jar: str, biomes: list[str], states: States, order: list[str]) -> None:
    from compile_structures import OUT_HPP as RULES_HPP, StructureCompiler
    c = FeatureCompiler(jar, biomes, states)
    c.structures = StructureCompiler(c)
    c.structures.write()
    text, left, missing = c.compile(order)
    RULES_HPP.write_text(c.structures.rules(), encoding="utf-8", newline="\n")
    ids = {bare(n): i for i, n in enumerate(biomes)}
    RULES_HPP.with_name("structure_table.hpp").write_text(c.structures.starts(ids), encoding="utf-8", newline="\n")
    OUT_HPP.write_text(text, encoding="utf-8", newline="\n")
    SETS_HPP.write_text(c.sets_header(), encoding="utf-8", newline="\n")
    print(f"Compiled {text.count('    case ', text.index('void run_feature'))} decorations, {len(left)} left: " + ", ".join(f"{k} {v}" for k, v in missing.most_common()))


if __name__ == "__main__":
    raise SystemExit("run verify/update_worldgen.py")
