#include <stdio.h>
#include <math.h>
#include <stddef.h>
#include "apprentissage.h"

// --- Fonctions d'activation et derivees ---
static double activer(double z, Activation act) {
    if (act == ACT_RELU) {
        return (z > 0.0) ? z : 0.0;
    }
    return 1.0 / (1.0 + exp(-z));
}

static double deriver(double z, double a, Activation act) {
    if (act == ACT_RELU) {
        return (z > 0.0) ? 1.0 : 0.0;
    }
    return a * (1.0 - a);
}

// --- Propagation avant (5 -> 8 -> 4 -> 1) ---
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

// --- Calcul de la MSE ---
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

// --- Retropropagation sur 1 iteration ---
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

// --- Denormalisation de la sortie ---
double denormaliser_y(double y_norm, const Normalisation *norm) {
    if (norm == NULL) return y_norm;
    return y_norm * (norm->max_y - norm->min_y) + norm->min_y;
}

// --- Entrainement sur plusieurs epoques ---
void entrainer_reseau(Reseau *r, Echantillon *app, int n_app,
                      const Echantillon *test, int n_test,
                      int nb_epoques, double lr, const char *chemin_erreurs) {
    if (r == NULL || app == NULL || n_app <= 0 || nb_epoques <= 0) return;

    FILE *f = (chemin_erreurs != NULL) ? fopen(chemin_erreurs, "w") : NULL;
    if (f != NULL) {
        fprintf(f, "epoque;mse_train;mse_test\n");
    }

    for (int ep = 1; ep <= nb_epoques; ep++) {
        melanger(app, n_app);

        for (int k = 0; k < n_app; k++) {
            forward_pass(r, app[k].x);
            retropropagation_1_iter(r, app[k].x, app[k].y, lr);
        }

        double mse_app = calculer_mse(r, app, n_app);
        double mse_test = (test != NULL && n_test > 0) ? calculer_mse(r, test, n_test) : 0.0;

        if (f != NULL) {
            fprintf(f, "%d;%.6f;%.6f\n", ep, mse_app, mse_test);
        }

        if (ep == 1 || ep % 500 == 0 || ep == nb_epoques) {
            printf("Epoque %4d/%d | MSE app : %.6f | MSE test : %.6f\n",
                   ep, nb_epoques, mse_app, mse_test);
        }
    }

    if (f != NULL) fclose(f);
}

// --- Sauvegarde complete (poids, biais, normalisation, hyperparametres) ---
int sauvegarder_modele_complet(const char *chemin, const Reseau *r,
                               const Normalisation *norm, int nb_epoques, double lr) {
    if (chemin == NULL || r == NULL || norm == NULL) return -1;

    FILE *f = fopen(chemin, "w");
    if (f == NULL) {
        perror(chemin);
        return -1;
    }

    fprintf(f, "# Hyperparametres\n");
    fprintf(f, "activation=%d learning_rate=%.6f epochs=%d\n", (int)r->act, lr, nb_epoques);

    fprintf(f, "# Normalisation min-max\n");
    for (int i = 0; i < NB_ENTREES; i++) {
        fprintf(f, "x%d_min=%.6f x%d_max=%.6f\n", i, norm->min_x[i], i, norm->max_x[i]);
    }
    fprintf(f, "y_min=%.6f y_max=%.6f\n", norm->min_y, norm->max_y);

    fprintf(f, "# W1\n");
    for (int i = 0; i < NB_ENTREES; i++) {
        for (int j = 0; j < N_H1; j++) fprintf(f, "%.6f ", r->W1[i][j]);
        fprintf(f, "\n");
    }

    fprintf(f, "# b1\n");
    for (int j = 0; j < N_H1; j++) fprintf(f, "%.6f ", r->b1[j]);
    fprintf(f, "\n");

    fprintf(f, "# W2\n");
    for (int i = 0; i < N_H1; i++) {
        for (int j = 0; j < N_H2; j++) fprintf(f, "%.6f ", r->W2[i][j]);
        fprintf(f, "\n");
    }

    fprintf(f, "# b2\n");
    for (int j = 0; j < N_H2; j++) fprintf(f, "%.6f ", r->b2[j]);
    fprintf(f, "\n");

    fprintf(f, "# W3\n");
    for (int i = 0; i < N_H2; i++) {
        for (int j = 0; j < N_OUT; j++) fprintf(f, "%.6f ", r->W3[i][j]);
        fprintf(f, "\n");
    }

    fprintf(f, "# b3\n");
    for (int j = 0; j < N_OUT; j++) fprintf(f, "%.6f ", r->b3[j]);
    fprintf(f, "\n");

    fclose(f);
    return 0;
}

// --- Evaluation sur le jeu de test (MAE, RMSE, R2) et export CSV ---
void evaluer_test(Reseau *r, const Echantillon *test, int n_test,
                  const Normalisation *norm, const char *chemin_predictions) {
    if (r == NULL || test == NULL || n_test <= 0 || norm == NULL) return;

    FILE *f = (chemin_predictions != NULL) ? fopen(chemin_predictions, "w") : NULL;
    if (f != NULL) {
        fprintf(f, "reel;predit;ecart\n");
    }

    double somme_abs = 0.0;
    double somme_carres = 0.0;
    double somme_y = 0.0;

    for (int k = 0; k < n_test; k++) {
        somme_y += denormaliser_y(test[k].y, norm);
    }
    double moyenne_y = somme_y / (double)n_test;
    double ss_tot = 0.0;

    for (int k = 0; k < n_test; k++) {
        double y_reel = denormaliser_y(test[k].y, norm);
        double y_pred = denormaliser_y(forward_pass(r, test[k].x), norm);
        double ecart = fabs(y_reel - y_pred);

        somme_abs += ecart;
        somme_carres += ecart * ecart;
        ss_tot += (y_reel - moyenne_y) * (y_reel - moyenne_y);

        if (f != NULL) {
            fprintf(f, "%.2f;%.2f;%.2f\n", y_reel, y_pred, ecart);
        }
    }

    if (f != NULL) fclose(f);

    double mae = somme_abs / (double)n_test;
    double rmse = sqrt(somme_carres / (double)n_test);
    double r2 = (ss_tot > 0.0) ? (1.0 - (somme_carres / ss_tot)) : 0.0;

    printf("\n--- Evaluation finale sur le jeu de test (%d lignes) ---\n", n_test);
    printf("MAE  : %.2f kWh\n", mae);
    printf("RMSE : %.2f kWh\n", rmse);
    printf("R2   : %.4f\n", r2);
}

// --- Prediction interactive au clavier ---
void predire_clavier(Reseau *r, const Normalisation *norm) {
    if (r == NULL || norm == NULL) return;

    double brut[NB_ENTREES];
    double x_norm[NB_ENTREES];
    const char *noms[NB_ENTREES] = {
        "Temperature interieure (C)",
        "Temperature exterieure (C)",
        "Humidite (%)",
        "Luminosite (lux)",
        "Presence (0 ou 1)"
    };

    printf("\n--- Prediction interactive ---\n");
    for (int i = 0; i < NB_ENTREES; i++) {
        printf("%s : ", noms[i]);
        if (scanf("%lf", &brut[i]) != 1) {
            printf("Saisie invalide.\n");
            return;
        }
        double etendue = norm->max_x[i] - norm->min_x[i];
        x_norm[i] = (etendue > 0.0) ? (brut[i] - norm->min_x[i]) / etendue : 0.0;
    }

    double pred_norm = forward_pass(r, x_norm);
    double pred_kwh = denormaliser_y(pred_norm, norm);
    printf("Consommation estimee : %.2f kWh\n", pred_kwh);
}