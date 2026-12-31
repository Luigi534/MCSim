# Parity with Minecraft Java 26.4.1

Status and log, to pick the work up again. Every figure is measured against the real game server.

| Area | How | Measured | State |
|---|---|---|---|
| Player movement | `scenes.py` | 99.0 % and 99.2 % of scenes identical (on the card); only farmland trampling differs (a die throw) | good |
| Water and lava (overworld) | `flow.py` | every block, every tick, on 900 random worlds | good |
| Terrain and biomes | `terrain.py` | every block and biome on all chunks tried (3 dimensions) | good |
| Decorations | `features.py` | 486 of 486 overworld chunks identical on seed 12345 (processor) | good |
| Buildings and the ground around them | `features.py --around` | 725 of 725 chunks (seed 777) and 150 of 150 (seed 12345), processor; overworld only | good |
| Where structures start | `starts.py` | every piece identical for the structures written | monuments, mansions, end cities not written |
| Density functions | `density.py` | identical | good |
| Registries | `registries.py` | no block, item or entity missing | good |
| Mobs: walking paths | `paths.py` | 1200 of 1200 identical | paths only |
| Simulator worlds built with this generator | | it still uses the old one | not done |
| Chest loot, mobs spawned by buildings, chunk post-processing | | | not done |
| Nether buildings (fortress, bastion) block by block | | | not compared |
| Mining, placing, drops, recipes | | | not compared |
| Falling blocks, random ticks, redstone | | | not compared |
| Mobs: moving, attacking, spawning | | the current MCSim code is an approximation | not done |
| Combat, projectiles, explosions, dragon | | | not compared |
| Hunger, healing, rideables, world limits | | | not compared |

## Log

- 2026-12-30: walking mob paths ported, with their verifier.
- 2026-12-30: structures placed block by block among the decorations. Three game behaviours that had to be copied: a
  template's jigsaw blocks become their final state after it is placed; netherrack around a ruined portal never replaces
  air; a 16-block section holding only air reads as plain air, even where cave air was written.
