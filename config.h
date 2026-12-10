/* ============================================================================
 *  config.h  -  La revanche de Snoopy (Projet C ING3)
 *
 *  Toutes les constantes du jeu sont regroupées ici afin de rendre le
 *  programme facilement adaptable : dimensions du plateau, durée d'un niveau,
 *  nombre de vies, vitesses, caractères et couleurs d'affichage, touches...
 *  Modifier une valeur ici suffit : aucune autre partie du code n'a besoin
 *  d'être touchée.
 * ==========================================================================*/
#ifndef CONFIG_H
#define CONFIG_H

/* ---------------------------------------------------------------- Plateau */
#define LIGNES              10      /* nombre de lignes du plateau            */
#define COLONNES            20      /* nombre de colonnes du plateau          */

/* ------------------------------------------------------------ Règles jeu */
#define NB_OISEAUX          4       /* oiseaux à récupérer par niveau         */
#define VIES_INITIALES      3       /* vies au début d'une partie             */
#define TEMPS_NIVEAU_MS     120000L /* temps imparti par niveau (120 s)       */
#define POINTS_PAR_SECONDE  100     /* S_niveau = temps restant * 100         */
#define MAX_BALLES          2       /* nombre maximum de balles par niveau    */
#define MAX_NIVEAUX         4       /* Nombre de niveaux du jeu */
/* --------------------------------------------------------------- Vitesses */
#define VITESSE_BALLE_MS 300    /* ms entre deux pas de balle (si absent) */
#define PERIODE_BLOC5_MS    2500    /* bloc disparition/apparition : bascule  */
#define TICK_MS             15      /* pause de la boucle de jeu              */
#define RAFRAICHISSEMENT_MS 200     /* réaffichage minimal (chrono)           */
#define DUREE_MESSAGE_MS    1800    /* durée d'affichage d'un message         */

/* ---------------------------------------------------------------- Fichiers */
#define DOSSIER_NIVEAUX     "niveaux/"   /* fichiers niveau1.txt, niveau2.txt */
#define FICHIER_SCORES      "scores.txt"
#define TAILLE_MDP          32      /* longueur max d'un mot de passe         */
#define TAILLE_NOM          32      /* longueur max d'un nom de joueur        */
#define TAILLE_CHEMIN       260     /* longueur max d'un nom de fichier       */

/* ------------------------------------- Identifiants des éléments du décor */
/* (chiffres utilisés dans les fichiers texte des niveaux)                    */
enum {
    CASE_VIDE        = 0,
    BLOC_CASSABLE    = 1,   /* se casse avec la touche "casser"               */
    BLOC_FLECHE      = 2,   /* poussé, glisse jusqu'au prochain obstacle      */
    BLOC_PIEGE       = 3,   /* tue Snoopy s'il le touche                      */
    BLOC_INVINCIBLE  = 4,   /* indestructible et immobile (mur)               */
    BLOC_CLIGNOTANT  = 5,   /* disparaît et réapparaît régulièrement          */
    BLOC_POUSSABLE   = 6,   /* se pousse d'une case, une seule fois           */
    ID_SNOOPY        = 7,
    ID_BALLE         = 8,
    ID_OISEAU        = 9
};

/* --------------------------------------------------------------- Touches */
/* Les flèches du clavier sont gérées dans console.c (TOUCHE_HAUT, ...)      */
#define TOUCHE_CASSER     ' '     /* barre espace                           */
#define TOUCHE_PAUSE        'p'
#define TOUCHE_SAUVER       's'
#define TOUCHE_QUITTER      'q'


/* --------------------------------------------- Couleurs (codes Windows) */
enum Couleur {
    NOIR = 0, BLEU = 1, VERT = 2, CYAN = 3, ROUGE = 4, MAGENTA = 5,
    MARRON = 6, GRIS_CLAIR = 7, GRIS = 8, BLEU_CLAIR = 9, VERT_CLAIR = 10,
    CYAN_CLAIR = 11, ROUGE_CLAIR = 12, MAGENTA_CLAIR = 13, JAUNE = 14,
    BLANC = 15
};

#define COUL_TEXTE          GRIS_CLAIR
#define COUL_TITRE          JAUNE
#define COUL_VIDE           GRIS
#define COUL_CASSABLE       MARRON
#define COUL_FLECHE         CYAN_CLAIR
#define COUL_PIEGE          ROUGE_CLAIR
#define COUL_INVINCIBLE     BLANC
#define COUL_CLIGNOTANT     MAGENTA_CLAIR
#define COUL_CLIGNO_CACHE   GRIS
#define COUL_POUSSABLE      VERT_CLAIR
#define COUL_POUSSE         VERT        /* bloc poussable déjà utilisé        */
#define COUL_SNOOPY         BLANC
#define COUL_BALLE          ROUGE_CLAIR
#define COUL_OISEAU         JAUNE

/* ------------------------------------------------ Caractères d'affichage */
/* Caractères Unicode encodés en UTF-8 */
#define SYM_VIDE          "·"
#define SYM_CASSABLE      "♠"
#define SYM_FLECHE        "→"
#define SYM_PIEGE         "♣"
#define SYM_INVINCIBLE    "☼"
#define SYM_CLIGNOTANT    "◘"
#define SYM_CLIGNO_CACHE  "░"
#define SYM_POUSSABLE     "▬"
#define SYM_SNOOPY        "☺"
#define SYM_BALLE         "♂"
#define SYM_OISEAU        "♫"
#define SYM_COEUR         "♥"

#endif /* CONFIG_H */
