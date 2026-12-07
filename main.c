#include <stdio.h>
#include <stdlib.h>
#include "donnees.h"


int main(void) {
    srand(42);   /* graine fixe : meme melange a chaque execution */

Echantillon data[600];

    int n = lire_csv("data/Donnees_CSV_projet.csv", data, 600);
    melanger(data, n);

    Echantillon *train, *test;
    int n_train, n_test;
    separer(data, n, &train, &n_train, &test, &n_test);

    printf("Lignes lues : %d\n", n);
    printf("Conso de la 1re ligne : %.1f\n", data[0].y);
    printf("Apprentissage : %d lignes | Test : %d lignes\n", n_train, n_test);
    printf("1re ligne du test (conso) : %.1f\n", test[0].y);


return 0;
}