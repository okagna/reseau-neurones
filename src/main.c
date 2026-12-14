#include <stdio.h>
#include <stdlib.h>
#include "csv.h"
#include "reseau.h"
#include "apprentissage.h"


int main(void) {
    // --- MEMBRE 1 - SEMAINE 1 : Chargement, melange, separation et normalisation ---
    srand(42);   /* graine fixe : meme melange a chaque execution */

    size_t capacite = 600;
    Echantillon *data = malloc(capacite * sizeof(Echantillon));
    if (data == NULL) {
        perror("malloc data");
        return 1;
    }

    int n = lire_csv("data/energie_batiment.csv", data, (int)capacite);
    if (n <= 0) {
        free(data);
        return 1;
    }
    melanger(data, n);

    Echantillon *app, *test;
    int n_app, n_test;
    separer(data, n, &app, &n_app, &test, &n_test);

    Normalisation norm;
    calculer_min_max(app, n_app, &norm);   /* sur l'apprentissage seulement */

    printf("Lignes lues : %d\n", n);
    printf("Conso de la 1re ligne : %.1f\n", data[0].y);
    printf("Apprentissage : %d lignes | Test : %d lignes\n", n_app, n_test);
    printf("1re ligne du test (conso) : %.1f\n", test[0].y);
    printf("TempInt : min %.1f, max %.1f\n", norm.min_x[0], norm.max_x[0]);
    printf("TempExt : min %.1f, max %.1f\n", norm.min_x[1], norm.max_x[1]);
    printf("Humid  : min %.1f, max %.1f\n", norm.min_x[2], norm.max_x[2]);
    printf("Luminosite : min %.1f, max %.1f\n", norm.min_x[3], norm.max_x[3]);
    printf("Conso   : min %.1f, max %.1f\n", norm.min_y, norm.max_y);

    normaliser(app,  n_app,  &norm);   /* min/max de l'apprentissage */
    normaliser(test, n_test, &norm);   /* MEMES min/max, pas ceux du test */
    printf("1re ligne app normalisee : %.3f %.3f %.3f %.3f %.3f -> %.3f\n",
           app[0].x[0], app[0].x[1], app[0].x[2], app[0].x[3], app[0].x[4], app[0].y);

    // --- MEMBRE 2 - SEMAINE 2 : Initialisation, forward, MSE et 1 iteration de backprop ---
    Reseau r;
    initialiser_reseau(&r, ACT_RELU);
    double lr = 0.01;
    int nb_epoques = 3000;

    printf("\n--- Avant 1 iteration ---\n");
    afficher_poids(&r);
    double pred_avant = forward_pass(&r, app[0].x);
    double mse_avant = calculer_mse(&r, &app[0], 1);
    printf("Cible : %.4f | Pred : %.4f | MSE : %.6f\n", app[0].y, pred_avant, mse_avant);

    retropropagation_1_iter(&r, app[0].x, app[0].y, lr);

    printf("\n--- Apres 1 iteration ---\n");
    afficher_poids(&r);
    double pred_apres = forward_pass(&r, app[0].x);
    double mse_apres = calculer_mse(&r, &app[0], 1);
    printf("Cible : %.4f | Pred : %.4f | MSE : %.6f\n", app[0].y, pred_apres, mse_apres);

    // --- MEMBRE 2 & 3 - SEMAINE 3 : Entrainement complet, evaluation, sauvegarde et saisie clavier ---
    printf("\n--- Entrainement complet (%d epoques) ---\n", nb_epoques);
    entrainer_reseau(&r, app, n_app, test, n_test, nb_epoques, lr, "resultats/erreurs_epoques.csv");

    evaluer_test(&r, test, n_test, &norm, "resultats/predictions_test.csv");
    sauvegarder_modele_complet("resultats/poids_finaux.txt", &r, &norm, nb_epoques, lr);
    predire_clavier(&r, &norm);

    // --- Liberation memoire ---
    free(data);
    return 0;
}