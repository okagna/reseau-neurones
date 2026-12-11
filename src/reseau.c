
#include "reseau.h"

// Tire un poids aleatoire non nul entre -0.5 et 0.5
static double poids_hasard(void) {
    double v = ((double)rand() / (double)RAND_MAX) - 0.5;
    if (v == 0.0) v = 0.1;
    return v;
}

// Initialise les poids au hasard et met les biais a 0
/*


*/
void initialiser_reseau(Reseau *r, Activation act) {
    if (r == NULL) return;
    r->act = act;

    for (int i = 0; i < NB_ENTREES; i++)
        for (int j = 0; j < N_H1; j++)
            r->W1[i][j] = poids_hasard();
    for (int j = 0; j < N_H1; j++) { r->b1[j] = 0.0; r->h1[j] = 0.0; }

    for (int i = 0; i < N_H1; i++)
        for (int j = 0; j < N_H2; j++)
            r->W2[i][j] = poids_hasard();
    for (int j = 0; j < N_H2; j++) { r->b2[j] = 0.0; r->h2[j] = 0.0; }

    for (int i = 0; i < N_H2; i++)
        for (int j = 0; j < N_OUT; j++)
            r->W3[i][j] = poids_hasard();
    for (int j = 0; j < N_OUT; j++) { r->b3[j] = 0.0; r->out[j] = 0.0; }
}

// Affiche quelques poids et biais dans le terminal
void afficher_poids(const Reseau *r) {
    if (r == NULL) return;
    printf("W1[0][0] = %.4f | b1[0] = %.4f\n", r->W1[0][0], r->b1[0]);
    printf("W2[0][0] = %.4f | b2[0] = %.4f\n", r->W2[0][0], r->b2[0]);
    printf("W3[0][0] = %.4f | b3[0] = %.4f\n", r->W3[0][0], r->b3[0]);
}

// Sauvegarde tous les poids et biais dans un fichier texte
int sauvegarder_poids(const char *chemin, const Reseau *r) {
    if (chemin == NULL || r == NULL) return -1;

    FILE *f = fopen(chemin, "w");
    if (f == NULL) { perror(chemin); return -1; }

    fprintf(f, "W1\n");
    for (int i = 0; i < NB_ENTREES; i++) {
        for (int j = 0; j < N_H1; j++) fprintf(f, "%.6f ", r->W1[i][j]);
        fprintf(f, "\n");
    }

    fprintf(f, "b1\n");
    for (int j = 0; j < N_H1; j++) fprintf(f, "%.6f ", r->b1[j]);
    fprintf(f, "\n");

    fprintf(f, "W2\n");
    for (int i = 0; i < N_H1; i++) {
        for (int j = 0; j < N_H2; j++) fprintf(f, "%.6f ", r->W2[i][j]);
        fprintf(f, "\n");
    }

    fprintf(f, "b2\n");
    for (int j = 0; j < N_H2; j++) fprintf(f, "%.6f ", r->b2[j]);
    fprintf(f, "\n");

    fprintf(f, "W3\n");
    for (int i = 0; i < N_H2; i++) {
        for (int j = 0; j < N_OUT; j++) fprintf(f, "%.6f ", r->W3[i][j]);
        fprintf(f, "\n");
    }

    fprintf(f, "b3\n");
    for (int j = 0; j < N_OUT; j++) fprintf(f, "%.6f ", r->b3[j]);
    fprintf(f, "\n");

    fclose(f);
    return 0;
}
