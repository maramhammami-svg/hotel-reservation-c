#include <stdio.h>
#include "disponibilitedynamique.h"

void afficher_chambres_disponibles() {
    Chambre *c = listeChambres;
    int found = 0;

    printf("\n--- Chambres disponibles ---\n");
    while (c) {
        if (c->statut == DISPONIBLE) {
            printf("Chambre %d | Type : %s | Prix : %.2f\n",
                   c->numero, c->type, c->prix_nuit);
            found = 1;
        }
        c = c->suivant;
    }

    if (!found) {
        printf("Aucune chambre disponible.\n");
    }
}