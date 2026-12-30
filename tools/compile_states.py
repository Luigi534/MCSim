"""Every block state of Minecraft 26.4.1 -> include/mccuda/generated/block_states.hpp, from what verify/States.java asked the game.

World generation works on the game's own state numbers, so nothing of a block is lost (the axis of a log, the sides of a vine);
state_block and state_meta give what the rest of MCSim uses.
"""
from __future__ import annotations

import re
from pathlib import Path

from jigsaw_nbt import encode_block_meta

ROOT = Path(__file__).resolve().parent.parent
OUT_HPP = ROOT / "include" / "mccuda" / "generated" / "block_states.hpp"
FACING = ["down", "up", "north", "south", "west", "east"]
FLAGS = ["AIR", "SOLID", "FULL_CUBE", "REPLACEABLE", "LIQUID", "WATER", "LAVA", "SOURCE", "FULL_FLUID", "LIQUID_BLOCK", "TOP_OCEAN_FLOOR", "TOP_WORLD_SURFACE",
         "TOP_MOTION_BLOCKING", "TOP_NO_LEAVES", "FLOOR_TO_HIT"]
FACES = {"STURDY": 16, "CENTER": 22, "ATTACH": 28, "HIDES": 34, "HIT": 42}


class States:
    def __init__(self, dump: Path | str) -> None:
        text = (ROOT / "include/mccuda/generated/ids.hpp").read_text()
        part = text[text.index("namespace BlockId"):text.index("} // namespace BlockId")]
        self.ids = {n.lower(): int(v) for n, v in re.findall(r"uint16_t (\w+) = (\d+);", part)}
        self.first, self.default, self.classes, self.props, self.fire, self.flags = {}, {}, {}, {}, {}, []
        lines = Path(dump).read_text().splitlines()
        for head, flags in zip(lines[::2], lines[1::2]):
            _, name, first, default, classes, props, fire = head.split("|")
            self.fire[name] = tuple(map(int, fire.split(",")))
            self.first[name], self.default[name] = int(first), int(default)
            self.classes[name] = classes.split(",")
            self.props[name] = [(p.split("=")[0], p.split("=")[1].split(",")) for p in props.split(";") if p]
            self.flags += [int(f, 16) for f in flags.split()]
        # turned a quarter clockwise, mirrored left to right, front to back; what it joins
        self.turns = [tuple(map(int, l.split())) for l in Path(str(dump) + ".turns").read_text().splitlines()]

    def of(self, s) -> int:
        """The number of a state written as in the game's data"""
        name = (s if isinstance(s, str) else s["id"]).removeprefix("minecraft:")
        given = {} if isinstance(s, str) else {k: str(v).lower() for k, v in s.get("properties", {}).items()}
        if name in ("water", "lava") and "source" in given:       # a fluid's own state: the block of a source
            given = {}
        at = self.read(self.default[name])[1] | given
        index = 0
        for p, values in self.props[name]:
            index = index * len(values) + values.index(at[p])
        return self.first[name] + index

    def read(self, state: int) -> tuple[str, dict[str, str]]:
        if not hasattr(self, "owner"):
            self.owner = [n for n in self.first for _ in range(self.size(n))]
        name, out = self.owner[state], {}
        index = state - self.first[name]
        for p, values in reversed(self.props[name]):
            out[p] = values[index % len(values)]
            index //= len(values)
        return name, dict(reversed(list(out.items())))

    def size(self, name: str) -> int:
        n = 1
        for _, values in self.props[name]:
            n *= len(values)
        return n


def number(prop: str, value: str, words: dict[str, dict[str, int]]) -> int:
    if value in ("true", "false"):
        return int(value == "true")
    if value.isdigit():
        return int(value)
    if prop in ("facing", "vertical_direction"):
        return FACING.index(value)
    if prop == "axis":
        return "xyz".index(value)
    return words.setdefault(prop, {}).setdefault(value, len(words.get(prop, {})))


def table(kind: str, name: str, values, per_line: int = 32) -> list[str]:
    values = list(values)
    rows = [",".join(map(str, values[i:i + per_line])) for i in range(0, len(values), per_line)]
    return [f"MCCUDA_HD_FN {kind} {name}(int i) {{", f"    static constexpr {kind} t[] = {{"] + [r + "," for r in rows] + ["    };", "    return t[i];", "}"]


def main(dump: Path | str) -> States:
    s = States(dump)
    names = sorted(s.ids, key=s.ids.get)
    names = [n for i, n in enumerate(names) if i == 0 or s.ids[n] != s.ids[names[i - 1]]]
    assert [s.ids[n] for n in names] == list(range(len(names))) and set(names) == set(s.first), set(s.first) ^ set(names)
    props = sorted({p for v in s.props.values() for p, _ in v})
    words: dict[str, dict[str, int]] = {"half": {"lower": 0, "upper": 1, "bottom": 0, "top": 1}}
    kinds: dict[tuple, int] = {}
    rows, at = [], [0]
    for n in names:
        step = s.size(n)
        for p, values in s.props[n]:
            step //= len(values)
            codes = tuple(number(p, v, words) for v in values)
            rows.append((props.index(p), step, kinds.setdefault(codes, len(kinds)), len(values)))
        at.append(len(rows))
    palette = {f: i for i, f in enumerate(dict.fromkeys(s.flags))}
    owner = [s.ids[n] for i in range(len(s.flags)) for n in [s.read(i)[0]]]
    out = ["// Made by tools/compile_states.py from the live game: do not edit", "#pragma once", "#include <cstdint>", "", "namespace mccuda {", "",
           f"constexpr int BLOCK_STATES = {len(s.flags)};", "enum StateFlag : uint8_t {"]
    out += ["    " + ", ".join(f"IS_{f} = {i}" for i, f in enumerate(FLAGS)) + ",", "    " + ", ".join(f"FACE_{f} = {i}" for f, i in FACES.items()) + ", IS_RANDOM_TICKED = 40, IS_SOLID_RENDER = 41, HOLDS_RIGID = 48, HAS_BLOCK_ENTITY = 49, IS_WET = 50, IS_MOLTEN = 51,",
            "    // block has a dynamic shape, a container with loot, an outline that fills the block, room for a liquid",
            "    IS_DYNAMIC = 60, IS_LOOT_CONTAINER = 61, IS_OUTLINE_FULL = 62, HOLDS_LIQUID = 63", "};",
            "// WALL_UNDER + side - 2: a wall under it is tall on that side; WIRE_BESIDE + side (from 2): a redstone wire going that way joins it",
            "enum StateJoin : uint8_t { WALL_UNDER = 0, WALL_POST_UNDER = 4, IS_CONDUCTOR = 5, WIRE_ABOVE_OR_BELOW = 6, WIRE_BESIDE = 5, NOTE_ABOVE = 11, NOTE = 12 };",
            "enum BlockProp : uint8_t { " + ", ".join(f"P_{p.upper()}" for p in props) + " };", "enum Facing : int { " + ", ".join(f.upper() for f in FACING) + " };",
            "enum Axis : int { AXIS_X, AXIS_Y, AXIS_Z };", "namespace PropValue {"]
    out += ["    enum { " + ", ".join(f"{p.upper()}_{w.upper()} = {i}" for w, i in v.items()) + " };" for p, v in words.items()] + ["}", ""]
    out += table("uint16_t", "state_block", owner) + table("uint8_t", "state_meta", (encode_block_meta(*s.read(i)) for i in range(len(s.flags))))
    out += table("uint16_t", "state_flag_row", (palette[f] for f in s.flags)) + table("uint64_t", "state_flag_rows", (f"{f:#x}ull" for f in palette), 8)
    joins = {f: i for i, f in enumerate(dict.fromkeys(t[3] for t in s.turns))}
    out += table("uint8_t", "state_join_row", (joins[t[3]] for t in s.turns)) + table("uint32_t", "state_join_rows", joins)
    for i, n in enumerate(("clockwise", "left_right", "front_back")):       # as a step from the state itself: few of them
        steps = {f: k for k, f in enumerate(dict.fromkeys(t[i] - j for j, t in enumerate(s.turns)))}
        out += table("uint8_t", f"state_{n}_row", (steps[t[i] - j] for j, t in enumerate(s.turns))) + table("int16_t", f"state_{n}_step", steps)
        assert len(steps) < 256
    assert len(joins) < 256
    out += table("uint16_t", "block_first_state", (s.first[n] for n in names)) + table("uint16_t", "block_state", (s.default[n] for n in names))
    out += table("uint16_t", "block_prop_at", at)
    out += ["struct BlockPropRow { uint8_t prop; uint8_t values; uint8_t kind; uint16_t step; };"]
    out += table("BlockPropRow", "block_prop_row", (f"{{{p},{n},{k},{st}}}" for p, st, k, n in rows), 12)
    wide = max(len(k) for k in kinds)
    out += table("uint8_t", "block_prop_value", (c for k in kinds for c in k + (255,) * (wide - len(k)))) + [f"constexpr int PROP_VALUES = {wide};", ""]
    out += ["} // namespace mccuda", ""]
    OUT_HPP.write_text("\n".join(out), encoding="utf-8", newline="\n")
    print(f"Compiled {len(s.flags)} block states, {len(palette)} kinds")
    return s
