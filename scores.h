
#ifndef SCORES_H
#define SCORES_H

#include "config.h"

/* Ajoute un score dans le fichier.
 * Retourne 1 si l'enregistrement réussit, 0 sinon. */
int scores_ajouter(const char *nom, long score);

#endif
