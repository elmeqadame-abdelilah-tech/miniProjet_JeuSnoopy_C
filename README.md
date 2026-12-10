# Version 4 — Score, mots de passe, menu et tableau des scores

## Objectif
Faire d'un « niveau jouable » un **jeu complet** : menu, règles, accès direct aux niveaux par mot de passe, score cumulé et classement persistant.

## Fonctionnalités ajoutées
- **Menu principal** : règles, nouvelle partie, niveau par mot de passe, scores, quitter.
- **Mots de passe** (insensibles à la casse) lus dans la 1ʳᵉ ligne des fichiers niveau : `MOTDEPASSE SNOOPY`... Le mot de passe du niveau suivant est donné à la fin d'un niveau.
- **Score** : `temps restant (s) × 100`, additionné de niveau en niveau.
- Écran « niveau terminé », écran de fin avec score, saisie du nom, enregistrement dans `scores.txt`, affichage du classement.
- `Partie.score`, mot de passe affiché dans le titre.

## Changements par rapport à la V3
| Fichier | Ce qui change |
|---|---|
| `niveaux/*.txt` | **format** : ajout de la ligne d'en-tête `MOTDEPASSE ...` (les 10 lignes de grille sont inchangées) |
| `niveau.*` | `lire_entete`, `niveau_lire_mot_de_passe`, `niveau_trouver_par_mot_de_passe`, `egales_sans_casse` |
| `console.*` | + `console_lire_ligne()` (saisie de texte) |
| **`scores.h/.c`** (nouveaux) | `scores_ajouter()` |
| `affichage.*` | menu, titre ASCII, règles, scores, écran « niveau réussi », fin avec score |
| `jeu.c` | score, `terminer_partie` (nom + enregistrement), `traiter_victoire` complet |
| `main.c` | boucle de menu (`menu_mot_de_passe`) |

## Concepts techniques et pourquoi
- **Le mot de passe est une donnée du niveau** (dans son fichier) : ajouter un niveau ne demande aucune modification du code.
- **Persistance texte** (`fopen "a"`, `fscanf`) : le plus simple pour un fichier de scores.
- **Comparaison insensible à la casse** (`tolower`) sans dépendre d'une fonction non standard.
- **Le menu devient le point d'entrée** : `jeu_nouvelle_partie()` rend la main au menu au lieu de quitter le programme.
- **Entrée console en deux modes** : touches brutes pour jouer, `fgets` pour saisir du texte (curseur réaffiché temporairement).

## Exemple
Menu → `3` (mot de passe) → `woodstock` → niveau 2. Finir un niveau en ayant 100 s restantes : +10 000 points.

## Limitations connues
- ⚠ **`scores_ajouter` n'assainit pas le nom** : un nom avec espace (« Jean Dupont ») ou vide corrompt la lecture de `scores.txt` (format `nom score` lu avec `%s %ld`). Corrigé en **V7**.
- Pas de sauvegarde de partie. Le menu est donc numéroté 1–5 (la V5 insère « Charger une partie » en 3).
- Seulement 3 niveaux, une seule balle.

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
