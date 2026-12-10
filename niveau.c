
/* ============================================================================
 * niveau.c - Chargement et gestion des niveaux
 * ==========================================================================*/

#include <stdio.h>
#include <string.h>
#include <ctype.h>

#include "niveau.h"

/* Construire le chemin du fichier d'un niveau. */
void niveau_nom_fichier(int numero, char *chemin, int taille)
{
    snprintf(chemin, (size_t)taille, "%sniveau%d.txt",
             DOSSIER_NIVEAUX, numero);
}

/* Vérifier qu'une position appartient à la grille. */
int niveau_dans_grille(int lig, int col)
{
    return lig >= 0 && lig < LIGNES &&
           col >= 0 && col < COLONNES;
}

/* Compter les oiseaux présents dans la grille. */
int niveau_compter_oiseaux(const Niveau *niv)
{
    int l, c, total = 0;

    for (l = 0; l < LIGNES; l++) {
        for (c = 0; c < COLONNES; c++) {
            if (niv->grille[l][c] == ID_OISEAU)
                total++;
        }
    }

    return total;
}

/* Lire le mot de passe au début du fichier. */
static int lire_entete(FILE *f, char *mdp, int taille)
{
    char cle[64];
    char valeur[64];

    if (fscanf(f, "%63s %63s", cle, valeur) != 2)
        return 0;

    if (strcmp(cle, "MOTDEPASSE") != 0)
        return 0;

    snprintf(mdp, (size_t)taille, "%s", valeur);

    return 1;
}

/* Lire le mot de passe d'un niveau. */
int niveau_lire_mot_de_passe(int numero, char *mdp, int taille)
{
    char chemin[TAILLE_CHEMIN];
    FILE *f;
    int resultat;

    niveau_nom_fichier(numero, chemin, sizeof chemin);

    f = fopen(chemin, "r");
    if (f == NULL)
        return 0;

    resultat = lire_entete(f, mdp, taille);

    fclose(f);
    return resultat;
}

/* Indiquer si cet identifiant de case est géré par cette version du jeu.
 * (Les niveaux sont ainsi refusés plutôt que mal affichés.) */
static int identifiant_gere(int valeur)
{
    switch (valeur) {
        case CASE_VIDE:
        case BLOC_INVINCIBLE:
        case ID_SNOOPY:
        case ID_OISEAU:
        case ID_BALLE:
        case BLOC_CASSABLE:
        case BLOC_FLECHE:
        case BLOC_PIEGE:
        case BLOC_POUSSABLE:
            return 1;

        default:
            return 0;
    }
}

/* Charger la grille et les positions de Snoopy et des balles. */
int niveau_charger(int numero, Niveau *niv)
{
    char chemin[TAILLE_CHEMIN];
    FILE *f;
    int l, c, valeur;

    memset(niv, 0, sizeof *niv);

    niveau_nom_fichier(numero, chemin, sizeof chemin);

    f = fopen(chemin, "r");
    if (f == NULL)
        return 0;

    /* Lire le mot de passe */
    if (!lire_entete(f, niv->motDePasse, TAILLE_MDP)) {
        fclose(f);
        return 0;
    }

    /* Lire les cases de la grille */
    for (l = 0; l < LIGNES; l++) {
        for (c = 0; c < COLONNES; c++) {

            if (fscanf(f, "%d", &valeur) != 1 ||
                !identifiant_gere(valeur) ||
                valeur < 0 || valeur > 9) {
                fclose(f);
                return 0;
            }

            /* Position de Snoopy */
            if (valeur == ID_SNOOPY) {
                niv->snoopyLig = l;
                niv->snoopyCol = c;
                valeur = CASE_VIDE;
            }

            /* Position d'une balle */
            else if (valeur == ID_BALLE) {
                if (niv->nbBalles >= MAX_BALLES) {
                    fclose(f);
                    return 0;
                }

                Balle *b = &niv->balles[niv->nbBalles];

                b->lig = l;
                b->col = c;
                b->dlig = 1;
                b->dcol = 1;

                niv->nbBalles++;
                valeur = CASE_VIDE;
            }

            niv->grille[l][c] = valeur;
        }
    }

    fclose(f);

    /* Initialiser la direction de Snoopy. */
    niv->dirLig = 0;
    niv->dirCol = 1;

    /* Compter les oiseaux du niveau. */
    niv->oiseauxRestants = niveau_compter_oiseaux(niv);

    return 1;
}

/* Retourner le nombre de niveaux disponibles. */
int niveau_nombre_disponibles(void)
{
    return MAX_NIVEAUX;
}

/* Comparer deux mots de passe sans tenir compte des majuscules. */
static int egales_sans_casse(const char *a, const char *b)
{
    while (*a && *b) {
        if (tolower((unsigned char)*a) !=
            tolower((unsigned char)*b))
            return 0;

        a++;
        b++;
    }

    return *a == *b;
}

/* Trouver le numéro d'un niveau grâce à son mot de passe. */
int niveau_trouver_par_mot_de_passe(const char *mdp)
{
    char motDePasse[TAILLE_MDP];
    int i;

    for (i = 1; i <= niveau_nombre_disponibles(); i++) {
        if (niveau_lire_mot_de_passe(i, motDePasse,
                                     sizeof motDePasse) &&
            egales_sans_casse(motDePasse, mdp))
            return i;
    }

    return 0;
}