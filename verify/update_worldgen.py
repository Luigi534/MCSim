"""Everything of MCSim's world generation that comes from the game, made again for the version in game.py: densities, material rules, biomes."""
import os, sys
import game


def main():
    tables = os.path.abspath(os.path.join(game.WORK, "biomes.txt"))
    jobs = tables + ".jobs"
    open(jobs, "w").write("seed 0 false\ntables %s\nfeatures %s.features\nstructures %s.structures\n" % (tables, tables, tables))
    game.oracle(jobs, "-", "World")
    game.oracle("-", os.path.join(os.path.dirname(tables), "states.txt"), "States")
    compile_all(tables)


def compile_all(tables):
    os.environ["MCSIM_JAR"] = game.classpath().split(os.pathsep)[0]
    sys.path.insert(0, os.path.join(game.HERE, "..", "tools"))
    import compile_terrain, compile_features, compile_states
    names = open(tables + ".names").read().split()
    compile_terrain.main(tables, names)
    states = compile_states.main(os.path.join(os.path.dirname(tables), "states.txt"))
    compile_features.main(os.environ["MCSIM_JAR"], names, states, open(tables + ".features").read().splitlines(), open(tables + ".structures").read().splitlines())


if __name__ == "__main__":
    main()
