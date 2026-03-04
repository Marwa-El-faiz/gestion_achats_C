#include "utils.h"
#include "admin.h" // Nécessaire pour connaître la structure 'produit'
#include <stdlib.h>
#include <time.h>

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

// ---------- Console ----------
void setColor(const char *color){
    printf("%s", color);
}

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pauseConsole(){
    printf("\nAppuyez sur ENTER pour continuer...");
    getchar();
}

// ---------- Saisie ----------
void takeinput(char ch[50]){
    if(fgets(ch, 50, stdin) != NULL)
        ch[strcspn(ch, "\n")] = 0;
}

void ajouterPassword(char pwd[50]){
    int i = 0;
    char ch;
    while(1){
        ch = getch();
        if(ch == ENTER){ pwd[i] = '\0'; printf("\n"); break;}
        else if(ch == BCKSPC && i > 0){ i--; printf("\b \b");}
        else if(i < 49 && ch != TAB){ pwd[i++] = ch; printf("*");}
    }
}

// ---------- Curseur ----------
COORD getCursorPosition(){
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    return csbi.dwCursorPosition;
}

void gotoxy(int x,int y){
    COORD coord = {x, y};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

// ---------- Divers ----------
int lireEntier(const char* message){
    int val;
    while(1){
        printf("%s", message);
        if(scanf("%d", &val) == 1){ while(getchar() != '\n'); return val; }
        else { setColor(RED); printf("[ERREUR] Entrez un nombre valide !\n"); setColor(WHITE); while(getchar() != '\n'); }
    }
}

void obtenirDate(char date[]){
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    sprintf(date, "%02d/%02d/%04d", tm.tm_mday, tm.tm_mon + 1, tm.tm_year + 1900);
}

// ---------- Gestion Stock (Lecture binaire maintenant) ----------

// Note : On utilise la struct 'produit' définie dans admin.h
// On a supprimé l'ancienne définition locale qui était ici.

void afficherProduitsTableau(){
    // Ouverture du fichier binaire créé par l'admin
    FILE *f = fopen("projet new version/produit.dat", "rb");
    if(!f){
        setColor(RED); printf("[ERREUR] Impossible d'ouvrir projet new version/produit.dat (Aucun produit ?)\n"); setColor(WHITE);
        return;
    }
    
    produit p; // Utilisation de la structure de admin.h
    
    setColor(CYAN); printf("\n===== CATALOGUE PRODUITS =====\n"); setColor(WHITE);
    printf("+------+----------------------+----------+-------+\n");
    printf("| ID   | Nom                  | Prix     | Stock |\n");
    printf("+------+----------------------+----------+-------+\n");
    
    int ligne = 0;
    // Lecture binaire avec fread
    while(fread(&p, sizeof(produit), 1, f) == 1){
        if(ligne % 2 == 0) setColor(YELLOW); else setColor(WHITE);
        
        char nomAff[21]; 
        strncpy(nomAff, p.nom, 20); 
        nomAff[20] = '\0';
        
        // p.quantite remplace p.stock
        printf("| %-4d | %-20s | %8.2f | %-5d |\n", p.id, nomAff, p.prix, p.quantite);
        ligne++;
    }
    printf("+------+----------------------+----------+-------+\n");
    setColor(WHITE);
    fclose(f);
}

int verifierProduitExisteEtInfos(int id, char nomProduit[], float *prix, int *stockDisponible){
    FILE *f = fopen("projet new version/produit.dat", "rb"); // Lecture binaire
    if(!f) return 0;
    
    produit p; 
    int found = 0;
    
    while(fread(&p, sizeof(produit), 1, f) == 1){
        if(p.id == id){
            if(nomProduit) strcpy(nomProduit, p.nom);
            if(prix) *prix = p.prix;
            if(stockDisponible) *stockDisponible = p.quantite; // p.quantite ici aussi
            found = 1;
            break;
        }
    }
    fclose(f); 
    return found;
}

int stockDisponible(int idProduit){
    int stock = 0;
    FILE *f = fopen("projet new version/produit.dat", "rb");
    produit p;
    if(f){ 
        while(fread(&p, sizeof(produit), 1, f) == 1){ 
            if(p.id == idProduit){ 
                stock = p.quantite; // p.quantite
                break; 
            } 
        } 
        fclose(f);
    }
    return stock;
}

void genererCodeCommande(char code[], int idClient){
    // Utilisation d'un fichier pour sauvegarder le dernier numéro de commande
    // pour éviter que ça reparte à 1 à chaque redémarrage du programme
    int numero = 1;
    FILE *f = fopen("last_order_id.txt", "r");
    if(f){
        fscanf(f, "%d", &numero);
        fclose(f);
    }

    sprintf(code, "C%d-%03d", idClient, numero);

    // Sauvegarder le prochain numéro
    f = fopen("last_order_id.txt", "w");
    if(f){
        fprintf(f, "%d", numero + 1);
        fclose(f);
    }
}

void afficherSortie(){
    clearScreen();
    printf(BG);
    printf(TITLE BOLD);
    printf("\n");
    centerText(" █████╗ ██╗   ██╗    ██████╗ ███████╗██╗   ██╗ ██████╗ ██╗██████╗ ");
    centerText("██╔══██╗██║   ██║    ██╔══██╗██╔════╝██║   ██║██╔═══██╗██║██╔══██╗");
    centerText("███████║██║   ██║    ██████╔╝█████╗  ██║   ██║██║   ██║██║██████╔╝");
    centerText("██╔══██║██║   ██║    ██╔══██╗██╔══╝  ╚██╗ ██╔╝██║   ██║██║██╔══██╗");
    centerText("██║  ██║╚██████╔╝    ██║  ██║███████╗ ╚████╔╝ ╚██████╔╝██║██║  ██║");
    centerText("╚═╝  ╚═╝ ╚═════╝     ╚═╝  ╚═╝╚══════╝  ╚═══╝   ╚═════╝ ╚═╝╚═╝  ╚═╝");
    printf("\n");
    printf("        Merci d'avoir utilisé notre application !\n");
    printf(RESET);
    pauseConsole();
}

// Fonction pour compter la largeur d'affichage d'une chaîne UTF-8
int displayWidth(const char *str) {
    int width = 0;
    while (*str) {
        if ((*str & 0xC0) != 0x80) width++; // Pas un octet de continuation UTF-8
        str++;
    }
    return width;
}

// Fonction pour centrer le texte dans la console (largeur 80 caractères)
void centerText(const char *text) {
    int len = displayWidth(text);
    int spaces = (80 - len) / 2;
    if (spaces > 0) {
        for (int i = 0; i < spaces; i++) {
            printf(" ");
        }
    }
    printf("%s\n", text);
}

// Fonction pour centrer une ligne de tableau (sans ajouter de \n)
void centerTableLine(const char *line) {
    int len = displayWidth(line);
    int spaces = (80 - len) / 2;
    if (spaces > 0) {
        for (int i = 0; i < spaces; i++) {
            printf(" ");
        }
    }
    printf("%s", line);
}

// ---------- Nouvelles fonctionnalités ----------
// Variable globale pour le thème (0 = sombre, 1 = clair)
int currentTheme = 0; // Par défaut sombre

void toggleTheme() {
    currentTheme = !currentTheme;
    clearScreen();
    printf(getThemeColor(BG, "\033[48;2;240;240;240m")); // Fond sombre ou clair
    printf(getThemeColor(TITLE, "\033[38;2;0;0;0m")); // Texte sombre ou clair
    printf("Thème changé !\n");
    printf(RESET);
    pauseConsole();
}

const char* getThemeColor(const char* darkColor, const char* lightColor) {
    return currentTheme ? lightColor : darkColor;
}

void displayHelp() {
    clearScreen();
    printf(getThemeColor(BG, "\033[48;2;240;240;240m"));
    printf(getThemeColor(TITLE, "\033[38;2;0;0;0m"));
    centerText("AIDE - SYSTÈME DE GESTION DES ACHATS");
    printf(getThemeColor(TEXT_COLOR, "\033[38;2;50;50;50m"));
    printf("\n");
    centerText("Fonctionnalités principales :");
    printf("\n");
    centerText("- Inscription/Connexion : Créez un compte ou connectez-vous");
    centerText("- Gestion des produits : Ajouter, modifier, supprimer des produits");
    centerText("- Gestion des stocks : Approvisionner ou retirer du stock");
    centerText("- Gestion des commandes : Voir et valider les commandes");
    centerText("- Statistiques : Consulter les rapports de ventes");
    printf("\n");
    centerText("Raccourcis clavier :");
    printf("\n");
    centerText("- Flèches haut/bas : Naviguer dans les menus");
    centerText("- Entrée : Valider une sélection");
    centerText("- Échap : Retour au menu précédent");
    printf("\n");
    centerText("Thèmes : Utilisez le toggle pour basculer sombre/clair");
    printf("\n");
    centerText("Appuyez sur Entrée pour revenir au menu");
    printf(RESET);
    getchar();
}

// Icônes ASCII pour menus
void printIconHome() {
    printf("🏠 ");
}

void printIconUser() {
    printf("👤 ");
}

void printIconAdmin() {
    printf("⚙️ ");
}

void printIconProduct() {
    printf("📦 ");
}

void printIconOrder() {
    printf("📋 ");
}

// Navigation clavier (raccourcis)
int getArrowKey() {
    int ch = getch();
    if (ch == 224) { // Code spécial pour les flèches
        ch = getch();
        if (ch == 72) return 1; // Haut
        if (ch == 80) return 2; // Bas
    }
    return 0; // Pas une flèche
}

void confirmAction(const char* action) {
    printf(getThemeColor(HIGHLIGHT, "\033[38;2;0;100;200m"));
    centerText("CONFIRMATION REQUISE");
    printf(getThemeColor(TEXT_COLOR, "\033[38;2;50;50;50m"));
    printf("\n");
    char confirmMsg[100];
    sprintf(confirmMsg, "Êtes-vous sûr de vouloir %s ? (O/N) : ", action);
    centerText(confirmMsg);
    printf(RESET);
    char choix = getch();
    if (choix != 'O' && choix != 'o') {
        printf(getThemeColor(INFO, "\033[38;2;100;100;100m"));
        centerText("Action annulée.");
        printf(RESET);
        pauseConsole();
        return;
    }
    printf(getThemeColor(OK, "\033[38;2;0;150;0m"));
    centerText("Action confirmée.");
    printf(RESET);
    pauseConsole();
}
