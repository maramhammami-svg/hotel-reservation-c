 #include "clientdynamique.h"

Client *listeClients = NULL;
int dernierIDClient = 0;

Client* creer_client(int id, const char* nom, const char* prenom, const char* tel) {
    Client *c = malloc(sizeof(Client));
    if (!c) return NULL;

    c->id = id;
    strncpy(c->nom, nom, sizeof(c->nom) - 1);
    c->nom[sizeof(c->nom) - 1] = '\0';
    strncpy(c->prenom, prenom, sizeof(c->prenom) - 1);
    c->prenom[sizeof(c->prenom) - 1] = '\0';
    strncpy(c->telephone, tel, sizeof(c->telephone) - 1);
    c->telephone[sizeof(c->telephone) - 1] = '\0';
    c->suivant = NULL;

    if (id > dernierIDClient) dernierIDClient = id;

    return c;
}

void ajouter_client_saisie() {
    char nom[50], prenom[50], tel[15];

    printf("Nom: "); scanf("%49s", nom);
    printf("Prénom: "); scanf("%49s", prenom);
    printf("Téléphone: "); scanf("%14s", tel);

    dernierIDClient++;
    Client *c = creer_client(dernierIDClient, nom, prenom, tel);
    if (c) {
        c->suivant = listeClients;
        listeClients = c;
    }
}

Client* rechercher_client(int id_client) {
    Client *p = listeClients;
    while (p) {
        if (p->id == id_client) return p;
        p = p->suivant;
    }
    return NULL;
}

void afficher_clients() {
    Client *p = listeClients;
    while (p) {
        printf("ID: %d\n", p->id);
        printf("Nom: %s\n", p->nom);
        printf("Prénom: %s\n", p->prenom);
        printf("Téléphone: %s\n\n", p->telephone);
        p = p->suivant;
    }
}

void modifier_client(int id_client) {
    Client *c = rechercher_client(id_client);
    if (!c) return;

    char nom[50], prenom[50], tel[15];

    printf("Nouveau nom: "); scanf("%49s", nom);
    printf("Nouveau prénom: "); scanf("%49s", prenom);
    printf("Nouveau téléphone: "); scanf("%14s", tel);

    strncpy(c->nom, nom, sizeof(c->nom) - 1);
    c->nom[sizeof(c->nom) - 1] = '\0';
    strncpy(c->prenom, prenom, sizeof(c->prenom) - 1);
    c->prenom[sizeof(c->prenom) - 1] = '\0';
    strncpy(c->telephone, tel, sizeof(c->telephone) - 1);
    c->telephone[sizeof(c->telephone) - 1] = '\0';
}

void supprimer_client(int id_client) {
    Client *p = listeClients, *prec = NULL;
    while (p && p->id != id_client) {
        prec = p;
        p = p->suivant;
    }
    if (!p) return;

    if (!prec) listeClients = p->suivant;
    else prec->suivant = p->suivant;

    free(p);
}

void liberer_clients() {
    Client *p = listeClients;
    while (p) {
        Client *tmp = p;
        p = p->suivant;
        free(tmp);
    }
    listeClients = NULL;
}
/*
void sauvegarder_clients() {
    FILE *f = fopen("clients.txt", "w");
    if (!f) return;

    Client *p = listeClients;
    while (p) {
        fprintf(f, "%d;%s;%s;%s\n", p->id, p->nom, p->prenom, p->telephone);
        p = p->suivant;
    }
    fclose(f);
}

void charger_clients() {
    FILE *f = fopen("clients.txt", "r");
    if (!f) {
        dernierIDClient = 0;
        return;
    }

    liberer_clients();

    int id;
    char nom[50], prenom[50], tel[15];

    while (fscanf(f, "%d;%49[^;];%49[^;];%14[^\n]\n", &id, nom, prenom, tel) == 4) {
        Client *c = creer_client(id, nom, prenom, tel);
        if (c) {
            c->suivant = listeClients;
            listeClients = c;
        }
    }

    fclose(f);
}
*/

void gerer_clients() {
    int choix, id;
    printf("\n--- Gestion des clients ---\n");
    printf("1. Afficher tous les clients\n");
    printf("2. Ajouter un client\n");
    printf("3. Modifier un client\n");
    printf("Votre choix : ");
    if (scanf("%d", &choix) != 1) return;

    switch (choix) {
        case 1: afficher_clients(); break;
        case 2: ajouter_client_saisie(); break;
        case 3:
            printf("ID client à modifier : "); scanf("%d", &id);
            modifier_client(id);
            break;
    }
}
