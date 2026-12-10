
#include <stdio.h>
#include <string.h>
#include "scores.h"

int scores_ajouter(const char *nom, long score)
{
    FILE *f;
    char nomCopie[TAILLE_NOM];
    int i;

    if (nom == NULL || nom[0] == '\0')
        nom = "Anonyme";

    strncpy(nomCopie, nom, TAILLE_NOM - 1);
    nomCopie[TAILLE_NOM - 1] = '\0';

    for (i = 0; nomCopie[i] != '\0'; i++) {
        if (nomCopie[i] == ' ' || nomCopie[i] == '\t')
            nomCopie[i] = '_';
    }

    f = fopen(FICHIER_SCORES, "a");
    if (f == NULL)
        return 0;

    fprintf(f, "%s %ld\n", nomCopie, score);
    fclose(f);

    return 1;
}
