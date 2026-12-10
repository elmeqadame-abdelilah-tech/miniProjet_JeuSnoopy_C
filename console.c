
/* console.c - Gestion de la console sous Windows */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <windows.h>
#include <conio.h>

#include "console.h"
#include "config.h"

static HANDLE hSortie;
static UINT pageCodeOrigine;

/* Initialiser la console. */
void console_init(void)
{
    hSortie = GetStdHandle(STD_OUTPUT_HANDLE);
    pageCodeOrigine = GetConsoleOutputCP();

    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    SetConsoleTitleA("La revanche de Snoopy");
    console_curseur_visible(0);

    atexit(console_restaurer);
}

/* Restaurer la console à la fin du programme. */
void console_restaurer(void)
{
    fflush(stdout);

    console_couleur(COUL_TEXTE);
    console_curseur_visible(1);

    if (pageCodeOrigine != 0)
        SetConsoleOutputCP(pageCodeOrigine);
}

/* Effacer l'écran. */
void console_effacer(void)
{
    CONSOLE_SCREEN_BUFFER_INFO info;
    COORD origine = {0, 0};
    DWORD ecrits;
    DWORD taille;

    fflush(stdout);

    if (!GetConsoleScreenBufferInfo(hSortie, &info)) {
        system("cls");
        return;
    }

    taille = (DWORD)info.dwSize.X * (DWORD)info.dwSize.Y;

    FillConsoleOutputCharacterA(hSortie, ' ', taille, origine, &ecrits);
    FillConsoleOutputAttribute(hSortie, info.wAttributes, taille, origine, &ecrits);
    SetConsoleCursorPosition(hSortie, origine);
}

/* Positionner le curseur. */
void console_curseur(int col, int lig)
{
    COORD pos;

    fflush(stdout);

    pos.X = (SHORT)col;
    pos.Y = (SHORT)lig;

    SetConsoleCursorPosition(hSortie, pos);
}

/* Effacer le reste de la ligne. */
void console_effacer_fin_ligne(void)
{
    CONSOLE_SCREEN_BUFFER_INFO info;
    DWORD ecrits;
    DWORD n;

    fflush(stdout);

    if (!GetConsoleScreenBufferInfo(hSortie, &info))
        return;

    n = (DWORD)(info.dwSize.X - info.dwCursorPosition.X);

    FillConsoleOutputCharacterA(hSortie, ' ', n, info.dwCursorPosition, &ecrits);
    FillConsoleOutputAttribute(hSortie, info.wAttributes, n, info.dwCursorPosition, &ecrits);
}

/* Afficher ou cacher le curseur. */
void console_curseur_visible(int visible)
{
    CONSOLE_CURSOR_INFO info;

    fflush(stdout);

    if (GetConsoleCursorInfo(hSortie, &info)) {
        info.bVisible = visible ? TRUE : FALSE;
        SetConsoleCursorInfo(hSortie, &info);
    }
}

/* Changer la couleur du texte. */
void console_couleur(int couleur)
{
    fflush(stdout);
    SetConsoleTextAttribute(hSortie, (WORD)(couleur & 0x0F));
}

/* Lire une touche sans appuyer sur ENTREE. */
int console_lire_touche(void)
{
    int c;

    if (!_kbhit())
        return TOUCHE_AUCUNE;

    c = _getch();

    /* Touches directionnelles. */
    if (c == 0 || c == 224) {
        c = _getch();

        switch (c) {
            case 72: return TOUCHE_HAUT;
            case 80: return TOUCHE_BAS;
            case 75: return TOUCHE_GAUCHE;
            case 77: return TOUCHE_DROITE;
            default: return TOUCHE_AUCUNE;
        }
    }

    if (c == 27)
        return TOUCHE_ECHAP;

    return tolower((unsigned char)c);
}

/* Vider le clavier. */
void console_vider_clavier(void)
{
    while (_kbhit())
        _getch();
}

/* Lire une ligne saisie par l'utilisateur. */
void console_lire_ligne(char *buffer, int taille)
{
    console_vider_clavier();
    console_curseur_visible(1);

    fflush(stdout);

    if (fgets(buffer, taille, stdin) == NULL) {
        buffer[0] = '\0';
    } else {
        buffer[strcspn(buffer, "\r\n")] = '\0';
    }

    console_curseur_visible(0);
}

/* Attendre un certain temps. */
void console_pause_ms(int ms)
{
    Sleep((DWORD)ms);
}

/* Obtenir le temps écoulé en millisecondes. */
unsigned long console_millis(void)
{
    return (unsigned long)GetTickCount();
}

/* Attendre qu'une touche soit pressée. */
int console_attendre_touche(void)
{
    int touche;

    fflush(stdout);

    while ((touche = console_lire_touche()) == TOUCHE_AUCUNE)
        console_pause_ms(10);

    return touche;
}
