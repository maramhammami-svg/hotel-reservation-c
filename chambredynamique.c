#include "chambredynamique.h"

Chambre *listeChambres = NULL;

Chambre* creer_chambre(int numero, const char* type, float prix) {
    Chambre *c = malloc(sizeof(Chambre));
    if (!c) return NULL;

    c->numero = numero;
    strncpy(c->type, type, sizeof(c->type) - 1);
    c->type[sizeof(c->type) - 1] = '\0';
    c->prix_nuit = prix;
    c->statut = DISPONIBLE;
    c->suivant = NULL;

    return c;
}

void ajouter_chambre(Chambre *c) {
    if (!c) return;
    c->suivant = listeChambres;
    listeChambres = c;
}

Chambre* rechercher_chambre(int numero) {
    Chambre *p = listeChambres;
    while (p) {
        if (p->numero == numero) return p;
        p = p->suivant;
    }
    return NULL;
}

void afficher_chambres() {
    Chambre *p = listeChambres;

    while (p) {
        printf("Numero: %d\n", p->numero);
        printf("Type: %s\n", p->type);
        printf("Prix: %.2f\n", p->prix_nuit);
        printf("Statut: %d\n", p->statut);
        printf("\n");
        p = p->suivant;
    }
}

void modifier_chambre(int numero) {
    Chambre *c = rechercher_chambre(numero);
    if (!c) return;

    char type[20];
    float prix;

    printf("Nouveau type: ");
    scanf("%19s", type);

    printf("Nouveau prix: ");
    if (scanf("%f", &prix) != 1) return;

    strncpy(c->type, type, sizeof(c->type) - 1);
    c->type[sizeof(c->type) - 1] = '\0';
    c->prix_nuit = prix;
}

void supprimer_chambre(int numero) {
    Chambre *p = listeChambres;
    Chambre *prec = NULL;

    while (p && p->numero != numero) {
        prec = p;
        p = p->suivant;
    }

    if (!p) return;

    if (!prec)
        listeChambres = p->suivant;
    else
        prec->suivant = p->suivant;

    free(p);
}

void gerer_chambres() {
    int choix, num;
    float prix;
    char type[20];

    printf("\n--- Gestion des chambres ---\n");
    printf("1. Afficher toutes les chambres\n");
    printf("2. Ajouter une chambre\n");
    printf("3. Modifier une chambre\n");
    printf("4. Supprimer une chambre\n");
    printf("Votre choix : ");
    if (scanf("%d", &choix) != 1) { while(getchar()!='\n'); return; }

    switch (choix) {
        case 1: afficher_chambres(); break;
        case 2:
            printf("Numéro : "); scanf("%d",&num);
            printf("Type : "); scanf("%19s",type);
            printf("Prix : "); scanf("%f",&prix);
            {
                Chambre *c = creer_chambre(num,type,prix);
                if (c) { ajouter_chambre(c); printf("Chambre ajoutée.\n"); }
            }
            break;
        case 3: 
            printf("Numéro à modifier : "); scanf("%d",&num);
            modifier_chambre(num); 
            break;
        case 4: 
            printf("Numéro à supprimer : "); scanf("%d",&num);
            supprimer_chambre(num);
            break;
    }
}

/*
void sauvegarder_chambres() {
    FILE *f = fopen("chambres.txt", "w");
    if (!f) return;

    Chambre *p = listeChambres;
    while (p) {
        fprintf(f, "%d;%s;%.2f;%d\n",
                p->numero, p->type, p->prix_nuit, p->statut);
        p = p->suivant;
    }
    fclose(f);
}

void charger_chambres() {
   FILE *f = fopen("chambres.txt", "r");
    if (!f) return;

    liberer_chambres();

    int numero, statut;
    char type[20];
    float prix;

    while (fscanf(f, "%d;%19[^;];%f;%d\n", &numero, type, &prix, &statut) == 4) {
        Chambre *c = creer_chambre(numero, type, prix);
        if (c) {
            c->statut = statut;
            ajouter_chambre(c);
        }
    }

    fclose(f);
}
*/

void liberer_chambres() {
    Chambre *p = listeChambres;
    while (p) {
        Chambre *tmp = p;
        p = p->suivant;
        free(tmp);
    }
    listeChambres = NULL;
}
