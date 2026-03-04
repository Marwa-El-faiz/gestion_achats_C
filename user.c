#include "user.h"
#include "utils.h"
#include "admin.h"
#include "client.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
static int compteurIdClient = 1; // compteur pour générer un ID unique pour chaque client

void initializeDefaultAdmin() {
    FILE *fp = fopen("gestiondata.dat", "rb");
    if (fp != NULL) {
        user temp;
        while (fread(&temp, sizeof(user), 1, fp) == 1) {
            if (temp.role == 1) {
                fclose(fp);
                return; // Admin already exists
            }
        }
        fclose(fp);
    }

    // Create default admin
    user admin = {0};
    strcpy(admin.nom, "Admin");
    strcpy(admin.prenom, "System");
    strcpy(admin.email, "admin@system.com");
    strcpy(admin.phone, "600000000");
    strcpy(admin.password, "admin");
    strcpy(admin.username, "admin");
    admin.role = 1;
    admin.idClient = -1;

    fp = fopen("gestiondata.dat", "ab");
    if (fp != NULL) {
        fwrite(&admin, sizeof(user), 1, fp);
        fclose(fp);
        printf("Default admin created. Username: admin, Password: admin\n");
    }
}

void genererUsername(char email[50], char username[50]){
    int i=0;
    for(i=0; i<strlen(email) && email[i]!='\0'; i++){
        if(email[i]=='@' || email[i]=='\n') break;
        username[i] = email[i];
    }
    username[i]='\0';
}

void ajouteremail(user *u){
    int trouve = 0;
    COORD pos;
    do {
        pos = getCursorPosition();
        printf("\n[ Email ] :\t ");
        takeinput(u->email);
        u->email[strcspn(u->email, "\n")] = 0;
        if(strstr(u->email,"@gmail.com")!=NULL)
            trouve = 1;
        else {
            gotoxy(pos.X, pos.Y);
            printf("%*s", (int)strlen(u->email), "");
            gotoxy(pos.X, pos.Y);
        }
    } while(!trouve);
}

void ajouterphone(user *u){
    int valide=0;
    do {
        int v1=0,v2=0,v3=0,i;
        printf("\n[ Telephone  ] :\t +212-");
        takeinput(u->phone);

        for(i=0;i<strlen(u->phone);i++)
            if(u->phone[i]>='0' && u->phone[i]<='9') v1=1; else v1=0;

        if(u->phone[0]=='6'||u->phone[0]=='7'||u->phone[0]=='5') v2=1;
        if(strlen(u->phone)==9) v3=1;

        if(v1 && v2 && v3) valide=1;
        else printf("\n[[Erreur] Numero invalide !\n");
    } while(!valide);
}

void ajoutermotsdepasse(user *u){
    int valide = 0;
    do{
        printf("\n[Mot De Passe : ] :  ");
        ajouterPassword(u->password);
        if(strlen(u->password)>=8) valide=1;
    } while(!valide);
}

void signup(void) {
    user usr;
    FILE *fichier_data;
    char password2[50];
    char choixRole[50];

    clearScreen();
    printf(BG);
    printf(TITLE BOLD);
    printf("\n");
    centerText("██╗███████╗ ██████╗██████╗ ██╗██████╗ ████████╗██╗ ██████╗ ███╗   ██╗");
    centerText("██║████╗  ██║██╔════╝██╔════╝██╔══██╗██║██╔══██╗╚══██╔══╝██║██╔═══██╗████╗  ██║");
    centerText("██║██╔██╗ ██║███████╗██║     ██████╔╝██║██████╔╝   ██║   ██║██║   ██║██╔██╗ ██║");
    centerText("██║██║╚██╗██║╚════██║██║     ██╔══██╗██║██╔═══╝    ██║   ██║██║   ██║██║╚██╗██║");
    centerText("██║██║ ╚████║███████║╚██████╗██║  ██║██║██║        ██║   ██║╚██████╔╝██║ ╚████║");
    centerText("╚═╝╚═╝  ╚═══╝╚══════╝ ╚═════╝╚═╝  ╚═╝╚═╝╚═╝        ╚═╝   ╚═╝ ╚═════╝ ╚═╝  ╚═══╝");
    printf(RESET);

    do {
        printf(MENU_BG MENU_TEXT);
        printf("\n");
        centerText("┌──────────────────────────────────────────┐");
        centerText("│  1. Administrateur                       │");
        centerText("│  2. Client                               │");
        centerText("│  3. Retour au menu principal             │");
        centerText("└──────────────────────────────────────────┘");
        printf(RESET);
        printf(TEXT_COLOR "\n");
        centerText("➤ Choisissez votre rôle (1/admin, 2/client ou 3/retour) : ");
        printf(RESET);
        takeinput(choixRole);

        if (strcmp(choixRole, "1") == 0 || strcasecmp(choixRole, "admin") == 0) {
            usr.role = 1;
            usr.idClient = -1;
            break;
        } else if (strcmp(choixRole, "2") == 0 || strcasecmp(choixRole, "client") == 0) {
            usr.role = 2;
            usr.idClient = compteurIdClient++; // ID unique pour le client
            break;
        } else if (strcmp(choixRole, "3") == 0 || strcasecmp(choixRole, "retour") == 0) {
            return; // Retour au menu principal
        } else {
            printf(ERR "\n   Choix invalide ! Essayez encore.\n" RESET);
        }
    } while (1);

    clearScreen();
    printf(BG);
    printf(TITLE BOLD);
    printf("\n");
    printf("   ██╗███╗   ██╗███████╗ ██████╗██████╗ ██╗██████╗ ████████╗██╗ ██████╗ ███╗   ██╗\n");
    printf("   ██╔════╝██║████╗  ██║██╔════╝██╔════╝██╔══██╗██║██╔══██╗╚══██╔══╝██║██╔═══██╗████╗  ██║\n");
    printf("   ███████╗██║██╔██╗ ██║███████╗██║     ██████╔╝██║██████╔╝   ██║   ██║██║   ██║██╔██╗ ██║\n");
    printf("   ╚════██║██║██║╚██╗██║╚════██║██║     ██╔══██╗██║██╔═══╝    ██║   ██║██║   ██║██║╚██╗██║\n");
    printf("   ███████║██║██║ ╚████║███████║╚██████╗██║  ██║██║██║        ██║   ██║╚██████╔╝██║ ╚████║\n");
    printf("   ╚══════╝╚═╝╚═╝  ╚═══╝╚══════╝ ╚═════╝╚═╝  ╚═╝╚═╝╚═╝        ╚═╝   ╚═╝ ╚═════╝ ╚═╝  ╚═══╝\n");
    printf(RESET);

    printf(TEXT_COLOR "\n");
    centerText("┌──────────────────────────────────────────┐");
    centerText("│  Informations Personnelles               │");
    centerText("└──────────────────────────────────────────┘");
    printf(RESET);

    printf(HIGHLIGHT "\n   ➤ Nom : " RESET);
    takeinput(usr.nom);
    usr.nom[strcspn(usr.nom, "\n")] = 0;

    printf(HIGHLIGHT "\n   ➤ Prénom : " RESET);
    takeinput(usr.prenom);
    usr.prenom[strcspn(usr.prenom, "\n")] = 0;

    ajouteremail(&usr);
    ajouterphone(&usr);
    ajoutermotsdepasse(&usr);

    printf(HIGHLIGHT "\n   ➤ Confirmer le Mot De Passe : " RESET);
    ajouterPassword(password2);

    if (strcmp(usr.password, password2) != 0) {
        printf(ERR "\n   Erreur : Les mots de passe ne correspondent pas !\n" RESET);
        getch();
        return;
    }

    // Générer le username et nettoyer
    genererUsername(usr.email, usr.username);
    usr.username[strcspn(usr.username, "\n")] = 0;


    fichier_data = fopen("gestiondata.dat", "ab");
    if (fichier_data == NULL) {
        printf(ERR "Erreur : impossible d ouvrir le fichier.\n" RESET);
        return;
    }

    size_t result = fwrite(&usr, sizeof(user), 1, fichier_data);
    fclose(fichier_data);

    if (result == 1) {
        printf(OK "\n   Inscription réussie !\n" RESET);
        printf(INFO "   Votre nom d'utilisateur est : %s\n" RESET, usr.username);
    } else {
        printf(ERR "\n   Une erreur est survenue : l'inscription a échoué.\n" RESET);
    }

    getch();
}

void connecter(void) {
    char username[50];
    char code[50];
    int usrFound = 0;
    user usr;
    FILE *fp;
    int attempts = 0;
    const int maxAttempts = 2;

    while (attempts < maxAttempts) {
        clearScreen();
        printf(BG);
        printf(TITLE BOLD);
        printf("\n");
        centerText("██████╗ ██████╗ ███╗   ██╗███╗   ██╗███████╗██╗  ██╗████████╗██╗ ██████╗ ███╗   ██╗");
        centerText("██╔════╝██╔═══██╗████╗  ██║████╗  ██║██╔════╝╚██╗██╔╝╚══██╔══╝██║██╔═══██╗████╗  ██║");
        centerText("██║     ██║   ██║██╔██╗ ██║██╔██╗ ██║█████╗   ╚███╔╝    ██║   ██║██║   ██║██╔██╗ ██║");
        centerText("██║     ██║   ██║██║╚██╗██║██║╚██╗██║██╔══╝   ██╔██╗    ██║   ██║██║   ██║██║╚██╗██║");
        centerText("╚██████╗╚██████╔╝██║ ╚████║██║ ╚████║███████╗██╔╝ ██╗   ██║   ██║╚██████╔╝██║ ╚████║");
        centerText(" ╚═════╝ ╚═════╝ ╚═╝  ╚═══╝╚═╝  ╚═══╝╚══════╝╚═╝  ╚═╝   ╚═╝   ╚═╝ ╚═════╝ ╚═╝  ╚═══╝");
        printf(RESET);

        printf(TEXT_COLOR "\n");
        centerText("┌──────────────────────────────────────────┐");
        centerText("│  Connexion                               │");
        centerText("└──────────────────────────────────────────┘");
        printf(RESET);

        printf(HIGHLIGHT "\n");
        centerText("➤ Nom d'utilisateur : ");
        printf(RESET);
        takeinput(username);
        username[strcspn(username, "\n")] = 0; // Nettoyer \n

        printf(HIGHLIGHT "\n");
        centerText("➤ Mot de passe : ");
        printf(RESET);
        ajouterPassword(code);

        fp = fopen("gestiondata.dat", "rb");
        if (fp == NULL) {
            printf(ERR "\n   Erreur : impossible d'ouvrir le fichier.\n" RESET);
            pauseConsole();
            return;
        }

        usrFound = 0;
        while (fread(&usr, sizeof(user), 1, fp) == 1) {
            usr.username[strcspn(usr.username, "\n")] = 0; // Nettoyer username lu

            if (strcmp(usr.username, username) == 0) {
                usrFound = 1;
                if (strcmp(usr.password, code) == 0) {
                    clearScreen();
                    printf(BG TITLE BOLD "\n   BIENVENUE %s %s\n" RESET, usr.nom, usr.prenom);
                    if (usr.role == 1) {
                        printf(OK "\n   Mode : Administrateur\n" RESET);
                        pauseConsole();
                        menuAdmin();
                    } else {
                        printf(OK "\n   Mode : Client\n" RESET);
                        pauseConsole();
                        menuClient(usr.idClient);
                    }
                    fclose(fp);
                    return;
                } else {
                    printf(ERR "\n   Mot de passe incorrect !\n" RESET);
                    break;
                }
            }
        }

        if (!usrFound) {
            printf(ERR "\n   Utilisateur introuvable !\n" RESET);
        }

        fclose(fp);

        attempts++;
        if (attempts < maxAttempts) {
            printf(INFO "\n   Tentative %d/%d. Appuyez sur ENTRÉE pour réessayer.\n" RESET, attempts, maxAttempts - 1);
            getch();
        } else {
            printf(ERR "\n   Nombre maximum de tentatives atteint. Retour au menu principal.\n" RESET);
            pauseConsole();
            return;
        }
    }
}
