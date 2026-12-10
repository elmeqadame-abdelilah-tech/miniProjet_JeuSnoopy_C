
/* ============================================================================
 * affichage.c - Affichage du plateau et des écrans
 * ==========================================================================*/

#include <stdio.h>

#include "affichage.h"
#include "console.h"

#define MARGE_GAUCHE  2
#define LIGNE_PLATEAU 2

/* ------------------------------------------------------------ Utilitaires */

/* Afficher un texte avec une couleur. */
static void ecrire(int couleur, const char *texte)
{
    console_couleur(couleur);
    printf("%s", texte);
    console_couleur(COUL_TEXTE);
}

/* Attendre une touche pour revenir au menu. */
static void attendre_retour(void)
{
    ecrire(GRIS, "\n  Appuyez sur une touche pour revenir...");

    console_vider_clavier();
    console_attendre_touche();
}

/* ------------------------------------------------------------ Plateau */

/* Définir le symbole et la couleur d'une case. */
static void definir_symbole(const Partie *p, int lig, int col,
                            const char **sym, int *couleur)
{
    const Niveau *n = &p->niv;
    int i;

    /* Les balles sont affichées en priorité. */
    for (i = 0; i < n->nbBalles; i++) {
        if (n->balles[i].lig == lig &&
            n->balles[i].col == col) {
            *sym = SYM_BALLE;
            *couleur = COUL_BALLE;
            return;
        }
    }

    /* Snoopy est affiché au-dessus du décor. */
    if (n->snoopyLig == lig && n->snoopyCol == col) {
        *sym = SYM_SNOOPY;
        *couleur = COUL_SNOOPY;
        return;
    }

    /* Afficher le contenu de la case. */
    switch (n->grille[lig][col]) {
        case BLOC_CASSABLE:
            *sym = SYM_CASSABLE;
            *couleur = COUL_CASSABLE;
            break;

        case BLOC_FLECHE:
            *sym = SYM_FLECHE;
            *couleur = COUL_FLECHE;
            break;

        case BLOC_PIEGE:
            *sym = SYM_PIEGE;
            *couleur = COUL_PIEGE;
            break;

        case BLOC_INVINCIBLE:
            *sym = SYM_INVINCIBLE;
            *couleur = COUL_INVINCIBLE;
            break;

        case BLOC_POUSSABLE:
            *sym = SYM_POUSSABLE;
            *couleur = n->dejaPousse[lig][col]
                     ? COUL_POUSSE : COUL_POUSSABLE;
            break;

        case ID_OISEAU:
            *sym = SYM_OISEAU;
            *couleur = COUL_OISEAU;
            break;

        default:
            *sym = SYM_VIDE;
            *couleur = COUL_VIDE;
            break;
    }
}

/* Afficher la grille du niveau. */
static void afficher_grille(const Partie *p)
{
    int lig, col;

    for (lig = 0; lig < LIGNES; lig++) {
        console_curseur(MARGE_GAUCHE, LIGNE_PLATEAU + lig);

        for (col = 0; col < COLONNES; col++) {
            const char *sym;
            int couleur;

            definir_symbole(p, lig, col, &sym, &couleur);

            console_couleur(couleur);
            printf("%s ", sym);
        }

        console_couleur(COUL_TEXTE);
    }
}

/* Afficher les vies, le temps et les oiseaux. */
static void afficher_statistiques(const Partie *p)
{
    const Niveau *n = &p->niv;
    long secondes = (p->tempsRestantMs + 999) / 1000;
    int i;

    console_curseur(MARGE_GAUCHE, LIGNE_PLATEAU + LIGNES + 3);

    printf("Vies : ");
    console_couleur(ROUGE_CLAIR);

    for (i = 0; i < p->vies; i++)
        printf("%s ", SYM_COEUR);

    console_couleur(COUL_TEXTE);

    printf("  Temps : ");

    console_couleur(BLANC);
    printf("%3ld s", secondes);

    console_couleur(COUL_TEXTE);
    printf("   Oiseaux : ");

    console_couleur(COUL_OISEAU);
    printf("%d/%d", NB_OISEAUX - n->oiseauxRestants, NB_OISEAUX);

    console_couleur(COUL_TEXTE);
    console_effacer_fin_ligne();
}

/* Afficher le message ou l'état de pause. */
static void afficher_etat(const Partie *p)
{
    console_curseur(MARGE_GAUCHE, LIGNE_MESSAGE);

    if (p->enPause) {
        ecrire(JAUNE, ">>> PAUSE <<<   (appuyez sur P pour reprendre)");
    } else if (p->message != NULL) {
        ecrire(BLANC, p->message);
    }

    console_effacer_fin_ligne();
}

/* Afficher la légende et les touches sous le plateau. */
static void afficher_aide(void)
{
    console_curseur(MARGE_GAUCHE, LIGNE_MESSAGE + 2);

    ecrire(COUL_OISEAU, SYM_OISEAU);
    printf(" oiseau  ");

    ecrire(COUL_BALLE, SYM_BALLE);
    printf(" balle  ");

    ecrire(COUL_CASSABLE, SYM_CASSABLE);
    printf(" cassable  ");

    ecrire(COUL_POUSSABLE, SYM_POUSSABLE);
    printf(" poussable  ");

    ecrire(COUL_FLECHE, SYM_FLECHE);
    printf(" fleche  ");

    ecrire(COUL_PIEGE, SYM_PIEGE);
    printf(" piege  ");

    ecrire(COUL_INVINCIBLE, SYM_INVINCIBLE);
    printf(" mur  ");

    console_effacer_fin_ligne();

    console_curseur(MARGE_GAUCHE, LIGNE_MESSAGE + 3);
    ecrire(GRIS,
           "Fleches : bouger   Espace : casser   P : pause   Q : quitter");

    console_effacer_fin_ligne();
}

/* Afficher le plateau complet sans effacer l'écran. */
void affichage_plateau(const Partie *p)
{
    console_curseur(0, 0);

    ecrire(COUL_TITRE, "  LA REVANCHE DE SNOOPY");

    printf("     Niveau %d/%d", p->numNiveau, p->nbNiveaux);
    console_effacer_fin_ligne();

    afficher_grille(p);
    afficher_statistiques(p);
    afficher_etat(p);
    afficher_aide();

    fflush(stdout);
}

/* ------------------------------------------------------------ Messages */

void affichage_message(const char *texte, int couleur)
{
    console_curseur(MARGE_GAUCHE, LIGNE_MESSAGE);

    ecrire(couleur, texte);

    console_effacer_fin_ligne();
    fflush(stdout);
}

/* ------------------------------------------------------------ Écrans de fin */

/* Afficher l'écran de fin de partie. */
void affichage_fin_partie(int victoire)
{
    console_effacer();

    if (victoire) {
        console_couleur(JAUNE);

        printf("\n\n");
        printf("    __     _____ ____ _____ ___ ___ ____  _____   _ \n");
        printf("    \\ \\   / /_ _/ ___|_   _/ _ \\_ _|  _ \\| ____| | |\n");
        printf("     \\ \\ / / | | |     | || | | | || |_) |  _|   | |\n");
        printf("      \\ V /  | | |___  | || |_| | ||  _ <| |___  |_|\n");
        printf("       \\_/  |___\\____| |_| \\___/___|_| \\_\\_____| (_)\n\n");

        console_couleur(COUL_TEXTE);
        printf("       Snoopy a sauve tous les oiseaux de tous les niveaux !\n\n");
    } else {
        console_couleur(ROUGE_CLAIR);

        printf("\n\n");
        printf("      ____    _    __  __ _____    _____     _______ ____  \n");
        printf("     / ___|  / \\  |  \\/  | ____|  / _ \\ \\   / / ____|  _ \\ \n");
        printf("    | |  _  / _ \\ | |\\/| |  _|   | | | \\ \\ / /|  _| | |_) |\n");
        printf("    | |_| |/ ___ \\| |  | | |___  | |_| |\\ V / | |___|  _ < \n");
        printf("     \\____/_/   \\_\\_|  |_|_____|  \\___/  \\_/  |_____|_| \\_\\\n\n");

        console_couleur(COUL_TEXTE);
        printf("       Snoopy n'a plus de vies...\n\n");
    }

    console_couleur(COUL_TEXTE);
    fflush(stdout);
}

/* Afficher une erreur et attendre une touche. */
void affichage_erreur(const char *texte)
{
    printf("\n");
    ecrire(ROUGE_CLAIR, "  Erreur : ");
    printf("%s\n", texte);

    attendre_retour();
}