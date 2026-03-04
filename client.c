#include "client.h"
#include "utils.h"
#include "admin.h"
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


#define FICHIER_COMMANDES_BIN "commandes.bin"
#define FICHIER_TEMP_BIN "temp.bin"

/* ---------- Affichage des produits ---------- */
void afficherProduitsClient() {
    clearScreen();
    char title[100]; sprintf(title, "%sLISTE DES PRODUITS DISPONIBLES%s", BG TITLE BOLD, RESET);
    printf("%s\n", title);

    produit p;
    FILE *fp = fopen("projet new version/produit.dat", "rb");
    if(!fp){
        char error[100]; sprintf(error, "%sPas de produits disponibles.%s", ERR, RESET);
        printf("%s\n", error);
        pauseConsole();
        return;
    }

    char header[100]; sprintf(header, "%s+------+----------------------+----------+-------+%s", MENU_BG MENU_TEXT, RESET);
    printf("%s\n", header);
    char headers[100]; sprintf(headers, "%s| %-4s | %-20s | %-8s | %-5s |%s", MENU_TEXT, "ID", "Nom", "Prix", "Qte", RESET);
    printf("%s\n", headers);
    printf("%s\n", header);

    int found = 0;
    while(fread(&p, sizeof(produit), 1, fp) == 1){
        if(p.quantite > 0){
            found = 1;
            char nom[21];
            strncpy(nom, p.nom, 20);
            nom[20] = '\0';
            char line[100]; sprintf(line, "%s| %-4d | %-20s | %-8.2f | %-5d |%s", TEXT_COLOR, p.id, nom, p.prix, p.quantite, RESET);
            printf("%s\n", line);
        }
    }

    if (!found) {
        char noProd[100]; sprintf(noProd, "%sAucun produit disponible.%s", TEXT_COLOR, RESET);
        printf("%s\n", noProd);
    } else {
        printf("%s\n", header);
    }
    fclose(fp);
    pauseConsole();
}

/* ---------- Réduction du stock après commande ---------- */
void reduireStockProduit(int idProd, int quantite){
    produit p;
    FILE *fp = fopen("projet new version/produit.dat", "rb+");
    if(!fp) return;
    while(fread(&p, sizeof(produit), 1, fp) == 1){
        if(p.id == idProd){
            p.quantite -= quantite;
            fseek(fp, -sizeof(produit), SEEK_CUR);
            fwrite(&p, sizeof(produit), 1, fp);
            break;
        }
    }
    fclose(fp);
}

/* ---------- Passer commande ---------- */
void passerCommande(int idClient){
    clearScreen();
    char title[100]; sprintf(title, "%sPASSER COMMANDE%s", BG TITLE BOLD, RESET);
    printf("%s\n", title);
    afficherProduitsClient();

    CommandeClient nc;
    memset(&nc, 0, sizeof(nc));

    FILE *f = fopen(FICHIER_COMMANDES_BIN, "ab");
    if(!f){
        char error[100]; sprintf(error, "%s[ERREUR] ouverture %s%s", ERR, FICHIER_COMMANDES_BIN, RESET);
        printf("%s\n", error);
        pauseConsole();
        return;
    }

    genererCodeCommande(nc.code, idClient);
    char codeMsg[100]; sprintf(codeMsg, "%sCode de commande : %s%s", TEXT_COLOR, nc.code, RESET);
    printf("%s\n", codeMsg);

    char prompt[100]; sprintf(prompt, "%sNom du client : %s", HIGHLIGHT, RESET);
    printf("%s\n", prompt);
    fgets(nc.nomClient, sizeof(nc.nomClient), stdin);
    nc.nomClient[strcspn(nc.nomClient,"\n")] = 0;

    int idProd;
    char nomProd[50];
    float prixProd = 0;
    int stockProd = 0;

    while(1){
        idProd = lireEntier("ID du produit : ");
        if(verifierProduitExisteEtInfos(idProd, nomProd, &prixProd, &stockProd)){
            int stockReal = stockDisponible(idProd);
            if(stockReal <= 0){
                char stockErr[100]; sprintf(stockErr, "%s[INFO] produit en rupture de stock.%s", ERR, RESET);
                printf("%s\n", stockErr);
                continue;
            }
            strcpy(nc.nomProduit, nomProd);
            nc.idProduit = idProd;
            nc.prix = prixProd;
            strcpy(nc.design, nomProd);
            break;
        }
        char prodErr[100]; sprintf(prodErr, "%s[ERREUR] produit inexistant.%s", ERR, RESET);
        printf("%s\n", prodErr);
    }

    while(1){
        nc.quantite = lireEntier("Quantité : ");
        int stockReal = stockDisponible(nc.idProduit);
        if(nc.quantite > 0 && nc.quantite <= stockReal) break;
        char qtyErr[100]; sprintf(qtyErr, "%s[ERREUR] quantité invalide. Stock disponible = %d%s", ERR, stockReal, RESET);
        printf("%s\n", qtyErr);
    }

    // Afficher le résumé et confirmer
    float total = nc.prix * nc.quantite;
    char resumeTitle[100]; sprintf(resumeTitle, "%sRÉSUMÉ DE LA COMMANDE%s", BG TITLE BOLD, RESET);
    printf("%s\n", resumeTitle);
    char header[100]; sprintf(header, "%s+----------------+------------------+----------+-------+%s", MENU_BG MENU_TEXT, RESET);
    printf("%s\n", header);
    char headers[100]; sprintf(headers, "%s| %-14s | %-16s | %-8s | %-5s |%s", MENU_TEXT, "Produit", "Prix Unitaire", "Quantité", "Total", RESET);
    printf("%s\n", headers);
    printf("%s\n", header);
    char line[100]; sprintf(line, "%s| %-14s | %-16.2f | %-8d | %-5.2f |%s", TEXT_COLOR, nc.nomProduit, nc.prix, nc.quantite, total, RESET);
    printf("%s\n", line);
    printf("%s\n", header);
    char status[100]; sprintf(status, "%sStatut : En attente%s", TEXT_COLOR, RESET);
    printf("%s\n", status);

    int confirm = lireEntier("Confirmer la commande ? (1=Oui, 0=Annuler) : ");
    if(confirm != 1){
        char cancel[100]; sprintf(cancel, "%s[INFO] Commande annulée.%s", INFO, RESET);
        printf("%s\n", cancel);
        fclose(f);
        pauseConsole();
        return;
    }

    nc.idClient = idClient;
    strcpy(nc.statut, "En_attente");
    strcpy(nc.fournisseur, "-");
    strcpy(nc.cat, "-");
    obtenirDate(nc.dateCmd);
    strcpy(nc.dateLiv, "-");
    strcpy(nc.notes, "-");

    fwrite(&nc, sizeof(CommandeClient), 1, f);
    fclose(f);

    reduireStockProduit(nc.idProduit, nc.quantite); // réduit le stock
    char success[100]; sprintf(success, "%s[OK] Commande enregistrée et stock mis à jour.%s", OK, RESET);
    printf("%s\n", success);
    pauseConsole();
}

/* ---------- Modifier commande ---------- */
void modifierCommandeClient(int idClient){
    clearScreen();
    char title[100]; sprintf(title, "%sMODIFIER COMMANDE%s", BG TITLE BOLD, RESET);
    printf("%s\n", title);

    char code[32];
    char prompt[100]; sprintf(prompt, "%sEntrez le code de la commande : %s", HIGHLIGHT, RESET);
    printf("%s\n", prompt);
    fgets(code, sizeof(code), stdin);
    code[strcspn(code,"\n")] = 0;

    if(strlen(code) == 0 || strcmp(code, "q") == 0) return; // Annuler si vide ou 'q'

    FILE *f = fopen(FICHIER_COMMANDES_BIN,"rb");
    FILE *ft = fopen(FICHIER_TEMP_BIN,"wb");
    if(!f || !ft){
        char error[100]; sprintf(error, "%s[ERREUR] ouverture fichier%s", ERR, RESET);
        printf("%s\n", error);
        pauseConsole();
        return;
    }

    CommandeClient c;
    int trouve = 0;
    while(fread(&c,sizeof(CommandeClient),1,f)==1){
        if(strcmp(c.code,code)==0 && c.idClient==idClient){
            trouve = 1;
            char oldQty[100]; sprintf(oldQty, "%sAncienne quantité : %d%s", TEXT_COLOR, c.quantite, RESET);
            printf("%s\n", oldQty);

            // Modifier quantité
            int modifQte = lireEntier("Voulez-vous modifier la quantité ? (1=Oui, 0=Non) : ");
            if(modifQte == 1){
                int q;
                while(1){
                    q = lireEntier("Nouvelle quantité : ");
                    int stockReal = stockDisponible(c.idProduit) + c.quantite;
                    if(q > 0 && q <= stockReal){
                        reduireStockProduit(c.idProduit, q - c.quantite);
                        c.quantite = q;
                        break;
                    }
                    char qtyErr[100]; sprintf(qtyErr, "%s[ERREUR] Quantité invalide. Stock disponible : %d%s", ERR, stockReal, RESET);
                    printf("%s\n", qtyErr);
                }
            }

            strcpy(c.statut, "En_attente");
        }
        fwrite(&c,sizeof(CommandeClient),1,ft);
    }
    fclose(f); fclose(ft);
    remove(FICHIER_COMMANDES_BIN);
    rename(FICHIER_TEMP_BIN,FICHIER_COMMANDES_BIN);

    if(trouve){
        char success[100]; sprintf(success, "%s[OK] Commande modifiée.%s", OK, RESET);
        printf("%s\n", success);
    } else {
        char notFound[100]; sprintf(notFound, "%s[INFO] commande non trouvée.%s", ERR, RESET);
        printf("%s\n", notFound);
    }
    pauseConsole();
}

/* ---------- Supprimer commande ---------- */
void supprimerCommandeClient(int idClient){
    clearScreen();
    char title[100]; sprintf(title, "%sSUPPRIMER COMMANDE%s", BG TITLE BOLD, RESET);
    printf("%s\n", title);

    char code[32];
    char prompt[100]; sprintf(prompt, "%sEntrez le code de la commande : %s", HIGHLIGHT, RESET);
    printf("%s\n", prompt);
    fgets(code,sizeof(code),stdin);
    code[strcspn(code,"\n")]=0;

    if(strlen(code) == 0 || strcmp(code, "q") == 0) return; // Annuler si vide ou 'q'

    FILE *f = fopen(FICHIER_COMMANDES_BIN,"rb");
    FILE *ft = fopen(FICHIER_TEMP_BIN,"wb");
    if(!f || !ft){
        char error[100]; sprintf(error, "%s[ERREUR] ouverture fichier%s", ERR, RESET);
        printf("%s\n", error);
        pauseConsole();
        return;
    }

    CommandeClient c;
    int trouve = 0;
    while(fread(&c,sizeof(CommandeClient),1,f)==1){
        if(strcmp(c.code,code)==0 && c.idClient==idClient){
            trouve=1;
            reduireStockProduit(c.idProduit, -c.quantite); // remettre le stock
            continue;
        }
        fwrite(&c,sizeof(CommandeClient),1,ft);
    }
    fclose(f); fclose(ft);
    remove(FICHIER_COMMANDES_BIN); rename(FICHIER_TEMP_BIN,FICHIER_COMMANDES_BIN);

    if(trouve){
        char success[100]; sprintf(success, "%s[OK] Commande supprimée.%s", OK, RESET);
        printf("%s\n", success);
    } else {
        char notFound[100]; sprintf(notFound, "%s[INFO] commande non trouvée.%s", ERR, RESET);
        printf("%s\n", notFound);
    }
    pauseConsole();
}

/* ---------- Lister commandes client ---------- */
void listerCommandesClient(int idClient){
    clearScreen();
    char title[100]; sprintf(title, "%sMES COMMANDES%s", BG TITLE BOLD, RESET);
    printf("%s\n", title);

    FILE *f = fopen(FICHIER_COMMANDES_BIN, "rb");
    if(!f){
        char error[100]; sprintf(error, "%s[ERREUR] ouverture fichier%s", ERR, RESET);
        printf("%s\n", error);
        pauseConsole();
        return;
    }

    CommandeClient c;
    int trouve = 0;
    char header[100]; sprintf(header, "%s+-------+--------------------+----------+-------+----------+------------+%s", MENU_BG MENU_TEXT, RESET);
    printf("%s\n", header);
    char headers[100]; sprintf(headers, "%s| %-5s | %-18s | %-8s | %-5s | %-8s | %-10s |%s", MENU_TEXT, "Code", "Produit", "Quantité", "Prix", "Statut", "Date", RESET);
    printf("%s\n", headers);
    printf("%s\n", header);

    while(fread(&c, sizeof(CommandeClient), 1, f) == 1){
        if(c.idClient == idClient){
            trouve = 1;
            char prod[19];
            strncpy(prod, c.nomProduit, 18);
            prod[18] = '\0';
            char line[150]; sprintf(line, "%s| %-5s | %-18s | %-8d | %-5.2f | %-8s | %-10s |%s", TEXT_COLOR, c.code, prod, c.quantite, c.prix, c.statut, c.dateCmd, RESET);
            printf("%s\n", line);
        }
    }
    fclose(f);

    if(!trouve){
        char noCmd[100]; sprintf(noCmd, "%sAucune commande trouvée.%s", TEXT_COLOR, RESET);
        printf("%s\n", noCmd);
    } else {
        printf("%s\n", header);
    }
    pauseConsole();
}

/* ---------- Imprimer reçu ---------- */
void imprimerRecuClient(int idClient){
    clearScreen();
    char title[100]; sprintf(title, "%sRECU COMMANDE%s", BG TITLE BOLD, RESET);
    printf("%s\n", title);

    char code[32];
    char prompt[100]; sprintf(prompt, "%sEntrez le code de la commande : %s", HIGHLIGHT, RESET);
    printf("%s\n", prompt);
    fgets(code,sizeof(code),stdin);
    code[strcspn(code,"\n")]=0;

    if(strlen(code) == 0 || strcmp(code, "q") == 0) return; // Annuler si vide ou 'q'

    FILE *f=fopen(FICHIER_COMMANDES_BIN,"rb");
    if(!f){
        char error[100]; sprintf(error, "%s[ERREUR] ouverture fichier%s", ERR, RESET);
        printf("%s\n", error);
        pauseConsole();
        return;
    }

    CommandeClient c; int trouve=0;
    while(fread(&c,sizeof(CommandeClient),1,f)==1){
        if(strcmp(c.code,code)==0 && c.idClient==idClient){
            trouve=1;
            char detailsTitle[100]; sprintf(detailsTitle, "%sDÉTAILS DU RECU%s", BG TITLE BOLD, RESET);
            printf("%s\n", detailsTitle);
            char header[100]; sprintf(header, "%s+----------------+----------------+%s", MENU_BG MENU_TEXT, RESET);
            printf("%s\n", header);
            char headers[100]; sprintf(headers, "%s| %-14s | %-14s |%s", MENU_TEXT, "Champ", "Valeur", RESET);
            printf("%s\n", headers);
            printf("%s\n", header);
            char line1[100]; sprintf(line1, "%s| %-14s | %-14s |%s", TEXT_COLOR, "Code", c.code, RESET);
            printf("%s\n", line1);
            char line2[100]; sprintf(line2, "%s| %-14s | %-14s |%s", TEXT_COLOR, "Client", c.nomClient, RESET);
            printf("%s\n", line2);
            char line3[100]; sprintf(line3, "%s| %-14s | %-14s |%s", TEXT_COLOR, "Produit", c.nomProduit, RESET);
            printf("%s\n", line3);
            char line4[100]; sprintf(line4, "%s| %-14s | %-14d |%s", TEXT_COLOR, "Quantité", c.quantite, RESET);
            printf("%s\n", line4);
            char line5[100]; sprintf(line5, "%s| %-14s | %-14.2f |%s", TEXT_COLOR, "Prix", c.prix, RESET);
            printf("%s\n", line5);
            char line6[100]; sprintf(line6, "%s| %-14s | %-14s |%s", TEXT_COLOR, "Statut", c.statut, RESET);
            printf("%s\n", line6);
            char line7[100]; sprintf(line7, "%s| %-14s | %-14s |%s", TEXT_COLOR, "Date Cmd", c.dateCmd, RESET);
            printf("%s\n", line7);
            printf("%s\n", header);
        }
    }
    fclose(f);
    if(!trouve){
        char notFound[100]; sprintf(notFound, "%s[INFO] commande non trouvée.%s", ERR, RESET);
        printf("%s\n", notFound);
    }
    pauseConsole();
}

/* ---------- Menu client ---------- */
void menuClient(int idClient){
    int choix;
    do{
        clearScreen();
        printf(BG);
        printf(TITLE BOLD);
        printf("\n");
        centerText(" ██████╗██╗     ██╗███████╗███╗   ██╗████████╗");
        centerText("██╔════╝██║     ██║██╔════╝████╗  ██║╚══██╔══╝");
        centerText("██║     ██║     ██║█████╗  ██╔██╗ ██║   ██║   ");
        centerText("██║     ██║     ██║██╔══╝  ██║╚██╗██║   ██║   ");
        centerText("╚██████╗███████╗██║███████╗██║ ╚████║   ██║   ");
        centerText(" ╚═════╝╚══════╝╚═╝╚══════╝╚═╝  ╚═══╝   ╚═╝   ");
        printf(RESET);
        printf(MENU_BG MENU_TEXT);
        centerText("┌──────────────────────────────────────────┐");
        centerText("│  1. Passer commande                      │");
        centerText("│  2. Afficher tous les produits           │");
        centerText("│  3. Lister mes commandes                 │");
        centerText("│  4. Modifier commande                    │");
        centerText("│  5. Supprimer commande                   │");
        centerText("│  6. Imprimer reçu                        │");
        centerText("│  7. Quitter                              │");
        centerText("└──────────────────────────────────────────┘");
        printf(RESET);
        char prompt[50]; sprintf(prompt, "%s➤ Votre choix : %s", TEXT_COLOR, RESET);
        centerText(prompt);
        choix = lireEntier("");
        switch(choix){
            case 1: passerCommande(idClient); break;
            case 2: afficherProduitsClient(); break;
            case 3: listerCommandesClient(idClient); break;
            case 4: modifierCommandeClient(idClient); break;
            case 5: supprimerCommandeClient(idClient); break;
            case 6: imprimerRecuClient(idClient); break;
            case 7: afficherSortie(); break;
            default: {
                char error[100]; sprintf(error, "%s[ERREUR] choix invalide%s", ERR, RESET); centerText(error); pauseConsole();
            }
        }
        if(choix != 7) pauseConsole();
    }while(choix != 7);
}
