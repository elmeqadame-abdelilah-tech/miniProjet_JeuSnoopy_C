
/* ============================================================================
 * affichage.c - Affichage des menus, du plateau et des écrans
 * ==========================================================================*/

#include <stdio.h>

#include "affichage.h"
#include "console.h"
#include "scores.h"

#define MARGE_GAUCHE  2
#define LIGNE_PLATEAU 2

/* ------------------------------------------------------------ Utilitaires */

/* Afficher un texte avec une couleur. */
static void ecrire(int couleur, const char *texte)
{
    console_couleur(couleur);
    printf("%s", texte);
    console_couleur(COUL_TEXTE);
}

/* Afficher le titre du jeu. */
static void afficher_titre(void)
{
    console_couleur(COUL_TITRE);

    printf("\n");
    printf("   _                                         _                  \n");
    printf("  | |    __ _   _ __ _____   ____ _ _ __   ___| |__   ___         \n");
    printf("  | |   / _` | | '__/ _ \\ \\ / / _` | '_ \\ / __| '_ \\ / _ \\   \n");
    printf("  | |__| (_| | | | |  __/\\ V / (_| | | | | (__| | | |  __/      \n");
    printf("  |_____\\__,_| |_|  \\___| \\_/ \\__,_|_| |_|\\___|_| |_|\\___|  \n");

    console_couleur(BLANC);
    printf("                    ~~~  d e   S N O O P Y  ~~~\n\n");

    console_couleur(COUL_TEXTE);
}

/* Attendre une touche pour revenir au menu. */
static void attendre_retour(void)
{
    ecrire(BLEU_CLAIR, "\n  Appuyez sur une touche pour revenir...");

    console_vider_clavier();
    console_attendre_touche();
}

/* Afficher un élément de la légende. */
static void legende(const char *sym, int couleur, const char *texte)
{
    printf("     ");
    ecrire(couleur, sym);
    printf("  %s\n", texte);
}

/* ------------------------------------------------------------ Menu */

void affichage_menu(int nbNiveaux)
{
    console_effacer();
    afficher_titre();

    printf("     %s  %s  %s  Recuperez les 4 oiseaux en moins de 120 s !  %s  %s\n\n",
           SYM_OISEAU, SYM_SNOOPY, SYM_OISEAU, SYM_BALLE, SYM_OISEAU);

    ecrire(MAGENTA_CLAIR, "     1. ");
    printf("Regles du jeu\n");

    ecrire(MAGENTA_CLAIR, "     2. ");
    printf("Lancer un nouveau jeu a partir du niveau 1\n");

    ecrire(MAGENTA_CLAIR, "     3. ");
    printf("Charger une partie\n");

    ecrire(MAGENTA_CLAIR, "     4. ");
    printf("Lancer directement un niveau via son mot de passe\n");

    ecrire(MAGENTA_CLAIR, "     5. ");
    printf("Scores\n");

    ecrire(MAGENTA_CLAIR, "     6. ");
    printf("Quitter\n\n");

    ecrire(BLEU_CLAIR, "     ");
    printf("%d niveau(x) disponible(s) dans le dossier %s\n\n",
           nbNiveaux, DOSSIER_NIVEAUX);

    printf("     Votre choix : ");
    fflush(stdout);
}

/* ------------------------------------------------------------ Règles */

void affichage_regles(void)
{
    console_effacer();

    ecrire(COUL_TITRE,
           "\n  =====================  REGLES DU JEU  =====================\n\n");

    printf("  Snoopy doit recuperer les 4 oiseaux du niveau en moins de 120 s.\n");
    printf("  Une balle rebondit en diagonale sur les bords et traverse tout :\n");
    printf("  si elle touche Snoopy, il perd une vie. Vous avez %d vies.\n",
           VIES_INITIALES);
    printf("  Si le temps est ecoule, vous perdez une vie et le niveau recommence.\n");
    printf("  Score d'un niveau = temps restant (s) x %d ; les scores s'additionnent.\n\n",
           POINTS_PAR_SECONDE);

    ecrire(BLANC, "  Elements du decor :\n");

    legende(SYM_SNOOPY, COUL_SNOOPY, "Snoopy (vous)");
    legende(SYM_OISEAU, COUL_OISEAU, "Oiseau a recuperer");
    legende(SYM_BALLE, COUL_BALLE, "Balle : a eviter absolument !");
    legende(SYM_CASSABLE, COUL_CASSABLE,
            "Bloc cassable : se casse avec ESPACE (devant Snoopy)");
    legende(SYM_POUSSABLE, COUL_POUSSABLE,
            "Bloc poussable : avance d'une case, UNE seule fois");
    legende(SYM_FLECHE, COUL_FLECHE,
            "Bloc fleche : pousse, il glisse jusqu'au prochain obstacle");
    legende(SYM_PIEGE, COUL_PIEGE, "Bloc piege : le toucher est mortel !");
    legende(SYM_INVINCIBLE, COUL_INVINCIBLE,
            "Bloc invincible : ni cassable, ni poussable");
    legende(SYM_CLIGNOTANT, COUL_CLIGNOTANT,
            "Bloc clignotant : disparait et reapparait regulierement");

    printf("\n");

    ecrire(BLANC, "  Touches :\n");

    printf("     Fleches : deplacer Snoopy (sans ENTREE)\n");
    printf("     ESPACE  : casser le bloc devant Snoopy\n");
    printf("     P       : pause / reprise\n");
    printf("     S       : sauvegarder la partie et revenir au menu\n");
    printf("     Q       : abandonner et revenir au menu\n\n");

    printf("  Chaque niveau dispose de 120 secondes.\n");
    printf("  Chaque niveau a un mot de passe, donne quand le niveau precedent est fini.\n");

    attendre_retour();
}

/* ------------------------------------------------------------ Scores */

void affichage_scores(void)
{
    FILE *f;
    char nom[TAILLE_NOM];
    long score;
    int numero = 1;

    console_effacer();

    ecrire(COUL_TITRE, "\n  =================  SCORES  =================\n\n");

    f = fopen(FICHIER_SCORES, "r");

    if (f == NULL) {
        printf("     Aucun score enregistre pour le moment.\n");
    } else {
        while (fscanf(f, "%31s %ld", nom, &score) == 2) {
            printf("     %2d.  %-24s %8ld points\n",
                   numero, nom, score);
            numero++;
        }

        fclose(f);

        if (numero == 1)
            printf("     Aucun score enregistre pour le moment.\n");
    }

    attendre_retour();
}

/* ------------------------------------------------------------ Plateau */

/* Définir le symbole et la couleur d'une case. */
static void definir_symbole(const Partie *p, int lig, int col,
                            const char **sym, int *couleur)
{
    const Niveau *n = &p->niv;
    int i;

    /* Les balles sont affichées en priorité. */
    for (i = 0; i < n->nbBalles; i++) {
        if (n->balles[i].lig == lig &&
            n->balles[i].col == col) {
            *sym = SYM_BALLE;
            *couleur = COUL_BALLE;
            return;
        }
    }

    /* Snoopy est affiché au-dessus du décor. */
    if (n->snoopyLig == lig && n->snoopyCol == col) {
        *sym = SYM_SNOOPY;
        *couleur = COUL_SNOOPY;
        return;
    }

    /* Afficher le contenu de la case. */
    switch (n->grille[lig][col]) {
        case BLOC_CASSABLE:
            *sym = SYM_CASSABLE;
            *couleur = COUL_CASSABLE;
            break;

        case BLOC_FLECHE:
            *sym = SYM_FLECHE;
            *couleur = COUL_FLECHE;
            break;

        case BLOC_PIEGE:
            *sym = SYM_PIEGE;
            *couleur = COUL_PIEGE;
            break;

        case BLOC_INVINCIBLE:
            *sym = SYM_INVINCIBLE;
            *couleur = COUL_INVINCIBLE;
            break;

        case BLOC_CLIGNOTANT:
            if (jeu_bloc5_visible(p, lig, col)) {
                *sym = SYM_CLIGNOTANT;
                *couleur = COUL_CLIGNOTANT;
            } else {
                *sym = SYM_CLIGNO_CACHE;
                *couleur = COUL_CLIGNO_CACHE;
            }
            break;

        case BLOC_POUSSABLE:
            *sym = SYM_POUSSABLE;
            *couleur = n->dejaPousse[lig][col]
                     ? COUL_POUSSE : COUL_POUSSABLE;
            break;

        case ID_OISEAU:
            *sym = SYM_OISEAU;
            *couleur = COUL_OISEAU;
            break;

        default:
            *sym = SYM_VIDE;
            *couleur = COUL_VIDE;
            break;
    }
}

/* Afficher la grille du niveau. */
static void afficher_grille(const Partie *p)
{
    int lig, col;

    for (lig = 0; lig < LIGNES; lig++) {
        console_curseur(MARGE_GAUCHE, LIGNE_PLATEAU + lig);

        for (col = 0; col < COLONNES; col++) {
            const char *sym;
            int couleur;

            definir_symbole(p, lig, col, &sym, &couleur);

            console_couleur(couleur);
            printf("%s ", sym);
        }

        console_couleur(COUL_TEXTE);
    }
}

/* Afficher les vies, le score, le temps et les oiseaux. */
static void afficher_statistiques(const Partie *p)
{
    const Niveau *n = &p->niv;
    long secondes = (p->tempsRestantMs + 999) / 1000;
    int i;

    console_curseur(MARGE_GAUCHE, LIGNE_PLATEAU + LIGNES + 3);

    printf("Vies : ");
    console_couleur(ROUGE_CLAIR);

    for (i = 0; i < p->vies; i++)
        printf("%s ", SYM_COEUR);

    console_couleur(COUL_TEXTE);

    printf("  Score : %ld   Temps : ", p->score);

    console_couleur(BLANC);
    printf("%3ld s", secondes);

    console_couleur(COUL_TEXTE);
    printf("   Oiseaux : ");

    console_couleur(COUL_OISEAU);
    printf("%d/%d", NB_OISEAUX - n->oiseauxRestants, NB_OISEAUX);

    console_couleur(COUL_TEXTE);
    console_effacer_fin_ligne();
}

/* Afficher le message ou l'état de pause. */
static void afficher_etat(const Partie *p)
{
    console_curseur(MARGE_GAUCHE, LIGNE_MESSAGE);

    if (p->enPause) {
        ecrire(MAGENTA_CLAIR, ">>> PAUSE <<<   (appuyez sur P pour reprendre)");
    } else if (p->message != NULL) {
        ecrire(BLANC, p->message);
    }

    console_effacer_fin_ligne();
}

/* Afficher la légende et les touches sous le plateau. */
static void afficher_aide(void)
{
    console_curseur(MARGE_GAUCHE, LIGNE_MESSAGE + 2);

    ecrire(COUL_OISEAU, SYM_OISEAU);
    printf(" oiseau  ");

    ecrire(COUL_BALLE, SYM_BALLE);
    printf(" balle  ");

    ecrire(COUL_CASSABLE, SYM_CASSABLE);
    printf(" cassable  ");

    ecrire(COUL_POUSSABLE, SYM_POUSSABLE);
    printf(" poussable  ");

    ecrire(COUL_FLECHE, SYM_FLECHE);
    printf(" fleche  ");

    ecrire(COUL_PIEGE, SYM_PIEGE);
    printf(" piege  ");

    ecrire(COUL_INVINCIBLE, SYM_INVINCIBLE);
    printf(" mur  ");

    ecrire(COUL_CLIGNOTANT, SYM_CLIGNOTANT);
    printf(" clignotant");

    console_effacer_fin_ligne();

    console_curseur(MARGE_GAUCHE, LIGNE_MESSAGE + 3);
    ecrire(BLEU_CLAIR,
           "Fleches : bouger   Espace : casser   P : pause   S : sauver   Q : quitter");

    console_effacer_fin_ligne();
}

/* Afficher le plateau complet sans effacer l'écran. */
void affichage_plateau(const Partie *p)
{
    console_curseur(0, 0);

    ecrire(COUL_TITRE, "  LA REVANCHE DE SNOOPY");

    printf("     Niveau %d/%d     Mot de passe : ",
           p->numNiveau, p->nbNiveaux);

    ecrire(JAUNE, p->niv.motDePasse);
    console_effacer_fin_ligne();

    afficher_grille(p);
    afficher_statistiques(p);
    afficher_etat(p);
    afficher_aide();

    fflush(stdout);
}

/* ------------------------------------------------------------ Messages */

void affichage_message(const char *texte, int couleur)
{
    console_curseur(MARGE_GAUCHE, LIGNE_MESSAGE);

    ecrire(couleur, texte);

    console_effacer_fin_ligne();
    fflush(stdout);
}

/* ------------------------------------------------------------ Écrans de fin */

/* Afficher la réussite d'un niveau. */
void affichage_niveau_reussi(int numNiveau, long gain,
                             long score, const char *mdpSuivant)
{
    console_effacer();

    ecrire(VERT_CLAIR,
           "\n\n     *************************************************\n");

    printf("     *          NIVEAU %2d TERMINE  -  BRAVO !         *\n",
           numNiveau);

    ecrire(VERT_CLAIR,
           "     *************************************************\n\n");

    printf("        %s  %s  %s  %s   Les 4 oiseaux sont sauves !\n\n",
           SYM_OISEAU, SYM_OISEAU, SYM_OISEAU, SYM_OISEAU);

    printf("        Points gagnes sur ce niveau : ");
    ecrire(MAGENTA_CLAIR, "");
    printf("%ld\n", gain);

    printf("        Score total                 : ");
    printf("%ld\n\n", score);

    printf("        Code d'acces du niveau suivant : ");
    ecrire(JAUNE, mdpSuivant);
    printf("\n\n");

    ecrire(BLEU_CLAIR, "        Appuyez sur une touche pour lancer le niveau suivant...");

    console_pause_ms(400);
    console_vider_clavier();
    console_attendre_touche();
}

/* Afficher l'écran de fin de partie. */
void affichage_fin_partie(int victoire, long score)
{
    console_effacer();

    if (victoire) {
        console_couleur(MAGENTA_CLAIR);

        printf("\n\n");
        printf("    __     _____ ____ _____ ___ ___ ____  _____   _ \n");
        printf("    \\ \\   / /_ _/ ___|_   _/ _ \\_ _|  _ \\| ____| | |\n");
        printf("     \\ \\ / / | | |     | || | | | || |_) |  _|   | |\n");
        printf("      \\ V /  | | |___  | || |_| | ||  _ <| |___  |_|\n");
        printf("       \\_/  |___\\____| |_| \\___/___|_| \\_\\_____| (_)\n\n");

        console_couleur(COUL_TEXTE);
        printf("       Snoopy a sauve tous les oiseaux de tous les niveaux !\n\n");
    } else {
        console_couleur(ROUGE_CLAIR);

        printf("\n\n");
        printf("      ____    _    __  __ _____    _____     _______ ____  \n");
        printf("     / ___|  / \\  |  \\/  | ____|  / _ \\ \\   / / ____|  _ \\ \n");
        printf("    | |  _  / _ \\ | |\\/| |  _|   | | | \\ \\ / /|  _| | |_) |\n");
        printf("    | |_| |/ ___ \\| |  | | |___  | |_| |\\ V / | |___|  _ < \n");
        printf("     \\____/_/   \\_\\_|  |_|_____|  \\___/  \\_/  |_____|_| \\_\\\n\n");

        console_couleur(COUL_TEXTE);
        printf("       Snoopy n'a plus de vies...\n\n");
    }

    printf("       Score final : ");
    console_couleur(MAGENTA_CLAIR);
    printf("%ld points\n\n", score);

    console_couleur(COUL_TEXTE);
    fflush(stdout);
}

/* Afficher une erreur et attendre une touche. */
void affichage_erreur(const char *texte)
{
    printf("\n");
    ecrire(ROUGE_CLAIR, "  Erreur : ");
    printf("%s\n", texte);

    attendre_retour();
}