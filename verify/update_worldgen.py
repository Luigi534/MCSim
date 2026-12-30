"""Everything of MCSim's world generation that comes from the game, made again for the version in game.py: densities, material rules, biomes."""
import os, sys
import game


def main():
    tables = os.path.abspath(os.path.join(game.WORK, "biomes.txt"))
    jobs = tables + ".jobs"
    open(jobs, "w").write("seed 0 false\ntables %s\n" % tables)
    game.oracle(jobs, "-", "World")
    os.environ["MCSIM_JAR"] = game.classpath().split(";")[0]
    sys.path.insert(0, os.path.join(game.HERE, "..", "tools"))
    import compile_terrain
    compile_terrain.main(tables, open(tables + ".names").read().split())


if __name__ == "__main__":
    main()
