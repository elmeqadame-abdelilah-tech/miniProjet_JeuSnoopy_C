# La revanche de Snoopy

Jeu d'arcade en **mode console** écrit en **C (C99)**, pour **Windows**.
Snoopy doit récupérer les **4 oiseaux** de chaque niveau en moins de **120 secondes**, sans se faire toucher par une balle et sans marcher sur un bloc piégé.

## Prérequis
- Windows (le jeu utilise `windows.h` et `conio.h`)
- Compilateur GCC (MinGW) ou Code::Blocks
- Une console qui affiche l'UTF-8 avec une police comme *Consolas* ou *Lucida Console*

## Compiler et lancer
**Avec MinGW (ligne de commande)** :
```bash
make
snoopy.exe
```
ou, sans `make` :
```bash
gcc -std=c99 -Wall -o snoopy.exe main.c console.c niveau.c jeu.c affichage.c sauvegarde.c scores.c
snoopy.exe
```
**Avec Code::Blocks** : ouvrir `snoopy.cbp`, puis *Build and run* (F9).

Le dossier `niveaux/` doit rester **à côté de l'exécutable**. `make clean` supprime les fichiers compilés.

## Touches
| Touche | Action |
|---|---|
| Flèches | Déplacer Snoopy (sans ENTRÉE) |
| ESPACE | Casser le bloc cassable devant Snoopy |
| P | Pause / reprise |
| S | Sauvegarder la partie et revenir au menu |
| Q ou ÉCHAP | Abandonner (confirmer avec O) |

## Menu
1. Règles du jeu · 2. Nouvelle partie (niveau 1) · 3. Charger une partie · 4. Niveau par mot de passe · 5. Scores · 6. Quitter

## Règles
- 3 vies au départ. Le niveau recommence si le temps est écoulé, si une balle touche Snoopy ou s'il touche un bloc piégé. Plus de vie : GAME OVER.
- Les balles se déplacent en diagonale, rebondissent sur les bords du plateau et **traversent** les obstacles (jusqu'à 2 balles).
- **Score** d'un niveau = temps restant (secondes) × 100 ; les scores s'additionnent et sont enregistrés dans `scores.txt` à la fin de la partie (saisie du nom).

## Les éléments du plateau (10 lignes × 20 colonnes)
| Symbole | Élément | Comportement |
|:-:|---|---|
| ☻ | Snoopy | vous |
| ♪ | Oiseau | à récupérer (4 par niveau) |
| ○ | Balle | à éviter |
| █ | Mur | indestructible, immobile |
| ▒ | Bloc cassable | se casse avec ESPACE |
| ■ | Bloc poussable | se pousse d'une case, **une seule fois** |
| ► | Bloc flèche | poussé, il glisse jusqu'au prochain obstacle |
| ▼ | Bloc piégé | mortel au contact |
| ▓ / ▫ | Bloc clignotant | visible (bloquant) / caché (traversable), change toutes les 2,5 s |

## Niveaux et mots de passe
| Niveau | Mot de passe (sans casse) | Nouveauté | Balles |
|:-:|---|---|:-:|
| 1 | `SNOOPY` | blocs cassables et murs | 1 |
| 2 | `WOODSTOCK` | blocs poussables | 1 |
| 3 | `CHARLIE` | blocs piégés et flèches | 1 |
| 4 | `LUCY` | blocs clignotants | 2 |

Le mot de passe du niveau suivant est affiché à la fin de chaque niveau.

## Sauvegarde
La touche **S** demande un nom de fichier, enregistre la partie (niveau, vies, score, temps, positions, décor restant, blocs poussés) et revient au menu. Elle se reprend avec *Charger une partie*.

## Contenu du projet
```
config.h        constantes : dimensions, temps, touches, symboles, couleurs
console.h/.c    console Windows : clavier, couleurs, curseur, temps
niveau.h/.c     chargement des niveaux et mots de passe
jeu.h/.c        boucle de jeu, déplacements, balles, vies, score
affichage.h/.c  menu, règles, plateau, écrans de fin
sauvegarde.h/.c sauvegarde et chargement d'une partie
scores.h/.c     enregistrement des scores
main.c          programme principal et menu
niveaux/        niveau1.txt à niveau4.txt
Makefile,
```

## Créer ou modifier un niveau
Fichier texte `niveaux/niveauN.txt` : une ligne `MOTDEPASSE XXXX`, puis 10 lignes de 20 chiffres :
`0` vide · `1` cassable · `2` flèche · `3` piège · `4` mur · `5` clignotant · `6` poussable · `7` Snoopy (un seul) · `8` balle (2 maximum) · `9` oiseau.
Pour ajouter un niveau, augmenter `MAX_NIVEAUX` dans `config.h`.

## Changer l'apparence
Tous les symboles (`SYM_*`) et couleurs (`COUL_*`) sont dans `config.h` : modifier ce fichier suffit.
