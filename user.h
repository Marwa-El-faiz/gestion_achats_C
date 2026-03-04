#ifndef USER_H
#define USER_H

#include "admin.h"
#include "utils.h"
#include "client.h"

// ---------- Structure utilisateur ----------
typedef struct user {
    char nom[50];
    char prenom[50];
    char email[50];
    char password[50];
    char username[50];
    char phone[50];
    int role;       // 1 = Admin, 2 = Client
    int idClient;   // identifiant unique du client (Admin = -1)
} user;

// ---------- Prototypes ----------
void initializeDefaultAdmin(void);
void signup(void);
void connecter(void);
void genererUsername(char email[50], char username[50]);
void ajouteremail(user *u);
void ajouterphone(user *u);
void ajoutermotsdepasse(user *u);

// Prototypes menu
int menuAdmin(void);
void menuClient(int idClient);

#endif