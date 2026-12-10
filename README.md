# Version 5 — Sauvegarde et chargement d'une partie

## Objectif
Permettre d'interrompre une partie (touche **S**) et de la reprendre plus tard exactement dans le même état.

## Fonctionnalités ajoutées
- Touche **S** : demande un nom de fichier, écrit la sauvegarde, revient au menu (nom vide = annuler).
- Menu **3. Charger une partie** (les options suivantes se décalent : 4 mot de passe, 5 scores, 6 quitter).
- La sauvegarde contient : niveau, vies, score, temps restant, position/direction de Snoopy, balles, chrono de la balle, grille restante (oiseaux déjà pris, blocs cassés), blocs déjà poussés.

## Changements par rapport à la V4
| Fichier | Ce qui change |
|---|---|
| **`sauvegarde.h/.c`** (nouveaux) | `sauvegarde_ecrire`, `sauvegarde_lire` ; en-tête `SNOOPY_SAUVEGARDE_V1` |
| `jeu.c/.h` | `demander_sauvegarde`, `FIN_SAUVEGARDE`, `jeu_reprendre_partie` ; `boucle_partie` est réutilisée telle quelle |
| `main.c` | `menu_charger()` ; renumérotation du menu |
| `config.h`, `affichage.c` | touche `S`, aide et règles |

## Concepts techniques et pourquoi
- **Format texte à mots-clés** (`VIES 3`, `GRILLE`...) : lisible et débogable à la main ; un en-tête de version identifie le format (il évoluera en V6).
- **Sauvegarder l'état *courant*, pas le niveau d'origine** : on stocke la grille modifiée plutôt que de rejouer l'historique.
- **Données dérivées recalculées** : `oiseauxRestants` est recompté à la lecture, le mot de passe est relu dans le fichier niveau → moins de données à garder cohérentes.
- **Reprise = même boucle** : `jeu_reprendre_partie` appelle `boucle_partie` ; aucune logique de jeu dupliquée.
- **Sauvegarde mise en pause** : pendant la saisie du nom, le temps ne s'écoule pas.

## Exemple
En jeu : `S`, nom `ma_partie.sav`. Menu `3`, `ma_partie.sav` : Snoopy reprend à sa position.

## Limitations connues
- ⚠ La lecture ne vérifie que la syntaxe et le nombre de balles (protection mémoire). Valeurs incohérentes (vies ≤ 0, niveau hors plage, positions hors plateau) acceptées : **corrigé en V7**.
- Le chrono du bloc clignotant n'existe pas encore (V6).
- Même limitation de nom dans `scores.txt` que la V4.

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
