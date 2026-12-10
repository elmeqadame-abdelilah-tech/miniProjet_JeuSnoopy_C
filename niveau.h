
/* ============================================================================
 * niveau.h - Représentation et gestion des niveaux
 * ==========================================================================*/

#ifndef NIVEAU_H
#define NIVEAU_H

#include "config.h"

/* Informations d'un niveau. */
typedef struct {
    int grille[LIGNES][COLONNES];

    int snoopyLig;
    int snoopyCol;

    int oiseauxRestants;

} Niveau;

/* Construire le chemin du fichier. */
void niveau_nom_fichier(int numero, char *chemin, int taille);

/* Charger un niveau depuis son fichier texte. */
int niveau_charger(int numero, Niveau *niv);

/* Vérifier une position dans la grille. */
int niveau_dans_grille(int lig, int col);

/* Compter les oiseaux dans la grille. */
int niveau_compter_oiseaux(const Niveau *niv);

#endif
