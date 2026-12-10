#include <stdio.h>
#include "scores.h"

/* Ajouter un score à la fin du fichier.
 * Version 4 : le nom est écrit tel quel, sans aucun nettoyage. */
int scores_ajouter(const char *nom, long score)
{
    FILE *f = fopen(FICHIER_SCORES, "a");

    if (f == NULL)
        return 0;

    fprintf(f, "%s %ld\n", nom, score);
    fclose(f);

    return 1;
}
