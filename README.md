# Version 2 — Le temps réel : chronomètre, balle, vies

## Objectif
Transformer la démonstration en vrai jeu d'action : un ennemi (la balle), une contrainte de temps (120 s), des vies et une condition de défaite.

## Fonctionnalités ajoutées
- **Boucle temps réel** : le jeu avance même sans appui de touche.
- **Chronomètre** de 120 s affiché en secondes ; temps écoulé = vie perdue.
- **Balle** (`8` dans le fichier) qui se déplace en diagonale toutes les 300 ms, rebondit sur les bords et **traverse tous les obstacles**.
- **3 vies** ; toucher la balle ou manquer de temps fait recommencer le niveau ; 0 vie → écran **GAME OVER**.
- **Pause** (`P`) qui gèle chrono et balle.
- Abandon avec confirmation (`Q`/`ÉCHAP` puis `O`/`N`).
- Barre d'état : vies (♥), temps, oiseaux ; ligne de message ; rappel des touches.

## Structure (nouveautés en gras)
`config.h` (vies, temps, vitesses), `console` (**`console_millis`**), `niveau` (**struct `Balle`**), `jeu` (**struct `Partie` étendue, machine d'états `FinNiveau`**), `affichage` (HUD, game over).

## Changements par rapport à la V1
| Fichier | Ce qui change |
|---|---|
| `console.*` | + `console_millis()` (horloge) |
| `config.h` | + `VIES_INITIALES`, `TEMPS_NIVEAU_MS`, `VITESSE_BALLE_MS`, `TICK_MS`, `RAFRAICHISSEMENT_MS`, `MAX_BALLES`, `ID_BALLE`, `SYM_BALLE`, `SYM_COEUR`, touche `P` |
| `niveau.*` | `Balle` ; lecture du `8` ; refus d'un niveau avec trop de balles (protège le tableau) |
| `jeu.c` | boucle `jouer_niveau` en temps réel, `traiter_touche`, `mettre_a_jour_jeu`, `traiter_mort`, `jeu_deplacer_snoopy` devient un `int` (1 = Snoopy meurt) |
| `affichage.*` | statistiques, état/pause, `affichage_fin_partie` (victoire / game over) |

## Concepts techniques et pourquoi
- **Boucle de jeu à pas de temps** : `dt = maintenant - avant` à chaque tour ; on retire `dt` au chrono. Ainsi la vitesse du jeu ne dépend pas de la vitesse de l'ordinateur.
- **Accumulateurs** (`chronoBalleMs`) : la balle avance quand l'accumulateur dépasse 300 ms (`while`, pour rattraper un retard éventuel).
- **Séparer lecture des touches / mise à jour / affichage** : 3 étapes par tour, avec `TICK_MS` (15 ms) pour ne pas saturer le processeur.
- **Affichage sans scintillement** : on ne vide plus l'écran ; on repositionne le curseur et on réécrit, avec `console_effacer_fin_ligne()`. Redessin seulement si quelque chose a changé ou toutes les 200 ms.
- **Énumération `FinNiveau`** : la boucle de niveau *retourne* pourquoi elle s'arrête ; `boucle_partie` décide ensuite (rejouer, game over...).
- **Pourquoi ici et pas avant** : le temps réel impose de structurer la boucle ; il fallait donc l'avoir avant d'ajouter des blocs animés (V6).

## Exemple
Ne touchez à rien 120 s : « Temps ecoule ! Vies restantes : 2 », le niveau recommence. Trois fois de suite : GAME OVER.

## Limitations
- Toujours un seul niveau ; pas de score, de menu, de sauvegarde ; pas encore de blocs spéciaux.
- Le niveau 1 n'a pas encore ses blocs cassables (remplacés par des cases vides).
- Une seule balle maximum (`MAX_BALLES` = 1).

## Compiler, exécuter, tester

**Jouer (Windows uniquement)** — le jeu utilise `windows.h` et `conio.h` :

```bash
cd code_source_complet
make            # MinGW : gcc -std=c99 -Wall -Wextra -O2 ...
snoopy.exe      # le dossier niveaux/ doit être à côté de l'exécutable
```
Ou ouvrir `snoopy.cbp` dans Code::Blocks. Le terminal doit afficher l'UTF-8 (le programme passe la console en UTF-8).

**Tester (Linux/macOS, sans Windows)** :

```bash
sh tests/build_test.sh            # compile le jeu avec une console factice + ASan/UBSan, lance les tests
sh tests/check_console_syntax.sh  # vérifie la syntaxe de console.c avec de faux en-têtes Windows
```
Les tests remplacent `console.c` par `tests/console_stub.c` (horloge simulée, touches scénarisées).
**Ce qui n'a pas pu être exécuté ici** : le vrai `console.c` (API Windows) et le rendu réel dans un terminal ; seule sa syntaxe est vérifiée.
