/* main.c - Programme principal */

#include <stdio.h>
#include "config.h"
#include "console.h"
#include "niveau.h"
#include "jeu.h"
#include "affichage.h"

/* Programme principal.
 * Il n'y a pas encore de menu : on lance directement la partie. */
int main(void)
{
    console_init();

    jeu_nouvelle_partie(1);

    console_effacer();
    printf("\n  A bientot ! Snoopy compte sur vous pour sauver les oiseaux.\n\n");

    return 0;
}