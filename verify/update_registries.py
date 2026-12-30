"""Every table of MCSim that comes from the game, made again for the version in game.py: blocks, items, entities, recipes, trades, biomes, shapes."""
import os, subprocess, sys
import game, generate_shapes

TOOLS = os.path.join(game.HERE, "..", "tools")


def main():
    dump = os.path.abspath(os.path.join(game.WORK, "dump.json"))
    game.oracle(dump, "-", "DumpMC263", TOOLS)
    env = dict(os.environ, MCSIM_JAR=game.classpath().split(os.pathsep)[0], MCSIM_DUMP=dump)
    subprocess.run([sys.executable, os.path.join(TOOLS, "generate_headers.py")], check=True, env=env)
    for old in ("shapes.txt", "registries.txt"):
        if os.path.exists(os.path.join(game.WORK, old)): os.remove(os.path.join(game.WORK, old))
    generate_shapes.main()


if __name__ == "__main__":
    main()
