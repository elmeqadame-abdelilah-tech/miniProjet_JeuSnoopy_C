# Version 6 — Blocs clignotants, deuxième balle et niveau 4

## Objectif
Ajouter la dernière mécanique du jeu final (les obstacles qui disparaissent/réapparaissent) et le dernier niveau, plus difficile, avec **deux balles**.

## Fonctionnalités ajoutées
- **Bloc disparition/apparition** (`5`, `◘` / `░`) : change d'état toutes les 2,5 s ; bloquant quand visible, traversable quand caché ; il ne peut pas emmurer Snoopy s'il réapparaît sous lui.
- **Deux balles** : `MAX_BALLES` = 2 ; la 2ᵉ part dans la direction horizontale opposée.
- **Niveau 4** (`LUCY`), `MAX_NIVEAUX` = 4 ; le niveau 1 retrouve exactement son contenu final.
- Sauvegarde complète : l'état des blocs clignotants est enregistré.

## Changements par rapport à la V5
| Fichier | Ce qui change |
|---|---|
| `config.h` | `PERIODE_BLOC5_MS`, `BLOC_CLIGNOTANT`, couleurs/symboles ; `MAX_BALLES` 1→2, `MAX_NIVEAUX` 3→4 |
| `jeu.*` | `Partie.blocs5Visibles`, `chronoBloc5Ms` ; `jeu_bloc5_visible()` ; `case BLOC_CLIGNOTANT` ; mise à jour périodique |
| `niveau.c` | direction de la balle n°k : `(k % 2 == 0) ? 1 : -1` ; plus de refus des ids (tous gérés) |
| `sauvegarde.c` | ligne `BLOC5`, en-tête → **`SNOOPY_SAUVEGARDE_V2`** |
| `affichage.c` | rendu `◘`/`░`, légende, règles |
| `niveaux/niveau4.txt` | nouveau |

## Concepts techniques et pourquoi
- **Deuxième accumulateur de temps** (`chronoBloc5Ms`) : même technique que pour la balle, sans nouvelle horloge.
- **Fonction partagée `jeu_bloc5_visible`** : utilisée par les déplacements *et* l'affichage → une seule définition de « visible ».
- **Version de format dans l'en-tête** : les sauvegardes V1 sont **rejetées** (limitation assumée : plutôt qu'une lecture incorrecte).
- **Constantes qui bougent** : seul `config.h` change pour passer à 2 balles, grâce à la centralisation de la V1.

## Exemple
Niveau 4 : attendre qu'un `◘` devienne `░` pour passer ; deux balles `♂` rebondissent en sens inverses.

## Limitations connues
- Mêmes validations manquantes de la sauvegarde et du fichier de scores qu'en V5/V4 (corrigées en V7).
- Une sauvegarde V1 (V5 du projet) ne se charge plus.
- Niveau sans Snoopy toujours accepté.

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
