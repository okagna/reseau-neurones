#include <math.h>
#include <stddef.h>
#include "apprentissage.h"

// Applique ReLU ou Sigmoide
static double activer(double z, Activation act) {
    if (act == ACT_RELU) {
        return (z > 0.0) ? z : 0.0;
    }
    return 1.0 / (1.0 + exp(-z));
}

// Derivee de la fonction d'activation
static double deriver(double z, double a, Activation act) {
    if (act == ACT_RELU) {
        return (z > 0.0) ? 1.0 : 0.0;
    }
    return a * (1.0 - a);
}

// Propagation avant : 5 -> 8 -> 4 -> 1
double forward_pass(Reseau *r, const double entrees[NB_ENTREES]) {
    if (r == NULL || entrees == NULL) return 0.0;

    for (int j = 0; j < N_H1; j++) {
        double z = r->b1[j];
        for (int i = 0; i < NB_ENTREES; i++) {
            z += entrees[i] * r->W1[i][j];
        }
        r->h1[j] = activer(z, r->act);
    }

    for (int j = 0; j < N_H2; j++) {
        double z = r->b2[j];
        for (int i = 0; i < N_H1; i++) {
            z += r->h1[i] * r->W2[i][j];
        }
        r->h2[j] = activer(z, r->act);
    }

    for (int j = 0; j < N_OUT; j++) {
        double z = r->b3[j];
        for (int i = 0; i < N_H2; i++) {
            z += r->h2[i] * r->W3[i][j];
        }
        r->out[j] = (r->act == ACT_RELU) ? z : activer(z, ACT_SIGMOIDE);
    }

    return r->out[0];
}

// Calcul de la MSE sur un tableau d'echantillons
double calculer_mse(Reseau *r, const Echantillon *donnees, int nb_echantillons) {
    if (r == NULL || donnees == NULL || nb_echantillons <= 0) return 0.0;

    double somme = 0.0;
    for (int k = 0; k < nb_echantillons; k++) {
        double pred = forward_pass(r, donnees[k].x);
        double err = donnees[k].y - pred;
        somme += err * err;
    }
    return somme / (double)nb_echantillons;
}

// Retropropagation sur 1 iteration et mise a jour des poids/biais
void retropropagation_1_iter(Reseau *r, const double entrees[NB_ENTREES], double cible, double lr) {
    if (r == NULL || entrees == NULL) return;

    double z1[N_H1];
    double z2[N_H2];

    for (int j = 0; j < N_H1; j++) {
        z1[j] = r->b1[j];
        for (int i = 0; i < NB_ENTREES; i++) z1[j] += entrees[i] * r->W1[i][j];
    }
    for (int j = 0; j < N_H2; j++) {
        z2[j] = r->b2[j];
        for (int i = 0; i < N_H1; i++) z2[j] += r->h1[i] * r->W2[i][j];
    }

    double d3 = (r->act == ACT_RELU)
                ? (r->out[0] - cible)
                : (r->out[0] - cible) * r->out[0] * (1.0 - r->out[0]);

    double d2[N_H2];
    for (int i = 0; i < N_H2; i++) {
        d2[i] = (d3 * r->W3[i][0]) * deriver(z2[i], r->h2[i], r->act);
    }

    double d1[N_H1];
    for (int i = 0; i < N_H1; i++) {
        double somme = 0.0;
        for (int j = 0; j < N_H2; j++) {
            somme += d2[j] * r->W2[i][j];
        }
        d1[i] = somme * deriver(z1[i], r->h1[i], r->act);
    }

    for (int i = 0; i < N_H2; i++) {
        r->W3[i][0] -= lr * r->h2[i] * d3;
    }
    r->b3[0] -= lr * d3;

    for (int i = 0; i < N_H1; i++) {
        for (int j = 0; j < N_H2; j++) {
            r->W2[i][j] -= lr * r->h1[i] * d2[j];
        }
    }
    for (int j = 0; j < N_H2; j++) {
        r->b2[j] -= lr * d2[j];
    }

    for (int i = 0; i < NB_ENTREES; i++) {
        for (int j = 0; j < N_H1; j++) {
            r->W1[i][j] -= lr * entrees[i] * d1[j];
        }
    }
    for (int j = 0; j < N_H1; j++) {
        r->b1[j] -= lr * d1[j];
    }
}

