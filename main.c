
/* main.c - Programme principal et menu */

#include <stdio.h>
#include "config.h"
#include "console.h"
#include "niveau.h"
#include "jeu.h"
#include "affichage.h"

/* Lancer un niveau avec son mot de passe. */
static void menu_mot_de_passe(void)
{
    char mdp[TAILLE_MDP];
    int numero;

    printf("\n\n     Mot de passe du niveau : ");
    console_lire_ligne(mdp, sizeof mdp);

    if (mdp[0] == '\0')
        return;

    numero = niveau_trouver_par_mot_de_passe(mdp);

    if (numero == 0) {
        affichage_erreur("mot de passe inconnu.");
        return;
    }

    jeu_nouvelle_partie(numero);
}

/* Programme principal. */
int main(void)
{
    int quitter = 0;

    console_init();

    while (!quitter) {
        int choix;

        affichage_menu(niveau_nombre_disponibles());
        console_vider_clavier();
        choix = console_attendre_touche();

        switch (choix) {
            case '1':
                affichage_regles();
                break;

            case '2':
                jeu_nouvelle_partie(1);
                break;

            case '3':
                menu_mot_de_passe();
                break;

            case '4':
                affichage_scores();
                break;

            case '5':
            case 'q':
            case TOUCHE_ECHAP:
                quitter = 1;
                break;

            default:
                break;
        }
    }

    console_effacer();
    printf("\n  A bientot ! Snoopy compte sur vous pour sauver les oiseaux.\n\n");

    return 0;
}