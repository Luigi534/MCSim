# Parité avec Minecraft Java 26.4.1

Tableau et journal pour reprendre le travail. Chiffres mesurés contre le vrai serveur de jeu, sur processeur (Linux).
**Rien de ceci n'a été essayé sur GPU ici** : les chiffres « sur la carte » de `verify/README.md` n'ont pas été revérifiés.

| Domaine | Comment | Résultat mesuré (2026-12-30, CPU) | État |
|---|---|---|---|
| Mouvement du joueur | `scenes.py --n 3000 --cpu` | 99,2 % des scènes identiques ; 52 sortes à 100 %, sauf terre labourée 59,6 % (dé aléatoire) | bon |
| Eau et lave (overworld) | `flow.py --n 900 --cpu` | 100 % sur 14 essais de suite | bon |
| Terrain et biomes | `terrain.py`, une graine | 432 chunks sur 432 identiques (3 dimensions, seulement les biomes rencontrés) | bon |
| Décorations | `features.py --biomes all --spots 1`, même graine | 1575 chunks sur 1575 identiques, 239 décorations | bon |
| Fonctions de densité | `density.py 3000 1` | identiques | bon |
| Registres | `update_registries.py`, `registries.py` | 0 bloc, objet ou entité manquant ; 0 nombre différent | bon |
| Structures : où le jeu peut en commencer | `structures.py` (3 zones de 400×400 chunks), 4 graines | aucun chunk d’écart sur les 20 grilles ni sur les 128 forteresses (strongholds) | bon |
| Structures : laquelle démarre (biome, hauteur) | `starts.py --per 300`, 5 graines | 30 640 chunks essayés, 0 erreur, les 21 ensembles | bon |
| Structures : leurs blocs | `blocks.py`, 3 à 4 graines | épaves, trésors enfouis, igloos, huttes de sorcière : identiques au bloc près (coffres sans leur butin, pas de monstres) | les autres pas faits |
| Mondes du simulateur avec ce générateur | | il utilise encore l'ancien | pas fait |
| Minage, pose, butin, recettes | | | pas comparé |
| Sable, gravier, ticks aléatoires, redstone | | | pas comparé |
| Monstres : trouver un chemin au sol | `paths.py --n 1200`, 12 sortes de monstres et animaux | 1197 chemins sur 1200 identiques ; les 3 autres pas tous expliqués (au moins un vient du décor de test) | pas fini |
| Monstres : bouger, attaquer, apparaître, vie et vitesse en jeu | | le code actuel de MCSim est une approximation | pas fait |
| Combat, projectiles, explosions, dragon | | | pas comparé |
| Faim, soin, montures, limites du monde | | | pas comparé |

## Journal

- 2026-12-30 : branche `parity-26.4.1` vérifiée sous Linux avec JDK 25 et le serveur 26.4.1 de Mojang. Les chiffres annoncés
  se confirment sur CPU. Les tables régénérées depuis le jeu ne changent aucun fichier suivi par git.
- 2026-12-30 : l'écart eau/lave intermittent venait du jeu : un objet tombé qui prend feu dans la lave faisait fondre la neige
  poudreuse, au hasard. Butin des blocs coupé dans `Flow.java` ; le simulateur n'avait pas de bogue. Prochain : les structures.
- 2026-12-30 (soir) : placement des 21 ensembles de structures porté et vérifié (structure_placement.hpp, strongholds.hpp). Prochain : quelle structure démarre vraiment (biome au point de génération, hauteur), puis les pièces.
- 2026-12-30 (soir) : quelle structure démarre, vérifié pour les 34 structures (structure_starts.hpp, mineshaft.hpp pour les boîtes des mines). Prochain : les blocs des structures.
- 2026-12-30 ~19 h 55 : arrêt demandé par foxepvp. Chemins des monstres portés (mob_path.hpp, vérif paths.py) ; une dernière retouche du banc (sol sous la cible) n'a pas été mesurée. Rien d'autre commencé.
