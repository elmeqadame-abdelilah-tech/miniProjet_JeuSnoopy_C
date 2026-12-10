# Version 1 — Le socle : un plateau, Snoopy, des oiseaux

## Objectif
Obtenir la plus petite chose *jouable* : afficher un plateau 10×20 lu dans un fichier, déplacer Snoopy avec les flèches, ramasser les 4 oiseaux. C'est le « squelette » sur lequel tout le reste va se greffer.

## Fonctionnalités disponibles
- Chargement d'un niveau depuis `niveaux/niveau1.txt` (grille de 10×20 chiffres).
- Affichage coloré du plateau (symboles UTF-8) et du nombre d'oiseaux récupérés.
- Déplacement avec les flèches, **sans appuyer sur ENTRÉE**.
- Murs invincibles (`4`) et bords du plateau qui bloquent Snoopy.
- Victoire quand les 4 oiseaux sont ramassés ; `Q` ou `ÉCHAP` pour quitter.
- Jeu **au tour par tour** : l'écran n'est redessiné qu'après une touche.

## Structure
```
code_source_complet/
├── config.h      constantes (dimensions, identifiants de cases, touches, couleurs, symboles)
├── console.h/.c  couche Windows : couleur, curseur, lecture d'une touche
├── niveau.h/.c   structure Niveau + chargement du fichier
├── jeu.h/.c      structure Partie, déplacement de Snoopy, boucle de jeu
├── affichage.h/.c plateau, messages, erreur
├── main.c        point d'entrée
├── Makefile, snoopy.cbp
└── niveaux/niveau1.txt
```

## Changements par rapport à la version précédente
Première version : tout est nouveau.

## Concepts techniques et pourquoi
- **Découpage en modules dès le départ** : `console` isole *tout* ce qui est spécifique à Windows. Le reste du code n'appelle que `console_*()`. C'est ce qui permet, plus tard, de tester sur Linux en remplaçant seulement ce module.
- **`config.h`** : une constante change à un seul endroit (`LIGNES`, `COLONNES`, symboles...).
- **Identifiants de cases = chiffres du fichier** (`0` vide, `4` mur, `7` Snoopy, `9` oiseau). Le format de fichier est fixé ici et **ne changera plus** : les versions suivantes ajoutent des chiffres, jamais de rupture.
- **Snoopy et balles ne sont pas dans la grille** : le chargeur lit le `7`, mémorise sa position, puis remet une case vide. Snoopy est dessiné « par-dessus » le décor.
- **Lecture non bloquante** : `console_lire_touche()` rend `TOUCHE_AUCUNE` s'il n'y a pas de touche (préparation du temps réel), mais ici la boucle utilise `console_attendre_touche()`.
- **Rejet des niveaux non gérés** : le chargeur refuse les chiffres que cette version ne sait pas jouer (`identifiant_gere`), plutôt que de les afficher n'importe comment.

## Exemple
Au lancement : Snoopy (`☺`) au centre, 4 oiseaux (`♫`) dans les coins. ← ↑ → ↓ pour bouger ; en prenant le dernier oiseau, « Bravo ! ... » s'affiche.

## Limitations (connues, documentées)
- Pas de chronomètre, pas d'ennemi, pas de vies, pas de score, pas de menu : tout vient dans les versions suivantes.
- Un seul niveau ; le niveau 1 de cette version est une **simplification** du niveau final (sans balle ni bloc cassable, qui n'existent pas encore).
- Un fichier niveau sans `7` est accepté (Snoopy en (0,0)) ; corrigé en V7.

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
