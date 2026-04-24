#ifndef CLIENTDYNAMIQUE_H
#define CLIENTDYNAMIQUE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void gerer_clients();

typedef struct Client {
    int id;
    char nom[50];
    char prenom[50];
    char telephone[15];
    struct Client *suivant;
} Client;

extern Client *listeClients;
extern int dernierIDClient;

Client* creer_client(int id, const char* nom, const char* prenom, const char* tel);
void ajouter_client_saisie();

Client* rechercher_client(int id_client);
void afficher_clients();
void modifier_client(int id_client);
void supprimer_client(int id_client);

void charger_clients();
void sauvegarder_clients();
void liberer_clients();

void gerer_clients();

#endif

