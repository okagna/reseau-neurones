#ifndef RESEAU_H
#define RESEAU_H

#include "csv.h"

// --- Constantes du reseau (architecture 5 -> 8 -> 4 -> 1) ---
#define N_H1 8
#define N_H2 4
#define N_OUT 1
#define GRAINE 42

// --- Fonctions d'activation ---
typedef enum {
    ACT_RELU,
    ACT_SIGMOIDE
} Activation;

// --- Structure du reseau ---
typedef struct {
    double W1[NB_ENTREES][N_H1];
    double b1[N_H1];

    double W2[N_H1][N_H2];
    double b2[N_H2];

    double W3[N_H2][N_OUT];
    double b3[N_OUT];

    double h1[N_H1];
    double h2[N_H2];
    double out[N_OUT];

    Activation act;
} Reseau;

// --- Prototypes des fonctions ---
void initialiser_reseau(Reseau *r, Activation act);
void afficher_poids(const Reseau *r);
int sauvegarder_poids(const char *chemin, const Reseau *r);

#endif