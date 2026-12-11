#ifndef APPRENTISSAGE_H
#define APPRENTISSAGE_H

#include "reseau.h"

// Calcule la sortie du reseau pour un vecteur d'entrees (5 -> 8 -> 4 -> 1)
double forward_pass(Reseau *r, const double entrees[NB_ENTREES]);

// Calcule l'erreur quadratique moyenne (MSE) sur un tableau d'echantillons
double calculer_mse(Reseau *r, const Echantillon *donnees, int nb_echantillons);

// Effectue 1 iteration de retropropagation et met a jour les poids et biais
void retropropagation_1_iter(Reseau *r, const double entrees[NB_ENTREES], double cible, double lr);



#endif