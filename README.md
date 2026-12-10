# Version 3 — Les blocs spéciaux et l'enchaînement des niveaux

## Objectif
Donner de la profondeur au gameplay : les blocs interactifs (cassable, poussable, flèche, piégé), puis 3 niveaux qui les introduisent un à un et s'enchaînent.

## Fonctionnalités ajoutées
- **Bloc cassable** (`1`, `♠`) : détruit avec **ESPACE** (devant Snoopy).
- **Bloc poussable** (`6`, `▬`) : poussé d'une case, **une seule fois** (il change de couleur ensuite).
- **Bloc flèche** (`2`, `→`) : glisse jusqu'au prochain obstacle.
- **Bloc piégé** (`3`, `♣`) : mortel.
- **Direction de Snoopy** mémorisée (même s'il est bloqué) : c'est elle qui désigne le bloc à casser.
- **3 niveaux** (`niveau1..3.txt`) enchaînés ; les vies sont conservées d'un niveau à l'autre ; fin « victoire » après le dernier.
- Le titre affiche « Niveau n/3 ».

## Changements par rapport à la V2
| Fichier | Ce qui change |
|---|---|
| `config.h` | + ids 1, 2, 3, 6 ; couleurs/symboles associés ; `MAX_NIVEAUX` = 3 ; touche espace |
| `niveau.*` | + `dejaPousse[][]`, `dirLig/dirCol` ; `niveau_nombre_disponibles()` ; accepte les nouveaux ids |
| `jeu.c` | `jeu_deplacer_snoopy` = `switch` sur la case visée ; `jeu_casser_bloc` ; `traiter_victoire` enchaîne les niveaux |
| `jeu.h` | `Partie.nbNiveaux` |
| `affichage.c` | symboles des nouveaux blocs, légende, « Niveau n/N » |
| `niveaux/` | niveau 1 enrichi (cassables) ; **nouveaux** niveaux 2 et 3 |

## Concepts techniques et pourquoi
- **Un `switch` par type de case visée** : chaque bloc = une règle isolée. C'est la structure d'extension du jeu (V6 y ajoute un `case`).
- **Matrice `dejaPousse`** : la règle « une seule poussée » est un état *attaché au bloc*, qui doit suivre le bloc quand il bouge (et sera sauvegardé en V5).
- **Boucle `while` du bloc flèche** : parcourt les cases libres jusqu'à l'obstacle.
- **Progression pédagogique des niveaux** : N2 introduit le poussable, N3 le piégé et la flèche.
- **Pourquoi avant le score** : il fallait plusieurs niveaux jouables avant de leur donner un score cumulé et des mots de passe (V4).

## Exemple
Niveau 1 : devant un `♠`, ESPACE le casse et ouvre le passage vers un oiseau. Niveau 3 : pousser un `→` le fait filer jusqu'au mur.

## Limitations
- Les niveaux s'enchaînent sans écran de transition ni mot de passe ni score.
- Les niveaux contenant le bloc clignotant (`5`) sont **refusés** (pas encore géré).
- Une seule balle (`MAX_BALLES` = 1).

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
