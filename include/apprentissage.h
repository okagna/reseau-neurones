#ifndef APPRENTISSAGE_H
#define APPRENTISSAGE_H

#include "reseau.h"

// --- Forward et erreur (Semaine 2) ---
double forward_pass(Reseau *r, const double entrees[NB_ENTREES]);
double calculer_mse(Reseau *r, const Echantillon *donnees, int nb_echantillons);
void retropropagation_1_iter(Reseau *r, const double entrees[NB_ENTREES], double cible, double lr);

// --- Normalisation et entrainement (Semaine 3) ---
double denormaliser_y(double y_norm, const Normalisation *norm);
void entrainer_reseau(Reseau *r, Echantillon *app, int n_app,
                      const Echantillon *test, int n_test,
                      int nb_epoques, double lr, const char *chemin_erreurs);

// --- Sauvegarde, evaluation et saisie clavier (Semaine 3) ---
int sauvegarder_modele_complet(const char *chemin, const Reseau *r,
                               const Normalisation *norm, int nb_epoques, double lr);
void evaluer_test(Reseau *r, const Echantillon *test, int n_test,
                  const Normalisation *norm, const char *chemin_predictions);
void predire_clavier(Reseau *r, const Normalisation *norm);

#endif