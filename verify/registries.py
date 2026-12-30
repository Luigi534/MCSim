"""Entities, items and blocks of MCSim against the registries of the game: what is missing, and which numbers differ."""
import collections, os, re
import game, scenes

ROOT = os.path.join(scenes.HERE, "..")
FIELDS = "width height eye_height max_hp move_speed attack_damage follow_range armor kb_resistance fly_speed jump_strength gravity step_height safe_fall".split()


def main():
    out = os.path.abspath(os.path.join(game.WORK, "registries.txt"))
    if not os.path.exists(out): game.oracle("-", out, "Registries")
    text = open(os.path.join(ROOT, "src", "world", "generated_registries.cpp"), encoding="utf-8").read()
    rows = lambda name: [r.split(",") for r in re.findall(r"^    \{(.*)\},", text[text.index("%s[" % name):].split("\n};")[0], re.M)]
    game_side = [l.rstrip("\n").split("|") for l in open(out)]
    blocks = sorted({l.split("|")[0] for l in open(os.path.join(game.WORK, "shapes.txt"))})
    for kind, space, names in (("blocks", "BlockId", blocks), ("items", "ItemId", [g[1] for g in game_side if g[0] == "item"]), ("entities", "EntityId", [g[1] for g in game_side if g[0] == "entity"])):
        mine = scenes.ids(space)
        missing = [n for n in names if n not in mine]
        print("%s: %d in the game, %d missing here: %s" % (kind, len(names), len(missing), " ".join(missing)))
    mine, table, wrong = scenes.ids("EntityId"), rows("g_entities"), collections.defaultdict(list)
    for g in game_side:
        if g[0] != "entity" or g[1] not in mine or g[3].split()[3] == "NaN": continue  # only what lives
        for f, want, got in zip(FIELDS, g[3].split(), table[mine[g[1]]]):
            want, got = float(want), float(got.rstrip("f"))
            if want == want and abs(want - got) > 6e-4: wrong[f].append("%s %g (here %g)" % (g[1], want, got))
    print("\nliving entities whose numbers differ:")
    for f in FIELDS: print("  %s: %d%s" % (f, len(wrong[f]), "  " + ", ".join(wrong[f]) if wrong[f] else ""))


if __name__ == "__main__":
    main()
