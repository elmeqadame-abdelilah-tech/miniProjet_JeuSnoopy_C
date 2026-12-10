/* ============================================================================
 *  affichage.h  -  Tout ce qui s'affiche à l'écran (menus, plateau, écrans)
 * ==========================================================================*/
#ifndef AFFICHAGE_H
#define AFFICHAGE_H

#include "jeu.h"

/* Ligne de l'écran où commence la zone de messages sous le plateau. */
#define LIGNE_MESSAGE   (LIGNES + 6)

/* Affiche le menu principal. IN : nbNiveaux disponibles. */
void affichage_menu(int nbNiveaux);

/* Affiche les règles du jeu et attend une touche. */
void affichage_regles(void);

/* Affiche la liste des scores et attend une touche. */
void affichage_scores(void);

/* Affiche le plateau, Snoopy, les balles et les informations
 * (vies, score, temps, oiseaux et rappel des touches).
 * IN : p (partie en cours). Pas d'effacement d'écran (pas de scintillement).*/
void affichage_plateau(const Partie *p);

/* Affiche un message sur la ligne de message sous le plateau.
 * IN : texte, couleur. */
void affichage_message(const char *texte, int couleur);

/* Ecran "niveau réussi" avec le code d'accès du niveau suivant.
 * IN : numNiveau terminé, gain du niveau, score total, mdp du suivant. */
void affichage_niveau_reussi(int numNiveau, long gain, long score, const char *mdpSuivant);

/* Ecran de fin de partie. IN : victoire (1 = tous les niveaux finis,
 * 0 = Game Over), score final. */
void affichage_fin_partie(int victoire, long score);

/* Ecran d'erreur simple. IN : texte. Attend une touche. */
void affichage_erreur(const char *texte);

#endif /* AFFICHAGE_H */
