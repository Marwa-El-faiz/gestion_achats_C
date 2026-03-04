#include "admin.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "utils.h"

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
void viderBuffer(){
    int c;
    while((c = getchar()) != '\n' && c != EOF);
}
int menuAdmin(){
    int choix;
    do {
        clearScreen();
        printf(BG);
        printf(TITLE BOLD);
        printf("\n");
        centerText(" █████╗ ██████╗ ███╗   ███╗██╗███╗   ██╗");
        centerText("██╔══██╗██╔══██╗████╗ ████║██║████╗  ██║");
        centerText("███████║██║  ██║██╔████╔██║██║██╔██╗ ██║");
        centerText("██╔══██║██║  ██║██║╚██╔╝██║██║██║╚██╗██║");
        centerText("██║  ██║██████╔╝██║ ╚═╝ ██║██║██║ ╚████║");
        centerText("╚═╝  ╚═╝╚═════╝ ╚═╝     ╚═╝╚═╝╚═╝  ╚═══╝");
        printf(RESET);

        printf(MENU_BG MENU_TEXT);
        printf("\n");
        centerText("┌────────────────────────────────────────────────┐");
        centerText("│  1. Gestion des produits                 │");
        centerText("│  2. Gestion des stocks                   │");
        centerText("│  3. Gestion des commandes                │");
        centerText("│  4. Statistiques                         │");
        centerText("│  5. Quitter                              │");
        centerText("└────────────────────────────────────────────────┘");
        printf(RESET);
        printf(TEXT_COLOR "\n   ➤ Votre choix : " RESET);
        scanf("%d",&choix);
        switch(choix){
            case 1 : menuGestionProduits();break;
            case 2 : menuGestionStocks() ;break;
            case 3 : menuGestionCommandes();break;
            case 4 : afficherStatistiques()   ;break;
            case 5 : afficherSortie();break;
            default :
                printf(ERR "\n   Choix invalide ! Essayer encore.\n" RESET);
                pauseConsole();}

    }while(choix !=5);
    return choix;
}
void menuGestionProduits(){
    int choix ;
    do {
        clearScreen();
        printf(BG TITLE BOLD);
        centerText("GESTION DES PRODUITS");
        printf(RESET);
        printf(MENU_BG MENU_TEXT);
        centerText("┌───────────────────────────────────────────┐");
        centerText("│  1. Ajouter un produit              │");
        centerText("│  2. Modifier un produit             │");
        centerText("│  3. Supprimer un produit            │");
        centerText("│  4. Rechercher un produit           │");
        centerText("│  5. Retour                          │");
        centerText("│  6. Quitter                         │");
        centerText("└───────────────────────────────────────────┘");
        printf(RESET);
        printf(TEXT_COLOR);
        centerText("➤ Votre choix : ");
        printf(RESET);
        scanf("%d", &choix);
        switch (choix){
            case 1 :{
                produit p;
                ajouterProduit(&p);break;}
            case 2 :{
                produit p1;
                 modifierProduit(&p1) ;break;}
            case 3 :{
                produit p2;
                supprimerProduit(&p2);break;}
            case 4 :rechercherProduit();break;
            case 5 : return;
            case 6 : afficherSortie();break;
            default:
                printf(ERR "\n   Choix invalide ! Essayer encore.\n" RESET);
                pauseConsole();

        }

    }while (choix!=5 && choix!=6);
}
void menuGestionStocks() {
    int choix;

    do {
        clearScreen();
        printf(BG);
        printf(TITLE BOLD);
        printf("\n");
        centerText(" ██████╗ ███████╗███████╗████████╗██╗ ██████╗ ███╗   ██╗");
        centerText("██╔════╝ ██╔════╝██╔════╝╚══██╔══╝██║██╔═══██╗████╗  ██║");
        centerText("██║  ███╗█████╗  ███████╗   ██║   ██║██║   ██║██╔██╗ ██║");
        centerText("██║   ██║██╔══╝  ╚════██║   ██║   ██║██║   ██║██║╚██╗██║");
        centerText("╚██████╔╝███████╗███████║   ██║   ██║╚██████╔╝██║ ╚████║");
        centerText(" ╚═════╝ ╚══════╝╚══════╝   ╚═╝   ╚═╝ ╚═════╝ ╚═╝  ╚═══╝");
        printf("\n");
        centerText("GESTION DES STOCKS");
        printf(RESET);
        printf(MENU_BG MENU_TEXT);
        centerText("┌───────────────────────────────────────────┐");
        centerText("│  1. Ajouter au stock                │");
        centerText("│  2. Retirer du stock                │");
        centerText("│  3. Verifier Alertes Stock          │");
        centerText("│  4. Afficher les produits           │");
        centerText("│  5. Exporter le stock en Excel (CSV)│");
        centerText("│  6. Ajouter un nouveau produit      │");
        centerText("│  7. Retour                          │");
        centerText("│  8. Quitter                         │");
        centerText("└───────────────────────────────────────────┘");
        printf(RESET);
        printf(TEXT_COLOR "\n   ➤ Votre choix : " RESET);
        scanf("%d", &choix);
        viderBuffer();

        switch (choix) {
            case 1: ajouterStock(); break;
            case 2: retirerStock() ; break;
            case 3:  verifierAlertesStock(); break;
            case 4: afficherProduits(); break;
            case 5: exporterProduitsCSV(); break;
            case 6: {
                produit p;
                ajouterProduit(&p);
                break;
            }
            case 7: return;
            case 8: afficherSortie(); break;
            default:
                printf(ERR "\n   Choix invalide ! Essayer encore.\n" RESET);
                pauseConsole();
        }

    } while (choix != 8);
}

void initializeDefaultProducts() {
    FILE *fp = fopen("projet new version/produit.dat", "rb");
    if (fp != NULL) {
        // Check if file has products
        produit temp;
        if (fread(&temp, sizeof(produit), 1, fp) == 1) {
            fclose(fp);
            return; // File exists and has products, no need to initialize
        }
        fclose(fp);
    }

    // File doesn't exist or is empty, add default products
    fp = fopen("projet new version/produit.dat", "ab");
    if (fp == NULL) {
        printf("Erreur : impossible de creer le fichier projet new version/produit.dat\n");
        return;
    }

    produit p1 = {1, "Ordinateur Portable", 5000.0, 10, "Ordinateur portable performant", "Informatique", "Disponible", "Dell", "2023-10-01", "123456789"};
    produit p2 = {2, "Souris", 50.0, 20, "Souris optique", "Accessoires", "Disponible", "Logitech", "2023-10-02", "987654321"};
    produit p3 = {3, "Clavier", 100.0, 15, "Clavier mécanique", "Accessoires", "Disponible", "Corsair", "2023-10-03", "456789123"};

    fwrite(&p1, sizeof(produit), 1, fp);
    fwrite(&p2, sizeof(produit), 1, fp);
    fwrite(&p3, sizeof(produit), 1, fp);

    fclose(fp);
    printf("Produits par defaut ajoutes automatiquement.\n");
}

void verifier_id (produit *p ){
    int dernier_id = 0;
    produit tmp;
    FILE *fp;
    fp = fopen("projet new version/produit.dat","rb");
    if (fp==NULL){
        printf("impossible d ouvrir le fichier !");
         p->id = 1;
       return;
    }
        while((fread(&tmp,sizeof(produit),1,fp)==1)){
                if (tmp.id>dernier_id){
                    dernier_id=tmp.id;
                }
        }

fclose(fp);
 p->id=dernier_id+1;
}
void takeinput_2(char *ch, int taille){
    if(fgets(ch, taille, stdin) != NULL){
        ch[strcspn(ch, "\n")] = 0; // supprime le '\n' final
    }
}
void ajouterProduit(produit *p) {
    viderBuffer();
    char choix;
    do{
    clearScreen();
    char title[100]; sprintf(title, "%sAJOUTER UN PRODUIT%s", BG TITLE BOLD, RESET);
    centerText(title);

    verifier_id(p); // ID automatique

    // Nom
    do {
        char prompt[100]; sprintf(prompt, "%s➤ Nom : %s", HIGHLIGHT, RESET);
        centerText(prompt);
        takeinput_2(p->nom, sizeof(p->nom));
    } while(strlen(p->nom) == 0);

    // Prix
    int valid;
    do {
        char prompt[100]; sprintf(prompt, "%s➤ Prix : %s", HIGHLIGHT, RESET);
        centerText(prompt);
        valid = scanf("%f", &p->prix);
        viderBuffer();
        if (!valid || p->prix <= 0) {
            char error[100]; sprintf(error, "%sErreur : entrez un prix valide > 0.%s", ERR, RESET);
            centerText(error);
            p->prix = -1;
        }
    } while(p->prix <= 0);

    // Quantité
    do {
        char prompt[100]; sprintf(prompt, "%s➤ Quantite : %s", HIGHLIGHT, RESET);
        centerText(prompt);
        valid = scanf("%d", &p->quantite);
        viderBuffer();
        if (!valid || p->quantite < 0) {
            char error[100]; sprintf(error, "%sErreur : entrez une quantité >= 0.%s", ERR, RESET);
            centerText(error);
            p->quantite = -1;
        }
    } while(p->quantite < 0);

    // Description
    char prompt[100]; sprintf(prompt, "%s➤ Description : %s", HIGHLIGHT, RESET);
    centerText(prompt);
    takeinput_2(p->description,sizeof(p->description));

    // Sauvegarde
    FILE *fp = fopen("projet new version/produit.dat","ab");
    if(fp != NULL){
        fwrite(p, sizeof(produit), 1, fp);
        fclose(fp);
        char success[100]; sprintf(success, "%sProduit ajoute et enregistre avec succes !%s", OK, RESET);
        centerText(success);
    } else {
        char error[100]; sprintf(error, "%sErreur : impossible d ouvrir le fichier pour sauvegarde.%s", ERR, RESET);
        centerText(error);
    }

     char choicePrompt[100]; sprintf(choicePrompt, "%s➤ Voulez-vous ajouter un autre produit ? (O/N) : %s", HIGHLIGHT, RESET);
     centerText(choicePrompt);
        scanf(" %c", &choix);
        viderBuffer();


}while (choix == 'O' || choix == 'o');}
void afficherProduits(){
    clearScreen();
    printf(BG TITLE BOLD);
    centerText("LISTE DES PRODUITS");
    printf(RESET);

    produit p ;
    FILE *fp=fopen("projet new version/produit.dat","rb");
    if (fp==NULL){
        char error[100]; sprintf(error, "%sImpossible d'ouvrir le fichier !%s", ERR, RESET);
        centerText(error);
        pauseConsole();
        return;
    }

    int found = 0;
    printf(MENU_BG MENU_TEXT "\n   +------+----------------------+----------+-------+----------------------+\n");
    printf("   | %-4s | %-20s | %-8s | %-5s | %-20s |\n", "ID", "Nom", "Prix", "Qte", "Description");
    printf("   +------+----------------------+----------+-------+----------------------+\n" RESET);

    while (fread(&p, sizeof(produit), 1, fp) == 1) {
        found = 1;
        char desc[21];
        strncpy(desc, p.description, 20);
        desc[20] = '\0';
        printf(TEXT_COLOR "   | %-4d | %-20s | %-8.2f | %-5d | %-20s |\n", p.id, p.nom, p.prix, p.quantite, desc);
    }

    if (!found) {
        printf(TEXT_COLOR "   Aucun produit enregistre.\n" RESET);
    } else {
        printf(MENU_BG "   +------+----------------------+----------+-------+----------------------+\n" RESET);
    }
    fclose(fp);
    pauseConsole();
}
void modifierProduit(produit *p){
    clearScreen();
    printf(BG TITLE BOLD);
    centerText("MODIFICATION D'UN PRODUIT");
    printf(RESET);
    int id_p;
    int found = 0;
    char champ[50];
    int valide;

    FILE *fp = fopen("projet new version/produit.dat", "rb+");
    if (fp == NULL) {
        char error[100]; sprintf(error, "%sImpossible d'ouvrir le fichier !%s", ERR, RESET);
        centerText(error);
        pauseConsole();
        return;
    }

    char prompt[100]; sprintf(prompt, "%s➤ ID du produit : %s", HIGHLIGHT, RESET);
    centerText(prompt);
    scanf("%d", &id_p);
    viderBuffer();

    produit temp;

    while (fread(&temp, sizeof(produit), 1, fp) == 1) {

        if (temp.id == id_p) {
            found = 1;

            clearScreen();
            printf(BG TITLE BOLD);
            char title[100];
            sprintf(title, "INFORMATIONS ACTUELLES DU PRODUIT %d", id_p);
            centerText(title);
            printf(RESET);
            printf(MENU_BG MENU_TEXT);
            centerText("+------+----------------------+----------+-------+----------------------+");
            centerText("| ID   | Nom                  | Prix     | Qte   | Description          |");
            centerText("+------+----------------------+----------+-------+----------------------+");
            printf(RESET);
            char desc[21];
            strncpy(desc, temp.description, 20);
            desc[20] = '\0';
            char line[100];
            sprintf(line, "| %-4d | %-20s | %-8.2f | %-5d | %-20s |", temp.id, temp.nom, temp.prix, temp.quantite, desc);
            printf(TEXT_COLOR);
            centerText(line);
            printf(RESET);
            printf(MENU_BG);
            centerText("+------+----------------------+----------+-------+----------------------+");
            printf(RESET);

            *p = temp;
            do {
                valide = 1;
                printf(HIGHLIGHT "\n   ➤ Entrer le nom du champ a modifier (nom/prix/quantite/description) : " RESET);
                takeinput_2(champ, sizeof(champ));

                if (strcmp(champ, "nom") == 0) {
                    printf(HIGHLIGHT "   ➤ Nouveau nom : " RESET);
                    takeinput_2(p->nom, sizeof(p->nom));
                }
                else if (strcmp(champ, "prix") == 0) {
                    printf(HIGHLIGHT "   ➤ Nouveau prix : " RESET);
                    scanf("%f", &p->prix);
                    viderBuffer();
                }
                else if (strcmp(champ, "quantite") == 0) {
                    printf(HIGHLIGHT "   ➤ Nouvelle quantite : " RESET);
                    scanf("%d", &p->quantite);
                    viderBuffer();
                }
                else if (strcmp(champ, "description") == 0) {
                    printf(HIGHLIGHT "   ➤ Nouvelle description : " RESET);
                    takeinput_2(p->description, sizeof(p->description));
                }
                else {
                    printf(ERR "   Champ '%s' invalide !\n" RESET, champ);
                    valide = 0;
                }

            } while (!valide);

            // revenir en arrière pour réécrire
            fseek(fp, -sizeof(produit), SEEK_CUR);
            fwrite(p, sizeof(produit), 1, fp);

            printf(OK "\n   Produit modifie avec succes !\n" RESET);
            break;
        }
    }

    if (!found) {
        printf(ERR "   Aucun produit trouve avec cet ID !\n" RESET);
    }

    fclose(fp);
    pauseConsole();
}
void supprimerProduit(produit *p){
    clearScreen();
    printf(BG TITLE BOLD);
    centerText("SUPPRESSION D'UN PRODUIT");
    printf(RESET);
    int id_s;
    FILE *fp;
    produit tmp;
    int found =0;
    fp=fopen("projet new version/produit.dat", "rb");
    if (fp == NULL) {
        char error[100]; sprintf(error, "%sImpossible d'ouvrir le fichier !%s", ERR, RESET);
        centerText(error);
        pauseConsole();
        return;
    }
    FILE *ftmp = fopen("projet new version/temp.dat", "wb");
    if (ftmp == NULL) {
        char error[100]; sprintf(error, "%sImpossible de creer le fichier temporaire !%s", ERR, RESET);
        centerText(error);
        fclose(fp);
        pauseConsole();
        return;
    }
    char prompt[100]; sprintf(prompt, "%s➤ ID du Produit : %s", HIGHLIGHT, RESET);
    centerText(prompt);
    scanf("%d",&id_s);viderBuffer();
    while(fread(&tmp,sizeof(produit),1,fp)==1){
            if (tmp.id ==id_s){
                found =1;
                continue;
    }
    fwrite(&tmp,sizeof(produit),1,ftmp);
}

     fclose(fp);
    fclose(ftmp);

    if (!found) {
        printf(ERR "   Aucun produit trouve avec cet ID !\n" RESET);
        remove("projet new version/temp.dat");
        pauseConsole();
        return;
    }
  remove("projet new version/produit.dat");
    rename("projet new version/temp.dat", "projet new version/produit.dat");

    printf(OK "\n   Produit supprime avec succes !\n" RESET);
    pauseConsole();
}
void rechercherProduit(){
int choix ;
    do {
        clearScreen();
        printf(BG TITLE BOLD);
        centerText("MENU DE RECHERCHE");
        printf(RESET);
        printf(MENU_BG MENU_TEXT "\n");
        centerText("┌─────────────────────────────────────────────┐");
        centerText("│  1. Rechercher un produit par ID            │");
        centerText("│  2. Rechercher un produit par nom           │");
        centerText("│  3. Trier les produits                      │");
        centerText("│  4. Afficher les produits en rupture        │");
        centerText("│  5. Afficher les produits avec stock faible │");
        centerText("│  6. Retour                                  │");
        centerText("└─────────────────────────────────────────────┘");
        printf(RESET);
        printf(TEXT_COLOR);
        centerText("➤ Votre choix : ");
        printf(RESET);
        scanf("%d", &choix);
        viderBuffer();
        switch (choix){
            case 1 :rechercherParID() ;break;
            case 2 : rechercherParNom();break;
            case 3 : rechercherPartrie();break;
            case 4 : quantiteNull();break;
            case 5 : quantiteseuil();break;
            case 6 : return;
            default:
                printf(ERR "\n   Choix invalide ! Essayer encore.\n" RESET);
                pauseConsole();

        }

    }while (choix!=6);





}
void rechercherParID(){
    int id_r;
    produit p;
    int found =0;
    FILE *fp=fopen("projet new version/produit.dat","rb");
    if (fp==NULL){
        printf(ERR "Impossible d ouvrir le fichier !" RESET);
        pauseConsole();
        return;
    }
    printf(TEXT_COLOR "ID du produit : " RESET);scanf("%d",&id_r);viderBuffer();
    while (fread(&p, sizeof(produit), 1, fp) == 1) {
        if(p.id==id_r){
            found = 1;
            clearScreen();
            printf(BG TITLE BOLD);
            centerText("DETAILS DU PRODUIT");
            printf(RESET);
            printf(MENU_BG MENU_TEXT "\n   +------+----------------------+----------+-------+----------------------+\n");
            printf("   | %-4s | %-20s | %-8s | %-5s | %-20s |\n", "ID", "Nom", "Prix", "Qte", "Description");
            printf("   +------+----------------------+----------+-------+----------------------+\n" RESET);
            char desc[21];
            strncpy(desc, p.description, 20);
            desc[20] = '\0';
            printf(TEXT_COLOR "   | %-4d | %-20s | %-8.2f | %-5d | %-20s |\n", p.id, p.nom, p.prix, p.quantite, desc);
            printf(MENU_BG "   +------+----------------------+----------+-------+----------------------+\n" RESET);
            break;
        }
    }
    if (!found) {
        printf(ERR "Aucun produit avec cet ID !\n" RESET);
    }
    fclose(fp);
    pauseConsole();
}
void rechercherParNom() {
    char nom_r[100];
    produit p;
    int found = 0;
    FILE *fp = fopen("projet new version/produit.dat", "rb");
    if (fp == NULL) {
        printf(ERR "Impossible d'ouvrir le fichier !" RESET);
        pauseConsole();
        return;
    }
    viderBuffer();
    clearScreen();
    printf(BG TITLE BOLD);
    centerText("RECHERCHE PAR NOM");
    printf(RESET);
    printf(TEXT_COLOR "Nom a rechercher : " RESET);
    takeinput_2(nom_r, sizeof(nom_r));
    clearScreen();
    printf(BG TITLE BOLD "\n   RESULTATS DE RECHERCHE\n" RESET);
    printf(MENU_BG MENU_TEXT "\n   +------+----------------------+----------+-------+----------------------+\n");
    printf("   | %-4s | %-20s | %-8s | %-5s | %-20s |\n", "ID", "Nom", "Prix", "Qte", "Description");
    printf("   +------+----------------------+----------+-------+----------------------+\n" RESET);

    while (fread(&p, sizeof(produit), 1, fp) == 1) {
        if (strstr(p.nom, nom_r) != NULL || strstr(p.description, nom_r) != NULL) {
            found = 1;
            char desc[21];
            strncpy(desc, p.description, 20);
            desc[20] = '\0';
            printf(TEXT_COLOR "   | %-4d | %-20s | %-8.2f | %-5d | %-20s |\n", p.id, p.nom, p.prix, p.quantite, desc);
        }
    }

    if (!found) {
        printf(TEXT_COLOR "   Aucun produit trouve avec ce nom.\n" RESET);
    } else {
        printf(MENU_BG "   +------+----------------------+----------+-------+----------------------+\n" RESET);
    }

    fclose(fp);
    pauseConsole();
}
void rechercherPartrie(){
int choix ;
    do {
        clearScreen();
        printf(BG TITLE BOLD);
        centerText("MENU DE TRI");
        printf(RESET);
        printf(MENU_BG MENU_TEXT "\n");
        centerText("┌─────────────────────────────────────┐");
        centerText("│  1. Par prix croissant              │");
        centerText("│  2. Par prix decroissant            │");
        centerText("│  3. Par quantite                    │");
        centerText("│  4. Retour                          │");
        centerText("└─────────────────────────────────────┘");
        printf(RESET);
        printf(TEXT_COLOR);
        centerText("➤ Votre choix : ");
        printf(RESET);
        scanf("%d", &choix);
        viderBuffer();
        switch (choix){
            case 1 : rechercherPartrieCroiss();break;
            case 2 : rechercherPartrieDecroiss();break;
            case 3 : rechercherParquantite();break;
            case 4 : return;
            default:
                printf(ERR "\n   Choix invalide ! Essayer encore.\n" RESET);
                pauseConsole();

        }

    }while (choix!=4);



}
void triSelectionPrixCroissant(produit tab[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++) {
            if (tab[j].prix < tab[minIdx].prix) {
                minIdx = j;
            }
        }
        if (minIdx != i) {
            produit temp = tab[i];
            tab[i] = tab[minIdx];
            tab[minIdx] = temp;
        }
    }
}
void trieSelectionPrixDecroissant(produit tab[],int n){
    for (int i=0;i<n-1;i++){
        int maxIdx =i;
        for (int j=i+1;j<n;j++){
             if (tab[j].prix > tab[maxIdx].prix) {
                maxIdx = j;
            }
            }
        if (maxIdx != i){
            produit temp = tab[i];
            tab[i] = tab[maxIdx];
            tab[maxIdx] = temp;}
    }
}
void rechercherPartrieCroiss() {
    FILE *fp = fopen("projet new version/produit.dat", "rb");
    if (fp == NULL) {
        printf(ERR "Impossible d'ouvrir le fichier !" RESET);
        pauseConsole();
        return;
    }

    // Compter le nombre de produits
    fseek(fp, 0, SEEK_END);
    long taille = ftell(fp);
    int n = taille / sizeof(produit);
    rewind(fp);

    if (n == 0) {
        clearScreen();
        printf(BG TITLE BOLD "\n   TRI PAR PRIX CROISSANT\n" RESET);
        printf(TEXT_COLOR "   Aucun produit enregistre.\n" RESET);
        fclose(fp);
        pauseConsole();
        return;
    }

    // Lire tous les produits dans un tableau
    produit *tab = malloc(n * sizeof(produit));
    if (tab == NULL) {
        printf(ERR "Erreur d'allocation memoire !" RESET);
        fclose(fp);
        pauseConsole();
        return;
    }
    fread(tab, sizeof(produit), n, fp);
    fclose(fp);

    // Tri par sélection par prix croissant
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++) {
            if (tab[j].prix < tab[minIdx].prix) {
                minIdx = j;
            }
        }
        if (minIdx != i) {
            produit tmp = tab[i];
            tab[i] = tab[minIdx];
            tab[minIdx] = tmp;
        }
    }

    clearScreen();
    printf(BG TITLE BOLD "\n   TRI PAR PRIX CROISSANT\n" RESET);
    printf(MENU_BG MENU_TEXT "\n   +------+----------------------+----------+-------+----------------------+\n");
    printf("   | %-4s | %-20s | %-8s | %-5s | %-20s |\n", "ID", "Nom", "Prix", "Qte", "Description");
    printf("   +------+----------------------+----------+-------+----------------------+\n" RESET);

    for (int i = 0; i < n; i++) {
        char desc[21];
        strncpy(desc, tab[i].description, 20);
        desc[20] = '\0';
        printf(TEXT_COLOR "   | %-4d | %-20s | %-8.2f | %-5d | %-20s |\n", tab[i].id, tab[i].nom, tab[i].prix, tab[i].quantite, desc);
    }

    printf(MENU_BG "   +------+----------------------+----------+-------+----------------------+\n" RESET);

    free(tab);
    pauseConsole();
}
void rechercherPartrieDecroiss() {
    FILE *fp = fopen("projet new version/produit.dat", "rb");
    if (fp == NULL) {
        printf(ERR "Impossible d'ouvrir le fichier !" RESET);
        pauseConsole();
        return;
    }

    // Compter le nombre de produits
    fseek(fp, 0, SEEK_END);
    long taille = ftell(fp);
    int n = taille / sizeof(produit);
    rewind(fp);

    if (n == 0) {
        clearScreen();
        printf(BG TITLE BOLD "\n   TRI PAR PRIX DECROISSANT\n" RESET);
        printf(TEXT_COLOR "   Aucun produit enregistre.\n" RESET);
        fclose(fp);
        pauseConsole();
        return;
    }

    // Lire tous les produits dans un tableau
    produit *tab = malloc(n * sizeof(produit));
    if (tab == NULL) {
        printf(ERR "Erreur d'allocation memoire !" RESET);
        fclose(fp);
        pauseConsole();
        return;
    }
    fread(tab, sizeof(produit), n, fp);
    fclose(fp);

    // Tri par sélection par prix decroissant
    for (int i = 0; i < n - 1; i++) {
        int maxIdx = i;
        for (int j = i + 1; j < n; j++) {
            if (tab[j].prix > tab[maxIdx].prix) {
                maxIdx = j;
            }
        }
        if (maxIdx != i) {
            produit tmp = tab[i];
            tab[i] = tab[maxIdx];
            tab[maxIdx] = tmp;
        }
    }

    clearScreen();
    printf(BG TITLE BOLD "\n   TRI PAR PRIX DECROISSANT\n" RESET);
    printf(MENU_BG MENU_TEXT "\n   +------+----------------------+----------+-------+----------------------+\n");
    printf("   | %-4s | %-20s | %-8s | %-5s | %-20s |\n", "ID", "Nom", "Prix", "Qte", "Description");
    printf("   +------+----------------------+----------+-------+----------------------+\n" RESET);

    for (int i = 0; i < n; i++) {
        char desc[21];
        strncpy(desc, tab[i].description, 20);
        desc[20] = '\0';
        printf(TEXT_COLOR "   | %-4d | %-20s | %-8.2f | %-5d | %-20s |\n", tab[i].id, tab[i].nom, tab[i].prix, tab[i].quantite, desc);
    }

    printf(MENU_BG "   +------+----------------------+----------+-------+----------------------+\n" RESET);

    free(tab);
    pauseConsole();
}
void rechercherParquantite(){
    FILE *fp = fopen("projet new version/produit.dat", "rb");
    if (fp == NULL) {
        printf(ERR "Impossible d'ouvrir le fichier !" RESET);
        pauseConsole();
        return;
    }

    // Compter le nombre de produits
    fseek(fp, 0, SEEK_END);
    long taille = ftell(fp);
    int n = taille / sizeof(produit);
    rewind(fp);

    if (n == 0) {
        clearScreen();
        printf(BG TITLE BOLD "\n   TRI PAR QUANTITE DECROISSANT\n" RESET);
        printf(TEXT_COLOR "   Aucun produit enregistre.\n" RESET);
        fclose(fp);
        pauseConsole();
        return;
    }

    // Lire tous les produits dans un tableau
    produit *tab = malloc(n * sizeof(produit));
    if (tab == NULL) {
        printf(ERR "Erreur d'allocation memoire !" RESET);
        fclose(fp);
        pauseConsole();
        return;
    }
    fread(tab, sizeof(produit), n, fp);
    fclose(fp);

    for (int i = 0; i < n - 1; i++) {
        int maxIdx = i;
        for (int j = i + 1; j < n; j++) {
            if (tab[j].quantite > tab[maxIdx].quantite) {
                maxIdx = j;
            }
        }
        if (maxIdx != i) {
            produit tmp = tab[i];
            tab[i] = tab[maxIdx];
            tab[maxIdx] = tmp;
        }
    }

    clearScreen();
    printf(BG TITLE BOLD "\n   TRI PAR QUANTITE DECROISSANT\n" RESET);
    printf(MENU_BG MENU_TEXT "\n   +------+----------------------+----------+-------+----------------------+\n");
    printf("   | %-4s | %-20s | %-8s | %-5s | %-20s |\n", "ID", "Nom", "Prix", "Qte", "Description");
    printf("   +------+----------------------+----------+-------+----------------------+\n" RESET);

    for (int i = 0; i < n; i++) {
        char desc[21];
        strncpy(desc, tab[i].description, 20);
        desc[20] = '\0';
        printf(TEXT_COLOR "   | %-4d | %-20s | %-8.2f | %-5d | %-20s |\n", tab[i].id, tab[i].nom, tab[i].prix, tab[i].quantite, desc);
    }

    printf(MENU_BG "   +------+----------------------+----------+-------+----------------------+\n" RESET);

    free(tab);
    pauseConsole();
}
void quantiteNull(){
    produit p;
    int found = 0;
    FILE *fp = fopen("projet new version/produit.dat","rb");
    if (fp == NULL){
        printf(ERR "Impossible d'ouvrir le fichier !" RESET);
        pauseConsole();
        return;
    }
    clearScreen();
    printf(BG TITLE BOLD "\n   PRODUITS EN RUPTURE DE STOCK\n" RESET);
    printf(MENU_BG MENU_TEXT "\n   +------+----------------------+----------+-------+----------------------+\n");
    printf("   | %-4s | %-20s | %-8s | %-5s | %-20s |\n", "ID", "Nom", "Prix", "Qte", "Description");
    printf("   +------+----------------------+----------+-------+----------------------+\n" RESET);

    while ((fread(&p,sizeof(produit),1,fp))==1){
        if (p.quantite==0){
            found =1;
            char desc[21];
            strncpy(desc, p.description, 20);
            desc[20] = '\0';
            printf(TEXT_COLOR "   | %-4d | %-20s | %-8.2f | %-5d | %-20s |\n", p.id, p.nom, p.prix, p.quantite, desc);
        }
    }

    if (!found){
        printf(TEXT_COLOR "   Aucun produit en rupture de stock.\n" RESET);
    } else {
        printf(MENU_BG "   +------+----------------------+----------+-------+----------------------+\n" RESET);
    }
    fclose(fp);
    pauseConsole();
}
void quantiteseuil(){
    produit p;
    int found = 0;
    int seuil;
    FILE *fp = fopen("projet new version/produit.dat","rb");
    if (fp == NULL){
        printf(ERR "Impossible d'ouvrir le fichier !" RESET);
        pauseConsole();
        return;
    }
    printf(TEXT_COLOR "Entrer le seuil de quantite : " RESET); scanf("%d",&seuil); viderBuffer();
    clearScreen();
    printf(BG TITLE BOLD "\n   PRODUITS AVEC STOCK FAIBLE (≤ %d)\n" RESET, seuil);
    printf(MENU_BG MENU_TEXT "\n   +------+----------------------+----------+-------+----------------------+\n");
    printf("   | %-4s | %-20s | %-8s | %-5s | %-20s |\n", "ID", "Nom", "Prix", "Qte", "Description");
    printf("   +------+----------------------+----------+-------+----------------------+\n" RESET);

    while ((fread(&p,sizeof(produit),1,fp))==1){
        if (p.quantite <= seuil){
            found = 1;
            char desc[21];
            strncpy(desc, p.description, 20);
            desc[20] = '\0';
            printf(TEXT_COLOR "   | %-4d | %-20s | %-8.2f | %-5d | %-20s |\n", p.id, p.nom, p.prix, p.quantite, desc);
        }
    }

    if (!found){
        printf(TEXT_COLOR "   Aucun produit avec stock ≤ %d.\n" RESET, seuil);
    } else {
        printf(MENU_BG "   +------+----------------------+----------+-------+----------------------+\n" RESET);
    }
    fclose(fp);
    pauseConsole();
}
void menuGestionCommandes() {
    int choix;
    do {
        clearScreen();
        printf(BG TITLE BOLD);
        centerText("GESTION DES COMMANDES");
        printf(RESET);
        printf(MENU_BG MENU_TEXT "\n");
        centerText("┌──────────────────────────────────────────┐");
        centerText("│  1. Voir toutes les commandes            │");
        centerText("│  2. Valider une commande                 │");
        centerText("│  3. Rechercher une commande par Code     │");
        centerText("│  4. Supprimer une commande               │");
        centerText("│  5. Retour                               │");
        centerText("└──────────────────────────────────────────┘");
        printf(RESET);
        printf(TEXT_COLOR);
        centerText("➤ Votre choix : ");
        printf(RESET);
        scanf("%d", &choix);
        viderBuffer(); // Important pour nettoyer l'entrée

        switch (choix) {
            case 1: voirToutesCommandes(); break;
            case 2: validerCommande(); break;
            case 3: rechercherCommandeParCode(); break;
            case 4: supprimerCommandeAdmin(); break;
            case 5: return;
            default:
                printf(ERR "\n   Choix invalide ! Essayer encore.\n" RESET);
                pauseConsole();
        }
    } while (choix != 5);
}

void voirToutesCommandes() {
    clearScreen();
    printf(BG TITLE BOLD);
    centerText("VOIR TOUTES LES COMMANDES");
    printf(RESET);

    int filtre;
    printf(MENU_BG MENU_TEXT "\n");
    centerText("┌─────────────────────────────────────┐");
    centerText("│  1. Tout afficher                   │");
    centerText("│  2. En attente seulement            │");
    centerText("│  3. Livrées seulement               │");
    centerText("└─────────────────────────────────────┘");
    printf(RESET);
    printf(TEXT_COLOR);
    centerText("➤ Votre choix : ");
    printf(RESET);
    scanf("%d", &filtre);
    viderBuffer();

    CommandeClient c;
    FILE *fp = fopen("commandes.bin", "rb");
    if (!fp) {
        printf(ERR "[ERREUR] Impossible d'ouvrir le fichier commandes.bin\n" RESET);
        pauseConsole();
        return;
    }

    printf(BG TITLE BOLD "\n   LISTE DES COMMANDES\n" RESET);
    printf(MENU_BG MENU_TEXT "\n   +-------+--------------------+-------+----------+--------------------+\n");
    printf("   | %-5s | %-18s | %-5s | %-8s | %-18s |\n", "Code", "Produit", "Qte", "Statut", "Client");
    printf("   +-------+--------------------+-------+----------+--------------------+\n" RESET);

    int found = 0;
    while (fread(&c, sizeof(CommandeClient), 1, fp) == 1) {
        int afficher = 0;
        if (filtre == 1) afficher = 1;
        else if (filtre == 2 && strcmp(c.statut, "En_attente") == 0) afficher = 1;
        else if (filtre == 3 && strcmp(c.statut, "Livree") == 0) afficher = 1;

        if (afficher) {
            found = 1;
            char prod[19], client[19];
            strncpy(prod, c.nomProduit, 18);
            prod[18] = '\0';
            strncpy(client, c.nomClient, 18);
            client[18] = '\0';

            if(strcmp(c.statut, "En_attente") == 0) printf(ERR);
            else printf(OK);

            printf("   | %-5s | %-18s | %-5d | %-8s | %-18s |\n" RESET,
                   c.code, prod, c.quantite, c.statut, client);
        }
    }
    fclose(fp);

    if (!found) {
        printf(TEXT_COLOR "   Aucune commande trouvée pour ce filtre.\n" RESET);
    } else {
        printf(MENU_BG "   +-------+--------------------+-------+----------+--------------------+\n" RESET);
    }
    pauseConsole();
}

void validerCommande() {
    clearScreen();
    char code[32];
    printf(BG TITLE BOLD);
    centerText("VALIDER UNE COMMANDE");
    printf(RESET);
    printf(HIGHLIGHT);
    centerText("➤ Entrez le Code de la commande a valider (ex: C1-001) : ");
    printf(RESET);
    takeinput(code); // Fonction de utils.h

    FILE *fp = fopen("commandes.bin", "rb");
    FILE *ft = fopen("temp.bin", "wb");

    if (fp == NULL || ft == NULL) {
        printf(ERR "\n   Erreur d'ouverture des fichiers.\n" RESET);
        if(fp) fclose(fp);
        if(ft) fclose(ft);
        pauseConsole();
        return;
    }

    CommandeClient c;
    int found = 0;

    while (fread(&c, sizeof(CommandeClient), 1, fp) == 1) {
        if (strcmp(c.code, code) == 0) {
            found = 1;
            if (strcmp(c.statut, "Livree") == 0) {
                printf(INFO "\n   [INFO] Cette commande est deja livree.\n" RESET);
            } else {
                strcpy(c.statut, "Livree");
                obtenirDate(c.dateLiv); // Met à jour la date de livraison
                printf(OK "\n   [SUCCES] Commande %s validee (Statut: Livree) !\n" RESET, c.code);
            }
        }
        fwrite(&c, sizeof(CommandeClient), 1, ft);
    }

    fclose(fp);
    fclose(ft);

    if (found) {
        remove("commandes.bin");
        rename("temp.bin", "commandes.bin");
    } else {
        remove("temp.bin");
        printf(ERR "\n   [ERREUR] Aucune commande trouvee avec ce code.\n" RESET);
    }
    pauseConsole();
}

void rechercherCommandeParCode() {
    clearScreen();
    char code[32];
    printf(BG TITLE BOLD);
    centerText("RECHERCHE COMMANDE");
    printf(RESET);
    printf(HIGHLIGHT "\n   ➤ Entrez le code : " RESET);
    takeinput(code);

    FILE *fp = fopen("commandes.bin", "rb");
    if (!fp) {
        printf(ERR "\n   Erreur fichier.\n" RESET);
        pauseConsole();
        return;
    }

    CommandeClient c;
    int found = 0;
    while (fread(&c, sizeof(CommandeClient), 1, fp) == 1) {
        if (strcmp(c.code, code) == 0) {
            found = 1;
            printf(BG TITLE BOLD "\n   DETAILS COMMANDE\n" RESET);
            printf(MENU_BG MENU_TEXT "\n   +----------------+----------------------+\n");
            printf("   | %-14s | %-20s |\n", "Champ", "Valeur");
            printf("   +----------------+----------------------+\n" RESET);
            printf(TEXT_COLOR "   | %-14s | %-20s |\n", "Code", c.code);
            printf("   | %-14s | %-20s |\n", "Client", c.nomClient);
            printf("   | %-14s | %-20d |\n", "ID Client", c.idClient);
            printf("   | %-14s | %-20s |\n", "Produit", c.nomProduit);
            printf("   | %-14s | %-20d |\n", "ID Produit", c.idProduit);
            printf("   | %-14s | %-20d |\n", "Quantite", c.quantite);
            printf("   | %-14s | %-20.2f |\n", "Prix Uni.", c.prix);
            printf("   | %-14s | %-20.2f |\n", "Total", c.prix * c.quantite);
            printf("   | %-14s | %-20s |\n", "Statut", c.statut);
            printf("   | %-14s | %-20s |\n", "Date Cmd", c.dateCmd);
            printf(MENU_BG "   +----------------+----------------------+\n" RESET);
            break;
        }
    }
    fclose(fp);

    if (!found) printf(ERR "\n   [ERREUR] Commande introuvable.\n" RESET);
    pauseConsole();
}

void supprimerCommandeAdmin() {
    clearScreen();
    char code[32];
    printf(BG TITLE BOLD);
    centerText("SUPPRIMER UNE COMMANDE (ADMIN)");
    printf(RESET);
    printf(HIGHLIGHT "\n   ➤ Entrez le code de la commande a supprimer : " RESET);
    takeinput(code);

    FILE *fp = fopen("commandes.bin", "rb");
    FILE *ft = fopen("temp.bin", "wb");
    if (!fp || !ft) {
        printf(ERR "\n   Erreur d'ouverture des fichiers.\n" RESET);
        pauseConsole();
        return;
    }

    CommandeClient c;
    int found = 0;

    while (fread(&c, sizeof(CommandeClient), 1, fp) == 1) {
        if (strcmp(c.code, code) == 0) {
            found = 1;
            // Optionnel : On peut remettre le stock ici si on veut
            // reduireStockProduit(c.idProduit, -c.quantite);
            printf(OK "\n   [SUCCES] Commande %s supprimee.\n" RESET, c.code);
            continue; // On ne l'écrit pas dans le fichier temporaire
        }
        fwrite(&c, sizeof(CommandeClient), 1, ft);
    }

    fclose(fp);
    fclose(ft);

    if (found) {
        remove("commandes.bin");
        rename("temp.bin", "commandes.bin");
    } else {
        remove("temp.bin");
        printf(INFO "\n   [INFO] Commande introuvable.\n" RESET);
    }
    pauseConsole();
}
void afficherStatistiques() {
    system("cls");
    FILE *fpProd = fopen("projet new version/produit.dat", "rb");
    FILE *fpCmd = fopen("commandes.bin", "rb");

    int nbProduits = 0;
    int stockTotal = 0;
    float valeurStock = 0;
    
    int nbCommandes = 0;
    int commandesEnAttente = 0;
    float chiffreAffaires = 0;

    produit p;
    CommandeClient c;

    // Analyse des produits
    if (fpProd) {
        while (fread(&p, sizeof(produit), 1, fpProd) == 1) {
            nbProduits++;
            stockTotal += p.quantite;
            valeurStock += (p.quantite * p.prix);
        }
        fclose(fpProd);
    }

    // Analyse des commandes
    if (fpCmd) {
        while (fread(&c, sizeof(CommandeClient), 1, fpCmd) == 1) {
            nbCommandes++;
            if (strcmp(c.statut, "En_attente") == 0) {
                commandesEnAttente++;
            }
            // On considère le CA sur toutes les commandes ou seulement les livrées ? 
            // Ici prenons tout :
            chiffreAffaires += (c.prix * c.quantite);
        }
        fclose(fpCmd);
    }

    printf("\n==================== TABLEAU DE BORD ====================\n\n");

    setColor(CYAN); // Cyan pour Produits
    printf(" [STOCK]\n");
    printf("  - Nombre de references : %d\n", nbProduits);
    printf("  - Quantite totale      : %d unites\n", stockTotal);
    printf("  - Valeur du stock      : %.2f DH\n\n", valeurStock);

    setColor(GREEN); // Vert pour Ventes
    printf(" [VENTES]\n");
    printf("  - Total Commandes      : %d\n", nbCommandes);
    setColor(RED); // Rouge pour l'urgence
    printf("  - Commandes a traiter  : %d\n", commandesEnAttente);
    setColor(YELLOW); // Jaune pour l'argent
    printf("  - Chiffre d'Affaires   : %.2f DH\n", chiffreAffaires);

    setColor(WHITE); // Blanc
    printf("\n=========================================================\n");
    system("pause");
}
void verifierAlertesStock() {
    FILE *fp = fopen("projet new version/produit.dat", "rb");
    if (!fp) return;

    produit p;
    int alerte = 0;
    
    printf("\n");
    while (fread(&p, sizeof(produit), 1, fp) == 1) {
        if (p.quantite < 5) { // Seuil d'alerte fixé à 5
            setColor(RED); // Rouge
            printf("[ALERTE] Stock critique pour '%s' (ID: %d) : Reste %d !\n", p.nom, p.id, p.quantite);
            alerte = 1;
        }
    }
    setColor(WHITE);
    if(alerte) {
        printf("---------------------------------------------------\n");
        printf("Pensez a reapprovisionner ces produits.\n");
        system("pause");
    }
    fclose(fp);
}
void exporterProduitsCSV() {
    FILE *fin = fopen("projet new version/produit.dat", "rb");
    // On crée un fichier .csv qui s'ouvre avec Excel
    FILE *fout = fopen("export_stock.csv", "w"); 

    if (!fin) {
        printf("Aucun produit a exporter (fichier projet new version/produit.dat introuvable).\n");
        if (fout) fclose(fout);
        system("pause");
        return;
    }
    if (!fout) {
        printf("Erreur de creation du fichier CSV.\n");
        fclose(fin);
        system("pause");
        return;
    }

    produit p;
    // En-tête des colonnes pour Excel (séparées par des points-virgules)
    fprintf(fout, "ID;Nom;Prix;Quantite;Description\n"); 

    while (fread(&p, sizeof(produit), 1, fin) == 1) {
        fprintf(fout, "%d;%s;%.2f;%d;%s\n", p.id, p.nom, p.prix, p.quantite, p.description);
    }

    printf("\n[SUCCES] Exportation reussie !\n");
    printf("Vous pouvez ouvrir le fichier 'export_stock.csv' avec Excel.\n");
    
    fclose(fin);
    fclose(fout);
    system("pause");
}
void ajouterStock() {
    clearScreen();
    printf(BG);

    int id_rech, qte_ajout;
    produit p;
    int found = 0;

    FILE *fp = fopen("projet new version/produit.dat", "rb");
    FILE *ft = fopen("projet new version/temp.dat", "wb");

    if (fp == NULL || ft == NULL) {
        printf(ERR "[ERREUR] Impossible d'ouvrir les fichiers.\n" RESET);
        if(fp) fclose(fp);
        if(ft) fclose(ft);
        pauseConsole();
        return;
    }

    printf(TEXT_COLOR "Entrez l'ID du produit a approvisionner : " RESET);
    scanf("%d", &id_rech);
    viderBuffer();

    while (fread(&p, sizeof(produit), 1, fp) == 1) {
        if (p.id == id_rech) {
            found = 1;
            printf(MENU_BG MENU_TEXT "\n   +------+----------------------+-------+\n");
            printf("   | %-4s | %-20s | %-5s |\n", "ID", "Nom", "Stock");
            printf("   +------+----------------------+-------+\n" RESET);
            printf(TEXT_COLOR "   | %-4d | %-20s | %-5d |\n", p.id, p.nom, p.quantite);
            printf(MENU_BG "   +------+----------------------+-------+\n" RESET);

            do {
                printf(TEXT_COLOR "Quantite a ajouter : " RESET);
                scanf("%d", &qte_ajout);
                viderBuffer();
                if(qte_ajout <= 0) printf(ERR "Erreur : la quantite doit etre positive.\n" RESET);
            } while(qte_ajout <= 0);

            p.quantite += qte_ajout; // Calcul de la nouvelle quantité
            printf(OK "\n[SUCCES] Nouveau stock :\n" RESET);
            printf(MENU_BG MENU_TEXT "   +------+----------------------+-------+\n");
            printf("   | %-4s | %-20s | %-5s |\n", "ID", "Nom", "Stock");
            printf("   +------+----------------------+-------+\n" RESET);
            printf(TEXT_COLOR "   | %-4d | %-20s | %-5d |\n", p.id, p.nom, p.quantite);
            printf(MENU_BG "   +------+----------------------+-------+\n" RESET);
        }
        fwrite(&p, sizeof(produit), 1, ft); // Écriture dans le fichier temporaire
    }

    fclose(fp);
    fclose(ft);

    if (found) {
        remove("projet new version/produit.dat");
        rename("projet new version/temp.dat", "projet new version/produit.dat");
        printf(OK "\nMise a jour effectuee avec succes !\n" RESET);
    } else {
        remove("temp.dat");
        printf(INFO "\n[INFO] Aucun produit trouve avec cet ID.\n" RESET);
    }
    pauseConsole();
}

void retirerStock() {
    clearScreen();
    printf(BG);

    int id_rech, qte_retrait;
    produit p;
    int found = 0;

    FILE *fp = fopen("projet new version/produit.dat", "rb");
    FILE *ft = fopen("projet new version/temp.dat", "wb");

    if (fp == NULL || ft == NULL) {
        printf(ERR "[ERREUR] Impossible d'ouvrir les fichiers.\n" RESET);
        if(fp) fclose(fp);
        if(ft) fclose(ft);
        pauseConsole();
        return;
    }

    printf(TEXT_COLOR "Entrez l'ID du produit : " RESET);
    scanf("%d", &id_rech);
    viderBuffer();

    while (fread(&p, sizeof(produit), 1, fp) == 1) {
        if (p.id == id_rech) {
            found = 1;
            printf(MENU_BG MENU_TEXT "\n   +------+----------------------+-------+\n");
            printf("   | %-4s | %-20s | %-5s |\n", "ID", "Nom", "Stock");
            printf("   +------+----------------------+-------+\n" RESET);
            printf(TEXT_COLOR "   | %-4d | %-20s | %-5d |\n", p.id, p.nom, p.quantite);
            printf(MENU_BG "   +------+----------------------+-------+\n" RESET);

            do {
                printf(TEXT_COLOR "Quantite a retirer : " RESET);
                scanf("%d", &qte_retrait);
                viderBuffer();
                if(qte_retrait <= 0) printf(ERR "Erreur : entrez un nombre positif.\n" RESET);
            } while(qte_retrait <= 0);

            if (p.quantite >= qte_retrait) {
                p.quantite -= qte_retrait; // Soustraction
                printf(OK "\n[SUCCES] Nouveau stock :\n" RESET);
                printf(MENU_BG MENU_TEXT "   +------+----------------------+-------+\n");
                printf("   | %-4s | %-20s | %-5s |\n", "ID", "Nom", "Stock");
                printf("   +------+----------------------+-------+\n" RESET);
                printf(TEXT_COLOR "   | %-4d | %-20s | %-5d |\n", p.id, p.nom, p.quantite);
                printf(MENU_BG "   +------+----------------------+-------+\n" RESET);
            } else {
                printf(ERR "\n[ERREUR] Stock insuffisant pour retirer %d unites !\n" RESET, qte_retrait);
                printf(INFO "Operation annulee pour ce produit.\n" RESET);
                // On ne change pas la quantité, mais on continue la copie
            }
        }
        fwrite(&p, sizeof(produit), 1, ft);
    }

    fclose(fp);
    fclose(ft);

    if (found) {
        remove("projet new version/produit.dat");
        rename("projet new version/temp.dat", "projet new version/produit.dat");
        printf(OK "\nMise a jour terminee.\n" RESET);
    } else {
        remove("temp.dat");
        printf(INFO "\n[INFO] Aucun produit trouve avec cet ID.\n" RESET);
    }
    pauseConsole();
}
