#ifndef CHAMBREDYNAMIQUE_H
#define CHAMBREDYNAMIQUE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DISPONIBLE 0
#define OCCUPEE 1

typedef struct Chambre {
    int numero;
    char type[20];
    float prix_nuit;
    int statut;
    struct Chambre *suivant;
} Chambre;

extern Chambre *listeChambres;

Chambre* creer_chambre(int numero, const char* type, float prix);
void ajouter_chambre(Chambre *c);

Chambre* rechercher_chambre(int numero);
void afficher_chambres();
void modifier_chambre(int numero);
void supprimer_chambre(int numero);

void sauvegarder_chambres();
void charger_chambres();
void liberer_chambres();

void gerer_chambres();
void liberer_chambres();

#endif

