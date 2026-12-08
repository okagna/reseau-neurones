#include "csv.h"


int main(void) {
    srand(42);   /* graine fixe : meme melange a chaque execution */

Echantillon data[600];

    int n = lire_csv("data/energie_batiment.csv", data, 600);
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

return 0;
}