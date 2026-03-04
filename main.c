#include "user.h"
#include "admin.h"
#include "client.h"
#include "utils.h"

#include <stdio.h>
#include <stdlib.h>

#ifdef _WIN32
#include <windows.h>
#include <wincon.h>
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif
#endif

/* ===================== COULEURS ===================== */
#define RESET   "\033[0m"
#define BOLD    "\033[1m"
#define BG      "\033[48;2;0;0;0m"  // Noir professionnel
#define MENU_BG "\033[48;2;30;30;30m"  // Gris foncé pour le menu
#define TITLE   "\033[38;2;255;215;0m"   // Or
#define TEXT_COLOR    "\033[38;2;230;230;230m"
#define MENU_TEXT "\033[38;2;200;220;255m"
#define OK      "\033[38;2;0;200;120m"
#define ERR     "\033[38;2;220;80;80m"
#define INFO    "\033[38;2;80;160;255m"
#define HIGHLIGHT "\033[38;2;255;255;100m"

/* ===================== LOGO ===================== */

void printLogo() {
    printf(BG TITLE BOLD);
    printf("\n");
    centerText("█████╗  ██████╗██╗  ██╗ █████╗ ████████╗");
    centerText("██╔══██╗██╔════╝██║  ██║██╔══██╗╚══██╔══╝");
    centerText("███████║██║     ███████║███████║   ██║   ");
    centerText("██╔══██║██║     ██╔══██║██╔══██║   ██║   ");
    centerText("██║  ██║╚██████╗██║  ██║██║  ██║   ██║   ");
    centerText("╚═╝  ╚═╝ ╚═════╝╚═╝  ╚═╝╚═╝  ╚═╝   ╚═╝   ");
    printf("\n");
    centerText("SYSTÈME DE GESTION DES ACHATS");
    printf(RESET);
}

/* ===================== MENU ===================== */

void printMainMenu() {
    printf(MENU_BG MENU_TEXT);
    printf("\n");
    centerText("┌──────────────────────────────────────────┐");
    centerText("│  1. Inscription                          │");
    centerText("│  2. Connexion                            │");
    centerText("│  3. À propos                             │");
    centerText("│  4. Quitter                              │");
    centerText("└──────────────────────────────────────────┘");
    printf(RESET);
}

void pause() {
    printf(INFO "\n");
    centerText("Appuyez sur ENTRÉE pour continuer...");
    printf(RESET);
    getchar();
}

/* ===================== MAIN ===================== */

int main() {

#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    // Enable ANSI escape codes for colors
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hOut, dwMode);
#endif

    initializeDefaultProducts();
    initializeDefaultAdmin();

    int choix;

    do {
        clearScreen();
        printf(BG);
        printLogo();
        printMainMenu();

        printf(TEXT_COLOR "\n");
        centerText("➤ Votre choix : ");
        printf(RESET);
        if (scanf("%d", &choix) != 1) {
            while (getchar() != '\n');
            choix = -1;
        }
        getchar();

        switch (choix) {
            case 1:
                printf(OK "\n");
                centerText("INSCRIPTION UTILISATEUR");
                printf("\n\n" RESET);
                signup();
                pause();
                break;

            case 2:
                printf(INFO "\n");
                centerText("CONNEXION");
                printf("\n\n" RESET);
                connecter();
                pause();
                break;

            case 3:
                printf(TEXT_COLOR "\n");
                centerText("Application développée en C (Terminal)");
                centerText("Projet académique : Système de gestion");
                centerText("Interface professionnelle");
                printf(RESET);
                pause();
                break;

            case 4:
                afficherSortie();
                break;

            default:
                printf(ERR "\n");
                centerText("Choix invalide !");
                printf(RESET);
                pause();
        }

    } while (choix != 4);

    printf(RESET);
    return 0;
}
