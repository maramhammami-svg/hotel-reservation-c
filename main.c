#include <stdio.h>
#include <stdlib.h>
#include "chambredynamique.h"
#include "clientdynamique.h"
#include "reservationdynamique.h"

// Prototypes des fonctions de menu
void afficher_menu_principal();
void gerer_disponibilite();

int main() {
    int choix;

    // Chargement des données depuis les fichiers
    charger_chambres();
    charger_clients();
    charger_reservations();

    do {
        afficher_menu_principal();
        if (scanf("%d", &choix) != 1) {
            while(getchar() != '\n'); // Nettoyage du buffer
            choix = -1;
        }

        switch (choix) {
            case 1: 
                gerer_chambres();       // Utilise la fonction du fichier chambredynamique.c
                break;
            case 2: 
                gerer_clients();        // Utilise la fonction du fichier clientdynamique.c
                break;
            case 3: 
                gerer_reservations();   // Utilise la fonction du fichier reservationdynamique.c
                break;
            case 4: 
                gerer_disponibilite();  // Vérifie la disponibilité des chambres
                break;
            case 0:
                printf("Sauvegarde et libération de la mémoire...\n");
                sauvegarder_chambres();
                sauvegarder_clients();
                sauvegarder_reservations();
                liberer_chambres();
                liberer_clients();
                liberer_reservations();
                break;
            default:
                printf("Choix invalide. Réessayez.\n");
        }
    } while (choix != 0);

    return 0;
}

// Menu principal
void afficher_menu_principal() {
    printf("\n============================\n");
    printf("      MENU PRINCIPAL       \n");
    printf("============================\n");
    printf("1. Gérer les chambres\n");
    printf("2. Gérer les clients\n");
    printf("3. Gérer les réservations\n");
    printf("4. Vérifier disponibilité\n");
    printf("0. Quitter\n");
    printf("Votre choix : ");
}

// Vérification de disponibilité
void gerer_disponibilite() {
    int num_chambre;
    char debut[11], fin[11];

    printf("Numéro de chambre à vérifier : ");
    if(scanf("%d", &num_chambre) != 1) { while(getchar() != '\n'); return; }

    printf("Date début (YYYY-MM-DD) : ");
    scanf("%10s", debut);
    printf("Date fin   (YYYY-MM-DD) : ");
    scanf("%10s", fin);

    if(est_disponible(num_chambre, debut, fin))
    printf("Chambre %d disponible pour cette période.\n", num_chambre);
    else
    printf("Chambre %d occupée pour cette période.\n", num_chambre);
}

