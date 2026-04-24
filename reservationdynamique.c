#include <time.h>

#include "reservationdynamique.h"

void gerer_reservations();

Reservation *listeReservations = NULL;
int dernierNumReservation = 0;

static int date_to_tm(const char *dateStr, struct tm *tm_date) {
    if (sscanf(dateStr, "%d/%d/%d", &tm_date->tm_mday, &tm_date->tm_mon, &tm_date->tm_year) != 3)
        return -1;
    tm_date->tm_mon -= 1;
    tm_date->tm_year -= 1900;
    tm_date->tm_hour = 12;
    return mktime(tm_date) == (time_t)-1 ? -1 : 0;
}

int comparer_dates(const char *d1, const char *d2) {
    struct tm tm1 = {0}, tm2 = {0};
    if (date_to_tm(d1, &tm1) != 0 || date_to_tm(d2, &tm2) != 0) return -999;
    time_t t1 = mktime(&tm1);
    time_t t2 = mktime(&tm2);
    if (t1 < t2) return -1;
    if (t1 > t2) return 1;
    return 0;
}

int est_disponible(int num_chambre, const char *date_debut, const char *date_fin) {
    Reservation *r = listeReservations;
    while (r) {
        if (r->num_chambre == num_chambre && r->statut == RESERVATION_EN_COURS) {
            if (comparer_dates(date_debut, r->date_fin) < 0 &&
                comparer_dates(date_fin, r->date_debut) > 0)
                return 0;
        }
        r = r->suivant;
    }
    return 1;
}

Reservation* rechercher_reservation(int num_reservation) {
    Reservation *r = listeReservations;
    while (r) {
        if (r->num_reservation == num_reservation) return r;
        r = r->suivant;
    }
    return NULL;
}

void effectuer_reservation() {
    int id_client, num_chambre;
    char date_debut[11], date_fin[11];

    printf("ID Client: "); scanf("%d", &id_client);
    if (!rechercher_client(id_client)) return;

    do {
        printf("Date début (jj/mm/aaaa): "); scanf("%10s", date_debut);
        printf("Date fin (jj/mm/aaaa): "); scanf("%10s", date_fin);
    } while (comparer_dates(date_debut, date_fin) >= 0);

    printf("Numéro chambre: "); scanf("%d", &num_chambre);
    if (!rechercher_chambre(num_chambre)) return;
    if (!est_disponible(num_chambre, date_debut, date_fin)) return;

    dernierNumReservation++;
    Reservation *r = malloc(sizeof(Reservation));
    if (!r) return;

    r->num_reservation = dernierNumReservation;
    r->id_client = id_client;
    r->num_chambre = num_chambre;
    strcpy(r->date_debut, date_debut);
    strcpy(r->date_fin, date_fin);
    r->statut = RESERVATION_EN_COURS;

    Chambre *c = rechercher_chambre(num_chambre);
    if (c) c->statut = OCCUPEE;

    r->suivant = listeReservations;
    listeReservations = r;
}

void annuler_reservation(int num_reservation) {
    Reservation *r = rechercher_reservation(num_reservation);
    if (!r || r->statut != RESERVATION_EN_COURS) return;

    r->statut = RESERVATION_ANNULEE;

    int occupeAilleurs = 0;
    Reservation *p = listeReservations;
    while (p) {
        if (p->num_chambre == r->num_chambre && p->statut == RESERVATION_EN_COURS) {
            occupeAilleurs = 1;
            break;
        }
        p = p->suivant;
    }

    if (!occupeAilleurs) {
        Chambre *c = rechercher_chambre(r->num_chambre);
        if (c) c->statut = DISPONIBLE;
    }
}

void afficher_reservations() {
    Reservation *r = listeReservations;
    while (r) {
        printf("Resa n°%d: client %d, chambre %d, %s -> %s, statut %d\n",
               r->num_reservation, r->id_client, r->num_chambre,
               r->date_debut, r->date_fin, r->statut);
        r = r->suivant;
    }
}
/*
void afficher_chambres_disponibles(const char *date_debut, const char *date_fin) {
    Chambre *c = listeChambres;
    while (c) {
        if (est_disponible(c->numero, date_debut, date_fin))
            printf("Chambre %d (%s) disponible\n", c->numero, c->type);
        c = c->suivant;
    }
}
*/
void liberer_reservations() {
    Reservation *r = listeReservations;
    while (r) {
        Reservation *tmp = r;
        r = r->suivant;
        free(tmp);
    }
    listeReservations = NULL;
}
/*
void sauvegarder_reservations() {
    FILE *f = fopen("reservation.txt", "w");
    if (!f) return;
    Reservation *r = listeReservations;
    while (r) {
        fprintf(f, "%d;%d;%d;%s;%s;%d\n",
                r->num_reservation, r->id_client, r->num_chambre,
                r->date_debut, r->date_fin, r->statut);
        r = r->suivant;
    }
    fclose(f);
}

void charger_reservations() {
    FILE *f = fopen("reservation.txt", "r");
    if (!f) return;

    liberer_reservations();

    int num_reservation, id_client, num_chambre, statut;
    char date_debut[11], date_fin[11];

    while (fscanf(f, "%d;%d;%d;%10[^;];%10[^;];%d\n",
                  &num_reservation, &id_client, &num_chambre,
                  date_debut, date_fin, &statut) == 6) {
        Reservation *r = malloc(sizeof(Reservation));
        if (!r) continue;
        r->num_reservation = num_reservation;
        r->id_client = id_client;
        r->num_chambre = num_chambre;
        strcpy(r->date_debut, date_debut);
        strcpy(r->date_fin, date_fin);
        r->statut = statut;
        r->suivant = listeReservations;
        listeReservations = r;
        if (num_reservation > dernierNumReservation)
            dernierNumReservation = num_reservation;
    }

    fclose(f);
}
*/

void gerer_reservations() {
    int choix, num_resa;
    printf("\n--- Gestion des réservations ---\n");
    printf("1. Effectuer une réservation\n");
    printf("2. Annuler une réservation\n");
    printf("Votre choix : ");
    if (scanf("%d", &choix) != 1) return;

    switch (choix) {
        case 1: effectuer_reservation(); break;
        case 2:
            printf("Numéro réservation à annuler : "); scanf("%d", &num_resa);
            annuler_reservation(num_resa);
            break;
    }
}
