
/* ============================================================================
 * jeu.h - Gestion d'une partie
 * ==========================================================================*/

#ifndef JEU_H
#define JEU_H

#include "niveau.h"

/* État d'une partie en cours. */
typedef struct {
    Niveau niv;
    int numNiveau;
    int nbNiveaux;
    int vies;
    long score;
    long tempsRestantMs;
    int enPause;
    int blocs5Visibles;
    long chronoBloc5Ms;
    long chronoBalleMs;
    const char *message;
} Partie;

/* Fonctions accessibles depuis les autres fichiers. */

/* Commencer une nouvelle partie. */
void jeu_nouvelle_partie(int numero);

/* Reprendre une partie sauvegardée. */
void jeu_reprendre_partie(Partie *p);

/* Vérifier si un bloc clignotant est visible. */
int jeu_bloc5_visible(const Partie *p, int lig, int col);

#endif /* JEU_H */
