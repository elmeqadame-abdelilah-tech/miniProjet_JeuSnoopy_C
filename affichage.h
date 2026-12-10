/* ============================================================================
 *  affichage.h  -  Tout ce qui s'affiche à l'écran (menus, plateau, écrans)
 * ==========================================================================*/
#ifndef AFFICHAGE_H
#define AFFICHAGE_H

#include "jeu.h"

/* Ligne de l'écran où commence la zone de messages sous le plateau. */
#define LIGNE_MESSAGE   (LIGNES + 6)

/* Affiche le plateau, Snoopy, les balles et les informations
 * (vies, score, temps, oiseaux et rappel des touches).
 * IN : p (partie en cours). Pas d'effacement d'écran (pas de scintillement).*/
void affichage_plateau(const Partie *p);

/* Affiche un message sur la ligne de message sous le plateau.
 * IN : texte, couleur. */
void affichage_message(const char *texte, int couleur);

/* Ecran de fin de partie. IN : victoire (1 = niveau(x) terminé(s),
 * 0 = Game Over). */
void affichage_fin_partie(int victoire);

/* Ecran d'erreur simple. IN : texte. Attend une touche. */
void affichage_erreur(const char *texte);

#endif /* AFFICHAGE_H */
