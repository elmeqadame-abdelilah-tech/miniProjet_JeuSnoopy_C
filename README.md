
# La revanche de Snoopy — Projet C ING3

Snoopy doit récupérer les **4 oiseaux** de chaque niveau en moins de **120 secondes**, sans se faire toucher par la balle et sans toucher les blocs piégés.

Le jeu fonctionne entièrement en **mode console sous Windows**, sans graphisme.

## 1. Compiler et lancer

**Windows (Code::Blocks)** : ouvrir `snoopy.cbp`, puis *Build and run* (F9).

Le dossier `niveaux/` doit se trouver à côté des sources.

**Windows (ligne de commande MinGW)** :

```bash
gcc -std=c99 -Wall -o snoopy.exe main.c console.c niveau.c jeu.c affichage.c sauvegarde.c scores.c
snoopy.exe
```

L'affichage utilise les caractères de la page de code CP850.

## 2. Touches

| Touche | Action |
|---|---|
| Flèches directionnelles | Déplacer Snoopy sans appuyer sur ENTRÉE |
| C | Casser le bloc cassable devant Snoopy |
| P | Mettre en pause ou reprendre le jeu |
| S | Sauvegarder la partie puis revenir au menu |
| Q ou ÉCHAP | Abandonner et revenir au menu |

## 3. Niveaux et mots de passe

| Niveau | Mot de passe | Nouveauté introduite | Balles |
|---|---|---|---|
| 1 | `SNOOPY` | Blocs cassables (1) et murs invincibles (4) | 1 |
| 2 | `WOODSTOCK` | Blocs à pousser case par case (6) | 1 |
| 3 | `CHARLIE` | Blocs piégés (3) et blocs flèches à déplacement automatique (2) | 1 |
| 4 | `LUCY` | Blocs disparition/apparition (5) | 2 |

Le mot de passe n'est pas sensible à la casse.

Chaque niveau est enregistré dans un fichier texte situé dans le dossier `niveaux/`.

### Format d'un fichier niveau

```text
MOTDEPASSE SNOOPY
9 0 1 0 0 ... (20 chiffres)
...           (10 lignes)
```

| Chiffre | Élément | Affichage |
|---|---|---|
| 0 | Case vide | `·` |
| 1 | Bloc cassable | `♠` |
| 2 | Bloc flèche à déplacement automatique | `→` |
| 3 | Bloc piégé | `♣` |
| 4 | Bloc invincible | `☼` |
| 5 | Bloc disparition/apparition | `◘` / `░` |
| 6 | Bloc poussable case par case | `▬` |
| 7 | Snoopy | `☺` |
| 8 | Balle | `♂` |
| 9 | Oiseau | `♫` |

Le plateau contient **10 lignes et 20 colonnes**.

## 4. Règles du jeu

- Le menu propose les règles, une nouvelle partie, le chargement d'une partie sauvegardée, l'accès à un niveau par mot de passe, les scores et la sortie du jeu.
- Le joueur commence avec **3 vies**.
- Chaque niveau doit être terminé en moins de **120 secondes**.
- Si le temps est écoulé, si une balle touche Snoopy ou si Snoopy touche un bloc piégé, une vie est perdue et le niveau recommence.
- Lorsque toutes les vies sont perdues, l'écran GAME OVER apparaît puis le joueur revient au menu.
- Snoopy se déplace d'une case dans les quatre directions.
- Snoopy ne peut pas sortir du plateau ni traverser les obstacles.
- Les balles se déplacent en diagonale à vitesse fixe, rebondissent uniquement sur les bords du plateau et traversent les obstacles.
- Il peut y avoir jusqu'à deux balles dans un niveau.
- Le bloc cassable peut être détruit avec la touche C.
- Le bloc poussable case par case ne peut être déplacé qu'une seule fois dans une direction donnée.
- Le bloc flèche glisse dans le sens de la poussée jusqu'à rencontrer un obstacle.
- Les blocs disparition/apparition changent d'état toutes les 2,5 secondes.
- Snoopy doit récupérer les quatre oiseaux pour terminer le niveau.

## 5. Chronomètre et score

- Chaque niveau dispose de **120 secondes**.
- Le temps restant est affiché en secondes.
- Le score d'un niveau est calculé selon la formule :

  `Score du niveau = Temps restant × 100`

- Les scores des différents niveaux sont additionnés.
- Les scores sont enregistrés dans le fichier `scores.txt`.
- À la fin d'un niveau, le score obtenu est affiché.
- Le niveau suivant est ensuite chargé et son mot de passe est communiqué au joueur.

## 6. Sauvegarde et chargement

Le joueur peut sauvegarder sa partie à tout moment avec la touche **S**.

La sauvegarde contient notamment :

- Le numéro du niveau actuel.
- Le nombre de vies restantes.
- Le score actuel.
- Le temps restant.
- La position et la direction de Snoopy.
- La position et la direction des balles.
- L'état des blocs disparition/apparition.
- Le décor restant.
- Les blocs déjà poussés.

Après la sauvegarde, le joueur revient au menu principal et peut charger sa partie ultérieurement.

## 7. Conception du projet

### Organisation modulaire

| Module | Rôle |
|---|---|
| `config.h` | Constantes : dimensions, temps, vies, vitesse, touches, couleurs et caractères |
| `console.h/.c` | Gestion de la console Windows : clavier, couleurs, curseur et temps |
| `niveau.h/.c` | Structure `Niveau`, chargement des fichiers et gestion des mots de passe |
| `jeu.h/.c` | Structure `Partie`, boucle de jeu, déplacements, balles, vies et score |
| `affichage.h/.c` | Menu, règles, affichage du plateau et écrans de fin |
| `sauvegarde.h/.c` | Enregistrement et chargement d'une partie |
| `scores.h/.c` | Enregistrement et affichage des scores |
| `main.c` | Programme principal et menu |

### Structures de données

```c
typedef struct {
    int lig, col, dlig, dcol;
} Balle;

typedef struct {
    int grille[LIGNES][COLONNES];
    int dejaPousse[LIGNES][COLONNES];
    int snoopyLig, snoopyCol, dirLig, dirCol;
    Balle balles[MAX_BALLES];
    int nbBalles;
    int oiseauxRestants;
    char motDePasse[TAILLE_MDP];
} Niveau;

typedef struct {
    Niveau niv;
    int numNiveau, nbNiveaux, vies;
    long score, tempsRestantMs;
    int enPause, blocs5Visibles;
    long chronoBloc5Ms, chronoBalleMs;
    const char *message;
} Partie;
```

### Algorithme de la boucle de jeu (`jouer_niveau`)

```text
tant que vrai :
    calculer le temps écoulé depuis le tour précédent

    pour chaque touche en attente :
        P -> inverser la pause
        S -> sauvegarder et quitter
        Q ou ÉCHAP -> abandonner
        sinon si le jeu n'est pas en pause :
            déplacer Snoopy ou casser un bloc

            si Snoopy meurt :
                retourner MORT

            si les 4 oiseaux sont récupérés :
                retourner VICTOIRE

    si le jeu n'est pas en pause :
        diminuer le temps restant

        si le temps est écoulé :
            retourner MORT

        faire basculer les blocs 5 toutes les 2,5 secondes

        faire avancer les balles à vitesse fixe

        si une balle touche Snoopy :
            retourner MORT

    réafficher le plateau si nécessaire
```

### Déplacement de Snoopy selon la case visée

| Case visée | Effet |
|---|---|
| Vide | Snoopy avance |
| Oiseau | L'oiseau est récupéré et Snoopy avance |
| Piège | Snoopy perd une vie |
| Bloc cassable | Snoopy est bloqué |
| Bloc invincible | Snoopy est bloqué |
| Bloc 5 visible | Snoopy est bloqué |
| Bloc 6 | Le bloc est poussé d'une case s'il n'a jamais été poussé et si la case suivante est libre |
| Bloc 2 | Le bloc glisse jusqu'au prochain obstacle et Snoopy prend sa place |

Les prototypes des fonctions, avec leurs paramètres IN/OUT, sont commentés dans chaque fichier `.h`.

## 8. Répartition du travail (équipe de 4)

- **Membre 1 :** `console`, `main` (menu) et niveau 1.
- **Membre 2 :** `niveau`, `affichage` et niveau 2.
- **Membre 3 :** `jeu` (déplacements, blocs et balles) et niveau 3.
- **Membre 4 :** `sauvegarde`, `scores`, chronomètre/pause et niveau 4.
