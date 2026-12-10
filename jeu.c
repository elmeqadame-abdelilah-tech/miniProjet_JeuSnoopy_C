
/* ============================================================================
 * jeu.c - Gestion du jeu : déplacements, blocs, balles, vies et chronomètre.
 * ==========================================================================*/

#include <stdio.h>
#include <string.h>

#include "jeu.h"
#include "console.h"
#include "affichage.h"
typedef enum {
    FIN_VICTOIRE,
    FIN_MORT,
    FIN_ABANDON
} FinNiveau;
/* --------------------------------------------------------- Fonctions de base */

/* Vérifier si une balle touche Snoopy. */
int jeu_snoopy_touche(const Partie *p)
{
    const Niveau *n = &p->niv;
    int i;

    for (i = 0; i < n->nbBalles; i++) {
        if (n->balles[i].lig == n->snoopyLig &&
            n->balles[i].col == n->snoopyCol)
            return 1;
    }

    return 0;
}

/* --------------------------------------------------------- Déplacements */

/* Déplacer Snoopy dans une direction. */
int jeu_deplacer_snoopy(Partie *p, int dlig, int dcol)
{
    Niveau *n = &p->niv;
    int nl = n->snoopyLig + dlig;
    int nc = n->snoopyCol + dcol;

    if (!niveau_dans_grille(nl, nc))
        return 0;

    switch (n->grille[nl][nc]) {

        case CASE_VIDE:
            break;

        case ID_OISEAU:
            n->grille[nl][nc] = CASE_VIDE;
            n->oiseauxRestants--;
            break;

        case BLOC_INVINCIBLE:
            return 0;

        default:
            return 0;
    }

    n->snoopyLig = nl;
    n->snoopyCol = nc;

    if (jeu_snoopy_touche(p)) {
        p->message = "Snoopy s'est jete sur la balle !";
        return 1;
    }

    return 0;
}

/* Déplacer les balles et les faire rebondir sur les bords. */
void jeu_deplacer_balles(Partie *p)
{
    Niveau *n = &p->niv;
    int i;

    for (i = 0; i < n->nbBalles; i++) {
        Balle *b = &n->balles[i];

        if (b->lig + b->dlig < 0 ||
            b->lig + b->dlig >= LIGNES)
            b->dlig = -b->dlig;

        if (b->col + b->dcol < 0 ||
            b->col + b->dcol >= COLONNES)
            b->dcol = -b->dcol;

        b->lig += b->dlig;
        b->col += b->dcol;
    }
}

/* --------------------------------------------------------- Préparation */

/* Charger un niveau et initialiser ses paramètres. */
int jeu_preparer_niveau(Partie *p, int numero)
{
    if (!niveau_charger(numero, &p->niv))
        return 0;

    p->numNiveau = numero;
    p->tempsRestantMs = TEMPS_NIVEAU_MS;
    p->enPause = 0;
    p->chronoBalleMs = 0;
    p->message = NULL;

    return 1;
}

/* --------------------------------------------------------- Gestion clavier */

/* Traiter une touche.
 * Retourne 1 si le niveau doit se terminer. */
static int traiter_touche(Partie *p, int touche,
                          int *redessiner, FinNiveau *fin)
{
    int mort = 0;

    if (touche == TOUCHE_PAUSE) {
        p->enPause = !p->enPause;
    }

    else if (touche == TOUCHE_QUITTER || touche == TOUCHE_ECHAP) {
        int rep;

        affichage_message("Abandonner la partie ? (O/N)", JAUNE);
        rep = console_attendre_touche();

        if (rep == 'o' || rep == 'y') {
            *fin = FIN_ABANDON;
            return 1;
        }
    }

    else if (!p->enPause) {
        switch (touche) {
            case TOUCHE_HAUT:
                mort = jeu_deplacer_snoopy(p, -1, 0);
                break;

            case TOUCHE_BAS:
                mort = jeu_deplacer_snoopy(p, 1, 0);
                break;

            case TOUCHE_GAUCHE:
                mort = jeu_deplacer_snoopy(p, 0, -1);
                break;

            case TOUCHE_DROITE:
                mort = jeu_deplacer_snoopy(p, 0, 1);
                break;

        }

        if (mort) {
            *fin = FIN_MORT;
            return 1;
        }

        if (p->niv.oiseauxRestants <= 0) {
            *fin = FIN_VICTOIRE;
            return 1;
        }
    }

    *redessiner = 1;
    return 0;
}

/* --------------------------------------------------------- Mise à jour */

/* Mettre à jour le temps, le bloc clignotant et les balles.
 * Retourne 1 si Snoopy meurt. */
static int mettre_a_jour_jeu(Partie *p, long dt, int *redessiner)
{
    /* Temps restant */
    p->tempsRestantMs -= dt;

    if (p->tempsRestantMs <= 0) {
        p->tempsRestantMs = 0;
        p->message = "Temps ecoule !";
        return 1;
    }

    /* Déplacement des balles */
    p->chronoBalleMs += dt;

    while (p->chronoBalleMs >= VITESSE_BALLE_MS) {
        p->chronoBalleMs -= VITESSE_BALLE_MS;

        jeu_deplacer_balles(p);
        *redessiner = 1;

        if (jeu_snoopy_touche(p)) {
            p->message = "Snoopy a ete touche par la balle !";
            return 1;
        }
    }

    return 0;
}

/* --------------------------------------------------------- Boucle du niveau */

/* Jouer le niveau jusqu'à sa fin. */
static FinNiveau jouer_niveau(Partie *p)
{
    unsigned long avant = console_millis();
    unsigned long dernierAffichage = 0;
    int redessiner = 1;

    console_effacer();
    console_vider_clavier();

    p->message = "Recuperez les 4 oiseaux !";

    for (;;) {
        unsigned long maintenant = console_millis();
        long dt = (long)(maintenant - avant);
        int touche;

        avant = maintenant;

        /* 1. Lire les touches */
        while ((touche = console_lire_touche()) != TOUCHE_AUCUNE) {
            FinNiveau fin;

            if (traiter_touche(p, touche, &redessiner, &fin))
                return fin;
        }

        /* 2. Mettre à jour le jeu */
        if (!p->enPause &&
            mettre_a_jour_jeu(p, dt, &redessiner))
            return FIN_MORT;

        /* 3. Afficher le plateau */
        if (redessiner ||
            maintenant - dernierAffichage >= RAFRAICHISSEMENT_MS) {
            affichage_plateau(p);
            dernierAffichage = maintenant;
            redessiner = 0;
        }

        console_pause_ms(TICK_MS);
    }
}

/* --------------------------------------------------------- Fin de partie */

/* Afficher le résultat de la partie. */
static void terminer_partie(int victoire)
{
    affichage_fin_partie(victoire);

    printf("       Appuyez sur une touche pour quitter...");
    console_attendre_touche();
}

/* Gérer la perte d'une vie.
 * Retourne 1 si la partie doit s'arrêter. */
static int traiter_mort(Partie *p)
{
    char texte[128];

    p->vies--;

    affichage_plateau(p);

    snprintf(texte, sizeof texte, "%s  Vies restantes : %d",
             p->message ? p->message : "Perdu !", p->vies);

    affichage_message(texte, ROUGE_CLAIR);
    console_pause_ms(DUREE_MESSAGE_MS);

    if (p->vies <= 0) {
        terminer_partie(0);
        return 1;
    }

    if (!jeu_preparer_niveau(p, p->numNiveau)) {
        affichage_erreur("niveau introuvable.");
        return 1;
    }

    return 0;
}

/* Gérer la victoire du niveau (version 2 : un seul niveau).
 * Retourne 1 si la partie doit s'arrêter. */
static int traiter_victoire(Partie *p)
{
    affichage_plateau(p);
    affichage_message("Les 4 oiseaux sont sauves !", VERT_CLAIR);
    console_pause_ms(900);

    terminer_partie(1);
    return 1;
}

/* --------------------------------------------------------- Enchaînement */

/* Boucle principale d'une partie. */
static void boucle_partie(Partie *p)
{
    for (;;) {
        FinNiveau fin = jouer_niveau(p);

        if (fin == FIN_ABANDON)
            return;

        if (fin == FIN_MORT) {
            if (traiter_mort(p))
                return;

            continue;
        }

        if (fin == FIN_VICTOIRE) {
            if (traiter_victoire(p))
                return;
        }
    }
}

/* --------------------------------------------------------- Fonctions publiques */

/* Commencer une nouvelle partie. */
void jeu_nouvelle_partie(int numero)
{
    Partie p;

    memset(&p, 0, sizeof p);

    p.vies = VIES_INITIALES;

    if (!jeu_preparer_niveau(&p, numero)) {
        console_effacer();
        affichage_erreur(
            "impossible de charger le niveau (dossier 'niveaux' absent ?)."
        );
        return;
    }

    boucle_partie(&p);
}
