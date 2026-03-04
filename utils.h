#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>
#include <conio.h>
#include <windows.h>
#include <string.h>

// Codes ASCII utiles
#define ENTER 13
#define TAB 9
#define BCKSPC 8

// Couleurs console (ANSI escape codes)
#define RED "\033[31m"
#define GREEN "\033[32m"
#define CYAN "\033[36m"
#define WHITE "\033[37m"
#define YELLOW "\033[33m"
#define RESET "\033[0m"

// Fonctions utilitaires générales
void setColor(const char *color);
void clearScreen();
void pauseConsole();

// Lire une chaîne et supprimer le '\n'
void takeinput(char ch[50]);

// Gestion du mot de passe (fonction à compléter selon ton code)
void ajouterPassword(char pwd[50]);

// Déplacement curseur dans la console
void gotoxy(int x, int y);
COORD getCursorPosition();

// Fonctions pour le client / produits
int lireEntier(const char* message);
void obtenirDate(char date[]);
void afficherProduitsTableau();
int verifierProduitExisteEtInfos(int id, char nomProduit[], float *prix, int *stockDisponible);
int stockDisponible(int idProduit);
void genererCodeCommande(char code[], int idClient);
void afficherSortie();

// Fonction pour centrer le texte
void centerText(const char *text);
void centerTableLine(const char *line);

// ---------- Nouvelles fonctionnalités ----------
// Thème sombre/clair
extern int currentTheme; // 0 = sombre, 1 = clair
void toggleTheme();
const char* getThemeColor(const char* darkColor, const char* lightColor);

// Fonction d'aide
void displayHelp();

// Icônes ASCII pour menus
void printIconHome();
void printIconUser();
void printIconAdmin();
void printIconProduct();
void printIconOrder();

// Navigation clavier (raccourcis)
int getArrowKey(); // Retourne 1 pour haut, 2 pour bas, 0 sinon
void confirmAction(const char* action); // Confirmation pour actions critiques

#endif // UTILS_H
