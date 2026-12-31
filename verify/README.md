# Verifier: MCSim against the real game

Plays the same keys in the same place in Minecraft 26.4.1 and in MCSim, and compares every tick: position, velocity, on ground,
sprinting, swimming, in water, health, fall distance, fire and air. The game side is the game itself: `Oracle.java` starts its own headless
game test server and drives a real `Player` through its real tick. Nothing of the game is copied here; you need your own installation.

    verify\build.bat                       build the GPU side (about 90 s)
    verify\build.bat cpu                   the same code on the processor, for quick fixes (about 5 s)
    python verify\scenes.py --n 3000       random scenes of 60 ticks, 52 kinds of scene
      --cpu            compare the processor build
      --only a,b       only these kinds
      --seed k         other scenes
      --show k         print where scenes part
      --health         print where the health parts
      --again          reuse the game's last answers
    python verify\flow.py --n 900          water and lava let loose in random worlds, every block after every one of 120 ticks
      --map            draw the place where a world parts

    verify\build_world.bat                 build the world generation on the processor (about 10 s); with gpu, on the card
    python verify\terrain.py --seed k      ground, water, caves and biomes of whole chunks, every block, in the three dimensions
    python verify\structures.py --seed k   where each structure set may start, strongholds included
    python verify\starts.py --seed k       which structure really starts there (processor only)
    python verify\blocks.py --seed k       the blocks of chunks around the structures that are built
      --biomes         go to every biome
      --at x,z         this place only (chunks)
      --gpu            compare the card's build
    python verify\features.py --seed k     the same chunks once decorated (ores... see below), with the decorations MCSim has
      --biomes all     go to every biome
      --only a,b       only these decorations
    python verify\density.py 3000 k        every density function of the game at random points, to the last bit

On Linux, processor only: `sh verify/build.sh`, unzip the server jar from Mojang and point `MCSIM_BUNDLE` at it (and `MCSIM_JDK`
at a JDK 25); the scripts then take `--cpu`. No gradle needed.

`game.py` finds the game's jar and libraries, and needs a JDK 25 (set `MCSIM_JDK` if it is elsewhere, and `GRADLE_USER_HOME` if the gradle cache is not in `~/.gradle`).

After a new version of the game, `python verify\update_registries.py` makes every table again from the game itself: blocks, items, entities, recipes,
trades, biomes, the collision boxes of every state of every block (`include/mccuda/generated/shapes.hpp`) and their numbers (hardness, blast
resistance, friction, speed, jump). `python verify\registries.py` then compares them with the game's.

## Where it stands

A scene is "the same" when the player is within 0.001 block of the game at every tick.

| | before | now |
|---|---|---|
| scenes the same | 14.3 % (230 scenes, 23 kinds) | 99.0 % and 99.2 % (two runs of 2450 scenes, 49 kinds, on the card) |

Every kind of scene is at 100 % in position and health, except farmland: it is trampled on the throw of a die, which the two do not share.

Water and lava: 900 random worlds on the card (30 kinds: holes, steps, stairs, slabs, waterlogged blocks, fences, furniture, blocks that wash away,
ice, water meeting lava), 108,000 ticks and 85,211 changed blocks: every block is the game's at every tick.

The ground of a seed (stone, water, lava, caves, canyons, ore veins, surface, badlands, icebergs; the step before ores, trees and
buildings): every one of the 54 density functions is the game's to the last bit, and in 2,052 chunks of the overworld that go through
every biome of it (two seeds), 270 of the Nether and the End, and 576 made on the card, every block and every biome is the game's.

All of the game's 239 decorations (ores, trees, plants, geodes, dungeons, fossils, wells, snow and ice...): in 486 chunks that go through every
biome of the overworld, 54 of the Nether and 72 of the End, every block state is the same. The pieces some of them are made of are Mojang's: they
are converted from your own copy of the game into build/structures.bin by verify/update_worldgen.py, and never kept in this repository.

Covered: walking, sprinting, sneaking, jumping, stepping up, crawling, swimming, lava, fall damage, freezing, and slabs, stairs and their corners, snow, ice,
slime, honey, soul sand, mud, beds, powder snow, cobwebs, berries, ladders, vines, fences, gates, walls, panes, doors, trapdoors, bamboo, cactus,
magma, campfires, leaves, waterlogged blocks and furniture, and the blocks new in 26.4
(snow and packed ice bricks, calcite, brittle ice, ice crystals, icicles);
status effects, armor, the enchantments of armor, and elytra.

## Not compared yet

- [ ] riding, hunger, natural healing
- [ ] mining and placing: times, drops, loot tables, recipes
- [x] water and lava that flow and spread in the overworld
- [ ] lava in the Nether, lava that rises (slowed by the throw of a die), concrete, sponges, bubble columns
- [ ] sand and gravel that fall, plants that lose their ground, random block ticks, redstone
- [ ] mobs, every one of them, passive ones included: size, health, speed, where and when they spawn, what they do
- [ ] combat, projectiles, explosions, the dragon
- [ ] the limits of the world: top, bottom, the void
- [x] the same seed gives the same ground: terrain, biomes, caves, in the overworld, the Nether and the End
- [x] the same seed gives the same ores
- [x] the same seed gives the same trees, plants, dungeons, geodes, snow and ice
- [ ] the same seed gives the same mineshafts, villages and other structures
- [ ] the simulator's own worlds made with this generator (they still use the old one)
