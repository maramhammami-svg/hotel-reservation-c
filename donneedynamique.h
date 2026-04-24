#ifndef DONNEEDYNAMIQUE_H
#define DONNEEDYNAMIQUE_H

#include "chambredynamique.h"

// Fonctions de persistance des chambres
void sauvegarder_chambres();
void charger_chambres();

// Fonctions de persistance des clients
#include "clientdynamique.h"
void sauvegarder_clients();
void charger_clients();

// Fonctions de persistance des réservations
#include "reservationdynamique.h"
void sauvegarder_reservations();
void charger_reservations();

#endif

