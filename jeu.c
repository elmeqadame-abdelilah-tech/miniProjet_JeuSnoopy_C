/* ============================================================================
 * jeu.c - Gestion du jeu : déplacements de Snoopy et boucle de la partie.
 * ==========================================================================*/

#include <stdio.h>
#include <string.h>

#include "jeu.h"
#include "console.h"
#include "affichage.h"

/* --------------------------------------------------------- Déplacements */

/* Déplacer Snoopy d'une case dans une direction.
 * Snoopy avance sur une case vide ou sur un oiseau (qu'il récupère) ;
 * il est arrêté par un mur et par les bords du plateau. */
void jeu_deplacer_snoopy(Partie *p, int dlig, int dcol)
{
    Niveau *n = &p->niv;
    int nl = n->snoopyLig + dlig;
    int nc = n->snoopyCol + dcol;

    if (!niveau_dans_grille(nl, nc))
        return;

    switch (n->grille[nl][nc]) {

        case CASE_VIDE:
            break;

        case ID_OISEAU:
            n->grille[nl][nc] = CASE_VIDE;
            n->oiseauxRestants--;
            break;

        default:
            return;
    }

    n->snoopyLig = nl;
    n->snoopyCol = nc;
}

/* --------------------------------------------------------- Préparation */

/* Charger un niveau et initialiser la partie. */
int jeu_preparer_niveau(Partie *p, int numero)
{
    if (!niveau_charger(numero, &p->niv))
        return 0;

    p->numNiveau = numero;

    return 1;
}

/* --------------------------------------------------------- Partie */

/* Commencer une nouvelle partie.
 * Version 1 : le jeu est "au tour par tour" : l'écran n'est redessiné
 * qu'après une touche, il n'y a ni chronomètre ni ennemi. */
void jeu_nouvelle_partie(int numero)
{
    Partie p;
    int fini = 0;

    memset(&p, 0, sizeof p);

    if (!jeu_preparer_niveau(&p, numero)) {
        console_effacer();
        affichage_erreur(
            "impossible de charger le niveau (dossier 'niveaux' absent ?)."
        );
        return;
    }

    console_effacer();
    console_vider_clavier();

    while (!fini) {
        int touche;

        affichage_plateau(&p);
        touche = console_attendre_touche();

        switch (touche) {
            case TOUCHE_HAUT:
                jeu_deplacer_snoopy(&p, -1, 0);
                break;

            case TOUCHE_BAS:
                jeu_deplacer_snoopy(&p, 1, 0);
                break;

            case TOUCHE_GAUCHE:
                jeu_deplacer_snoopy(&p, 0, -1);
                break;

            case TOUCHE_DROITE:
                jeu_deplacer_snoopy(&p, 0, 1);
                break;

            case TOUCHE_QUITTER:
            case TOUCHE_ECHAP:
                fini = 1;
                break;
        }

        if (!fini && p.niv.oiseauxRestants <= 0) {
            affichage_plateau(&p);
            affichage_message(
                "Bravo ! Les 4 oiseaux sont sauves !  (appuyez sur une touche)",
                VERT_CLAIR
            );
            console_attendre_touche();
            fini = 1;
        }
    }
}