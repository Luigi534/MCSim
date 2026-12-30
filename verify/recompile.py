"""The generated tables again from what update_worldgen.py asked the game last time (no game started): quick, while working on tools/compile_*.py"""
import os, sys
import game
import update_worldgen

if __name__ == "__main__":
    update_worldgen.compile_all(os.path.abspath(os.path.join(game.WORK, "biomes.txt")))
