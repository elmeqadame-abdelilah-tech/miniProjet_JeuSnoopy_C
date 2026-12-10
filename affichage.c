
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

    /* Snoopy est affiché au-dessus du décor. */
    if (n->snoopyLig == lig && n->snoopyCol == col) {
        *sym = SYM_SNOOPY;
        *couleur = COUL_SNOOPY;
        return;
    }

    /* Afficher le contenu de la case. */
    switch (n->grille[lig][col]) {
        case BLOC_INVINCIBLE:
            *sym = SYM_INVINCIBLE;
            *couleur = COUL_INVINCIBLE;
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

/* Afficher le nombre d'oiseaux récupérés. */
static void afficher_statistiques(const Partie *p)
{
    const Niveau *n = &p->niv;

    console_curseur(MARGE_GAUCHE, LIGNE_PLATEAU + LIGNES + 3);

    printf("Oiseaux : ");

    console_couleur(COUL_OISEAU);
    printf("%d/%d", NB_OISEAUX - n->oiseauxRestants, NB_OISEAUX);

    console_couleur(COUL_TEXTE);
    console_effacer_fin_ligne();
}

/* Afficher la légende et les touches sous le plateau. */
static void afficher_aide(void)
{
    console_curseur(MARGE_GAUCHE, LIGNE_MESSAGE + 2);

    ecrire(COUL_OISEAU, SYM_OISEAU);
    printf(" oiseau  ");

    ecrire(COUL_INVINCIBLE, SYM_INVINCIBLE);
    printf(" mur  ");

    console_effacer_fin_ligne();

    console_curseur(MARGE_GAUCHE, LIGNE_MESSAGE + 3);
    ecrire(GRIS, "Fleches : bouger   Q : quitter");

    console_effacer_fin_ligne();
}

/* Afficher le plateau complet sans effacer l'écran. */
void affichage_plateau(const Partie *p)
{
    console_curseur(0, 0);

    ecrire(COUL_TITRE, "  LA REVANCHE DE SNOOPY");

    console_effacer_fin_ligne();

    afficher_grille(p);
    afficher_statistiques(p);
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

/* Afficher une erreur et attendre une touche. */
void affichage_erreur(const char *texte)
{
    printf("\n");
    ecrire(ROUGE_CLAIR, "  Erreur : ");
    printf("%s\n", texte);

    attendre_retour();
}