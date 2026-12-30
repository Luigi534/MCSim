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
- [ ] the same seed gives the same world: terrain, biomes, caves, ores, mineshafts, villages and the other structures, the Nether, the End
