#ifndef ADMIN_H
#define ADMIN_H

#include "utils.h"
#include "user.h"
#include "client.h"

// Structure Produit
typedef struct {
    int id;
    char nom[100];
    float prix;
    int quantite;
    char description[200];
    char categorie[100];
    char status[100];
    char fournisseur[50];
    char dateAjout[11];
    char codeBarre[30];
} produit; // <--- Point-virgule obligatoire

// Prototypes Admin
int menuAdmin(void);
void viderBuffer();

// Gestion Produits
void menuGestionProduits(void);
void ajouterProduit(produit *p);
void afficherProduits();
void modifierProduit(produit *p);
void supprimerProduit(produit *p);
void rechercherProduit();
void rechercherParID();
void rechercherParNom();
void rechercherPartrie();
void rechercherPartrieCroiss();
void rechercherPartrieDecroiss();
void rechercherParquantite();
void quantiteNull();
void quantiteseuil();
void reduireStockProduit(int id, int qte);

// Gestion Stocks
void menuGestionStocks(void);
void ajouterStock();
void retirerStock();
void exporterProduitsCSV();
void verifierAlertesStock();
void afficherStatistiques();

// Initialisation automatique
void initializeDefaultProducts();

// Gestion Commandes (Admin)
void menuGestionCommandes(void);
void voirToutesCommandes(void);
void validerCommande(void);
void supprimerCommandeAdmin(void);
void rechercherCommandeParCode(void);

#endif // ADMIN_H