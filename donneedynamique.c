#include "donneedynamique.h"
#include <stdio.h>
#include <stdlib.h>

void sauvegarder_chambres() {
    FILE *f = fopen("chambre.txt", "w");
    if (!f) return;

    Chambre *c = listeChambres;
    while (c) {
        fprintf(f, "%d;%s;%.2f;%d\n",
                c->numero, c->type, c->prix_nuit, c->statut);
        c = c->suivant;
    }

    fclose(f);
}

void charger_chambres() {
    FILE *f = fopen("chambre.txt", "r");
    if (!f) return;

    liberer_chambres();
    int numero, statut;
    float prix;
    char type[20];

    while (fscanf(f, "%d;%19[^;];%f;%d\n", &numero, type, &prix, &statut) == 4) {
        Chambre *c = creer_chambre(numero, type, prix);
        if (c) {
            c->statut = statut;
            c->suivant = listeChambres;
            listeChambres = c;
        }
    }

    fclose(f);
}

void sauvegarder_clients() {
    FILE *f = fopen("client.txt", "w");
    if (!f) return;

    Client *cl = listeClients;
    while (cl) {
        fprintf(f, "%d;%s;%s;%s\n",
                cl->id, cl->nom, cl->prenom, cl->telephone);
        cl = cl->suivant;
    }

    fclose(f);
}

void charger_clients() {
    FILE *f = fopen("client.txt", "r");
    if (!f) return;

    liberer_clients();
    int id;
    char nom[50], prenom[50], tel[15];

    while (fscanf(f, "%d;%49[^;];%49[^;];%14[^\n]\n", &id, nom, prenom, tel) == 4) {
        Client *cl = creer_client(id, nom, prenom, tel);
        if (cl) {
            cl->suivant = listeClients;
            listeClients = cl;
        }
    }
}

void sauvegarder_reservations() {
    FILE *f = fopen("reservation.txt", "w");
    if (!f) return;

    Reservation *r = listeReservations;
    while (r) {
        fprintf(f, "%d;%d;%d;%s;%s;%d\n",
                r->num_reservation,
                r->id_client,
                r->num_chambre,
                r->date_debut,
                r->date_fin,
                r->statut);
        r = r->suivant;
    }

    fclose(f);
}

void charger_reservations() {
    FILE *f = fopen("reservation.txt", "r");
    if (!f) return;

    liberer_reservations();
    int num_resa, id_client, num_chambre, statut;
    char date_debut[11], date_fin[11];

    while (fscanf(f, "%d;%d;%d;%10[^;];%10[^;];%d\n",
                  &num_resa, &id_client, &num_chambre,
                  date_debut, date_fin, &statut) == 6) {

        Reservation *r = (Reservation*)malloc(sizeof(Reservation));
        if (!r) continue;

        r->num_reservation = num_resa;
        r->id_client = id_client;
        r->num_chambre = num_chambre;
        strcpy(r->date_debut, date_debut);
        strcpy(r->date_fin, date_fin);
        r->statut = statut;
        r->suivant = listeReservations;
        listeReservations = r;

        if (num_resa > dernierNumReservation)
            dernierNumReservation = num_resa;
    }

    fclose(f);
}