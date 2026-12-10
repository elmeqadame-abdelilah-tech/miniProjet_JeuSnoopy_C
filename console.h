
/* console.h - Gestion de la console sous Windows */

#ifndef CONSOLE_H
#define CONSOLE_H

#define TOUCHE_AUCUNE   (-1)
#define TOUCHE_HAUT     1001
#define TOUCHE_BAS      1002
#define TOUCHE_GAUCHE   1003
#define TOUCHE_DROITE   1004
#define TOUCHE_ECHAP    1006

void console_init(void);
void console_restaurer(void);
void console_effacer(void);
void console_curseur(int col, int lig);
void console_effacer_fin_ligne(void);
void console_curseur_visible(int visible);
void console_couleur(int couleur);
int console_lire_touche(void);
int console_attendre_touche(void);
void console_vider_clavier(void);
void console_lire_ligne(char *buffer, int taille);
void console_pause_ms(int ms);
unsigned long console_millis(void);

#endif
