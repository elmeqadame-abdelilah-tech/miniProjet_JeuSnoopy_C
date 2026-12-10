
/* sauvegarde.c - Sauvegarde et chargement d'une partie */

#include <stdio.h>
#include <string.h>
#include "sauvegarde.h"

#define ENTETE_SAUVEGARDE "SNOOPY_SAUVEGARDE_V2"

/* Écrire une sauvegarde. */
int sauvegarde_ecrire(const Partie *p, const char *nomFichier)
{
    FILE *f = fopen(nomFichier, "w");
    const Niveau *n = &p->niv;
    int l, c, i;

    if (f == NULL)
        return 0;

    fprintf(f, "%s\n", ENTETE_SAUVEGARDE);
    fprintf(f, "NIVEAU %d\n", p->numNiveau);
    fprintf(f, "VIES %d\n", p->vies);
    fprintf(f, "SCORE %ld\n", p->score);
    fprintf(f, "TEMPS_MS %ld\n", p->tempsRestantMs);

    fprintf(f, "SNOOPY %d %d %d %d\n",
            n->snoopyLig, n->snoopyCol, n->dirLig, n->dirCol);

    fprintf(f, "BLOC5 %d %ld\n",
            p->blocs5Visibles, p->chronoBloc5Ms);

    fprintf(f, "BALLE %ld\n", p->chronoBalleMs);
    fprintf(f, "BALLES %d\n", n->nbBalles);

    for (i = 0; i < n->nbBalles; i++) {
        fprintf(f, "%d %d %d %d\n",
                n->balles[i].lig, n->balles[i].col,
                n->balles[i].dlig, n->balles[i].dcol);
    }

    fprintf(f, "GRILLE\n");

    for (l = 0; l < LIGNES; l++) {
        for (c = 0; c < COLONNES; c++)
            fprintf(f, "%d ", n->grille[l][c]);

        fprintf(f, "\n");
    }

    fprintf(f, "POUSSES\n");

    for (l = 0; l < LIGNES; l++) {
        for (c = 0; c < COLONNES; c++)
            fprintf(f, "%d ", n->dejaPousse[l][c]);

        fprintf(f, "\n");
    }

    return fclose(f) == 0;
}

/* Lire une valeur précédée d'un mot-clé. */
static int lire_valeur(FILE *f, const char *motAttendu, long *valeur)
{
    char mot[64];

    return fscanf(f, "%63s %ld", mot, valeur) == 2
           && strcmp(mot, motAttendu) == 0;
}

/* Lire une matrice. */
static int lire_matrice(FILE *f, const char *entete,
                        int matrice[LIGNES][COLONNES])
{
    char mot[64];
    int l, c;

    if (fscanf(f, "%63s", mot) != 1 || strcmp(mot, entete) != 0)
        return 0;

    for (l = 0; l < LIGNES; l++) {
        for (c = 0; c < COLONNES; c++) {
            if (fscanf(f, "%d", &matrice[l][c]) != 1)
                return 0;
        }
    }

    return 1;
}

/* Lire toutes les données d'une sauvegarde. */
static int lire_donnees(FILE *f, Partie *p)
{
    Niveau *n = &p->niv;
    char mot[64];
    long valeur;
    int i;

    if (fscanf(f, "%63s", mot) != 1 ||
        strcmp(mot, ENTETE_SAUVEGARDE) != 0)
        return 0;

    if (!lire_valeur(f, "NIVEAU", &valeur))
        return 0;
    p->numNiveau = (int)valeur;

    if (!lire_valeur(f, "VIES", &valeur))
        return 0;
    p->vies = (int)valeur;

    if (!lire_valeur(f, "SCORE", &p->score))
        return 0;

    if (!lire_valeur(f, "TEMPS_MS", &p->tempsRestantMs))
        return 0;

    if (fscanf(f, "%63s %d %d %d %d", mot,
               &n->snoopyLig, &n->snoopyCol,
               &n->dirLig, &n->dirCol) != 5 ||
        strcmp(mot, "SNOOPY") != 0)
        return 0;

    if (fscanf(f, "%63s %d %ld", mot,
               &p->blocs5Visibles, &p->chronoBloc5Ms) != 3 ||
        strcmp(mot, "BLOC5") != 0)
        return 0;

    if (!lire_valeur(f, "BALLE", &p->chronoBalleMs))
        return 0;

    if (!lire_valeur(f, "BALLES", &valeur))
        return 0;

    if (valeur < 0 || valeur > MAX_BALLES)
        return 0;

    n->nbBalles = (int)valeur;

    for (i = 0; i < n->nbBalles; i++) {
        Balle *b = &n->balles[i];

        if (fscanf(f, "%d %d %d %d",
                   &b->lig, &b->col, &b->dlig, &b->dcol) != 4)
            return 0;

        if (!niveau_dans_grille(b->lig, b->col))
            return 0;
    }

    if (!lire_matrice(f, "GRILLE", n->grille))
        return 0;

    if (!lire_matrice(f, "POUSSES", n->dejaPousse))
        return 0;

    if (p->numNiveau < 1 ||
        p->numNiveau > MAX_NIVEAUX ||
        p->vies < 1 ||
        p->tempsRestantMs <= 0 ||
        !niveau_dans_grille(n->snoopyLig, n->snoopyCol))
        return 0;

    return 1;
}

/* Charger une partie sauvegardée. */
int sauvegarde_lire(Partie *p, const char *nomFichier)
{
    FILE *f = fopen(nomFichier, "r");
    int ok;

    if (f == NULL)
        return 0;

    memset(p, 0, sizeof *p);

    ok = lire_donnees(f, p);
    fclose(f);

    if (!ok)
        return 0;

    p->niv.oiseauxRestants = niveau_compter_oiseaux(&p->niv);
    p->nbNiveaux = niveau_nombre_disponibles();

    if (!niveau_lire_mot_de_passe(
            p->numNiveau, p->niv.motDePasse, TAILLE_MDP)) {
        p->niv.motDePasse[0] = '\0';
    }

    p->enPause = 0;
    p->message = NULL;

    return 1;
}