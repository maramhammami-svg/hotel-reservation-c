#ifndef RESERVATIONDYNAMIQUE_H
#define RESERVATIONDYNAMIQUE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "chambredynamique.h"
#include "clientdynamique.h"

#define RESERVATION_EN_COURS 0
#define RESERVATION_ANNULEE 1
#define RESERVATION_TERMINEE 2

typedef struct Reservation {
    int num_reservation;
    int id_client;
    int num_chambre;
    char date_debut[11];
    char date_fin[11];
    int statut;
    struct Reservation *suivant;
} Reservation;

extern Reservation *listeReservations;
extern int dernierNumReservation;

int comparer_dates(const char *d1, const char *d2);
int valider_format_date(const char *dateStr);

int est_disponible(int num_chambre, const char *date_debut, const char *date_fin);
void verifier_disponibilite();
void afficher_chambres_disponibles(const char *date_debut, const char *date_fin);

void effectuer_reservation();
void annuler_reservation(int num_reservation);
void afficher_reservations();
Reservation* rechercher_reservation(int num_reservation);

void sauvegarder_reservations();
void charger_reservations();
void liberer_reservations();

void gerer_reservations();

#endif

