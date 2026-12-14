#ifndef CSV_H
#define CSV_H

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

// --- Constantes des donnees ---
#define NB_ENTREES 5

// --- Structures de donnees ---
typedef struct {
    double x[NB_ENTREES];   /* TempInt, TempExt, Humid, Luminosite, Presence */
    double y;               /* Conso en kWh */
} Echantillon;

typedef struct {
    double min_x[NB_ENTREES];   /* min de chaque entree (apprentissage) */
    double max_x[NB_ENTREES];   /* max de chaque entree (apprentissage) */
    double min_y;               /* min de la conso (apprentissage) */
    double max_y;               /* max de la conso (apprentissage) */
} Normalisation;

// --- Lecture et validation CSV ---
bool valeurs_valides(const Echantillon *e);
int lire_csv(const char *chemin, Echantillon *data, int max);
Echantillon *lire_csv_dynamique(const char *chemin, int *nb_lignes);

// --- Melange, separation et normalisation ---
void melanger(Echantillon *data, int n);
void separer(Echantillon *data, int n,
             Echantillon **app, int *n_app,
             Echantillon **test, int *n_test);
void calculer_min_max(const Echantillon *data, int n, Normalisation *norm);
void normaliser(Echantillon *data, int n, const Normalisation *norm);

#endif