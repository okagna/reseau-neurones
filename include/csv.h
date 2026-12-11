#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#ifndef CSV_H
#define CSV_H


#define NB_ENTREES 5


typedef struct {
    double x[NB_ENTREES];   /* TempInt, TempExt, Humid, Luminosite, Presence */
    double y; /* Conso en kWh */
} Echantillon;

typedef struct {
    double min_x[NB_ENTREES];   /* min de chaque entree */
    double max_x[NB_ENTREES];   /* max de chaque entree */
    double min_y, max_y;        /* min et max de la conso */
} Normalisation;

int lire_csv(const char *chemin, Echantillon *data, int max);
void melanger(Echantillon *data, int n);
void separer(Echantillon *data, int n,
             Echantillon **app, int *n_app,
             Echantillon **test,  int *n_test);
void calculer_min_max(const Echantillon *data, int n, Normalisation *norm);
void normaliser(Echantillon *data, int n, const Normalisation *norm);
bool valeurs_valides(const Echantillon *e);

#endif