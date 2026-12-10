/* ============================================================================
 *  sauvegarde.h  -  Sauvegarde et chargement d'une partie (fichier texte)
 *
 *  Le fichier contient : niveau, vies, score, temps restant, position et
 *  direction de Snoopy, position/direction des balles, état des blocs
 *  clignotants, la grille du décor restant et les blocs déjà poussés.
 * ==========================================================================*/
#ifndef SAUVEGARDE_H
#define SAUVEGARDE_H

#include "jeu.h"

/* Ecrit l'état de la partie dans un fichier texte.
 * IN : p, nomFichier  -  OUT : 1 si succès, 0 en cas d'erreur. */
int sauvegarde_ecrire(const Partie *p, const char *nomFichier);

/* Relit une partie sauvegardée.
 * IN : nomFichier  -  OUT : *p rempli ; 1 si succès, 0 si fichier absent
 * ou invalide. */
int sauvegarde_lire(Partie *p, const char *nomFichier);

#endif /* SAUVEGARDE_H */
