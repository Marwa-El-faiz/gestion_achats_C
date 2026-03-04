#ifndef client_h
#define  client_h

#include <stdio.h>
#include"utils.h"
/* ---------- Structures ---------- */
typedef struct {
    char code[32];
    char nomClient[50];
    int idProduit;
    char nomProduit[50];
    int quantite;
    char statut[30];
    int idClient;
    char design[100];
    char cat[50];
    float prix;
    char fournisseur[100];
    char dateCmd[16];
    char dateLiv[16];
    char notes[200];
} CommandeClient;

/* ---------- Prototypes ---------- */
void genererCodeCommande(char *code, int idClient);
void passerCommande(int idClient);
void modifierCommandeClient(int idClient);
void supprimerCommandeClient(int idClient);
void imprimerRecuClient(int idClient);
void menuClient(int idClient);
#endif