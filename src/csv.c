#include "csv.h"

// --- Verification des plages de valeurs ---
bool valeurs_valides(const Echantillon *e) {
    if (e == NULL) return false;
    return (e->x[0] >= 18.0 && e->x[0] <= 26.0) &&     /* TempInt */
           (e->x[1] >= -5.0 && e->x[1] <= 40.0) &&     /* TempExt */
           (e->x[2] >= 20.0 && e->x[2] <= 90.0) &&     /* Humid */
           (e->x[3] >= 0.0  && e->x[3] <= 1000.0) &&   /* Luminosite */
           (e->x[4] == 0.0  || e->x[4] == 1.0) &&       /* Presence */
           (e->y >= 80.0    && e->y <= 650.0);         /* Conso */
}

// --- Lecture CSV dans un tableau de taille max ---
int lire_csv(const char *chemin, Echantillon *data, int max) {
    if (chemin == NULL || data == NULL || max <= 0) return -1;

    FILE *f = fopen(chemin, "r");
    if (f == NULL) {
        perror(chemin);
        return -1;
    }

    char ligne[256];
    int n = 0;

    if (fgets(ligne, sizeof ligne, f) == NULL) {       /* ignorer l'en-tete */
        fclose(f);
        return 0;
    }

    while (n < max && fgets(ligne, sizeof ligne, f) != NULL) {
        Echantillon e_tmp;
        if (sscanf(ligne, "%lf,%lf,%lf,%lf,%lf,%lf",
                   &e_tmp.x[0], &e_tmp.x[1], &e_tmp.x[2],
                   &e_tmp.x[3], &e_tmp.x[4], &e_tmp.y) == 6 && valeurs_valides(&e_tmp)) {
            data[n] = e_tmp;
            n++;                                       /* ligne valide */
        } else {
            fprintf(stderr, "Ligne ignoree : %s", ligne);
        }
    }

    fclose(f);
    return n;                                          /* nombre de lignes lues */
}

// --- Lecture CSV avec allocation dynamique (malloc / realloc) ---
Echantillon *lire_csv_dynamique(const char *chemin, int *nb_lignes) {
    if (chemin == NULL || nb_lignes == NULL) return NULL;
    *nb_lignes = 0;

    FILE *f = fopen(chemin, "r");
    if (f == NULL) {
        perror(chemin);
        return NULL;
    }

    char ligne[256];
    if (fgets(ligne, sizeof ligne, f) == NULL) {       /* ignorer l'en-tete */
        fclose(f);
        return NULL;
    }

    int capacite = 128;
    int n = 0;
    Echantillon *data = malloc((size_t)capacite * sizeof(Echantillon));
    if (data == NULL) {
        perror("malloc");
        fclose(f);
        return NULL;
    }

    while (fgets(ligne, sizeof ligne, f) != NULL) {
        Echantillon e_tmp;
        if (sscanf(ligne, "%lf,%lf,%lf,%lf,%lf,%lf",
                   &e_tmp.x[0], &e_tmp.x[1], &e_tmp.x[2],
                   &e_tmp.x[3], &e_tmp.x[4], &e_tmp.y) == 6 && valeurs_valides(&e_tmp)) {
            if (n >= capacite) {
                int nouvelle_cap = capacite * 2;
                Echantillon *tmp = realloc(data, (size_t)nouvelle_cap * sizeof(Echantillon));
                if (tmp == NULL) {
                    perror("realloc");
                    free(data);
                    fclose(f);
                    *nb_lignes = 0;
                    return NULL;
                }
                data = tmp;
                capacite = nouvelle_cap;
            }
            data[n] = e_tmp;
            n++;
        } else {
            fprintf(stderr, "Ligne ignoree : %s", ligne);
        }
    }

    fclose(f);
    *nb_lignes = n;
    return data;
}

// --- Melange Fisher-Yates ---
void melanger(Echantillon *data, int n) {
    if (data == NULL || n <= 1) return;

    for (int i = n - 1; i > 0; i--) {                  /* de la derniere case vers le debut */
        int j = rand() % (i + 1);                      /* indice au hasard entre 0 et i */
        Echantillon tmp = data[i];                     /* echange des cases i et j */
        data[i] = data[j];
        data[j] = tmp;
    }
}

// --- Separation 80% apprentissage / 20% test ---
void separer(Echantillon *data, int n,
             Echantillon **app, int *n_app,
             Echantillon **test, int *n_test) {
    if (data == NULL || app == NULL || n_app == NULL || test == NULL || n_test == NULL || n <= 0) return;

    *n_app = (int)((double)n * 0.8);                   /* 520 * 0.8 = 416 lignes */
    *n_test = n - *n_app;                              /* 520 - 416 = 104 lignes */

    *app = data;                                       /* debut du tableau */
    *test = data + *n_app;                             /* debut du jeu de test */
}

// --- Calcul min-max sur l'apprentissage uniquement ---
void calculer_min_max(const Echantillon *data, int n, Normalisation *norm) {
    if (data == NULL || norm == NULL || n <= 0) return;

    for (int j = 0; j < NB_ENTREES; j++) {
        norm->min_x[j] = data[0].x[j];
        norm->max_x[j] = data[0].x[j];
    }
    norm->min_y = data[0].y;
    norm->max_y = data[0].y;

    for (int i = 1; i < n; i++) {
        for (int j = 0; j < NB_ENTREES; j++) {
            if (data[i].x[j] < norm->min_x[j]) norm->min_x[j] = data[i].x[j];
            if (data[i].x[j] > norm->max_x[j]) norm->max_x[j] = data[i].x[j];
        }
        if (data[i].y < norm->min_y) norm->min_y = data[i].y;
        if (data[i].y > norm->max_y) norm->max_y = data[i].y;
    }
}

// --- Normalisation min-max entre 0 et 1 ---
void normaliser(Echantillon *data, int n, const Normalisation *norm) {
    if (data == NULL || norm == NULL || n <= 0) return;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < NB_ENTREES; j++) {
            double etendue_x = norm->max_x[j] - norm->min_x[j];
            data[i].x[j] = (etendue_x > 0.0) ? (data[i].x[j] - norm->min_x[j]) / etendue_x : 0.0;
        }
        double etendue_y = norm->max_y - norm->min_y;
        data[i].y = (etendue_y > 0.0) ? (data[i].y - norm->min_y) / etendue_y : 0.0;
    }
}
