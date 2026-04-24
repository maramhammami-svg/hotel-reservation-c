#ifndef STRUCTUREDYNAMIQUE_H
#define STRUCTUREDYNAMIQUE_H

#define MAX_STRING 50

#define DISPONIBLE 0
#define OCCUPEE 1

#define RESERVATION_EN_COURS 0
#define RESERVATION_ANNULEE 1
#define RESERVATION_TERMINEE 2

typedef struct Client {
    int id;
    char nom[MAX_STRING];
    char prenom[MAX_STRING];
    char telephone[MAX_STRING];
    struct Client *suivant;
} Client;

typedef struct Chambre {
    int numero;
    char type[MAX_STRING];
    float prix;
    int statut;  // DISPONIBLE / OCCUPEE
    struct Chambre *suivant;
} Chambre;

typedef struct Reservation {
    int id_reservation;
    int id_client;
    int id_chambre;
    char date_debut[11];
    char date_fin[11];
    int statut; // RESERVATION_EN_COURS / ANNULEE / TERMINEE
    struct Reservation *suivant;
} Reservation;

extern Client *listeClients;
extern Chambre *listeChambres;
extern Reservation *listeReservations;

extern int dernierIDClient;
extern int dernierIDChambre;
extern int dernierIDReservation;

#endif

