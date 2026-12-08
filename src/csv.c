#include "csv.h"

bool valeurs_valides(const Echantillon *e)
{
   return (e->x[0] >= 18 && e->x[0] <= 26) &&   /* TempInt */
          (e->x[1] >= -5 && e->x[1] <= 40) &&   /* TempExt */
          (e->x[2] >= 20 && e->x[2] <= 90) &&  /* Humid */
          (e->x[3] >= 0 && e->x[3] <= 1000) && /*Luminosite */
          (e->x[4] == 0 || e->x[4] == 1) &&      /* Presence */
          (e->y >= 80 && e->y <= 650);                        /* Conso */
}

int lire_csv(const char *chemin, Echantillon *data, int max) 
{ 
    FILE *f = fopen(chemin, "r"); 
    char ligne[256]; 
    int n = 0; 
  
    if (f == NULL) { perror(chemin); return -1; } 
    fgets(ligne, sizeof ligne, f);                 /* ignorer l'en-tete */ 
    while (n < max && fgets(ligne, sizeof ligne, f) != NULL) { 
        Echantillon *e = &data[n]; 
        if (sscanf(ligne, "%lf,%lf,%lf,%lf,%lf,%lf", 
                   &e->x[0], &e->x[1], &e->x[2], 
                   &e->x[3], &e->x[4], &e->y) == 6 && valeurs_valides(e)) 
            n++;                                   /* ligne valide */ 
        else 
            fprintf(stderr, "Ligne ignoree : %s", ligne); 
    } 
    fclose(f); 
    return n;                                      /* nombre de lignes lues */ 
}


/* Melange les n echantillons au hasard (algorithme de Fisher-Yates) */
void melanger(Echantillon *data, int n)
{
    int i, j;
    Echantillon tmp;

    for (i=n-1; i>0; i--) {       /* de la derniere case vers le debut */
        j=rand()%(i+1);           /* indice au hasard entre 0 et i */

        tmp=data[i];              /* echange des cases i et j */
        data[i]=data[j];
        data[j]=tmp;
    }
}


/* Coupe le tableau (deja melange) en deux parties, sans recopier les donnees :
   - apprentissage : les 80 % premieres lignes
   - test          : les 20 % restantes
   app et test sont des pointeurs vers des cases du tableau data. */
void separer(Echantillon *data, int n,
             Echantillon **app, int *n_app,
             Echantillon **test,  int *n_test)
{
    *n_app = (int)(n * 0.8);      /* 520 * 0.8 = 416 lignes */
    *n_test  = n - *n_app;        /* 520 - 416 = 104 lignes */

    *app = data;                  /* debut du tableau */
    *test = data + *n_app;       /* case numero 416 */
}


/* Calcule le min et le max de chaque colonne sur les n lignes de data.
   A appeler sur le jeu d'APPRENTISSAGE seulement. */
void calculer_min_max(const Echantillon *data, int n, Normalisation *norm)
{
    int i, j;

    /* On part de la premiere ligne */
    for (j = 0; j < NB_ENTREES; j++) {
        norm->min_x[j] = data[0].x[j];
        norm->max_x[j] = data[0].x[j];
    }
    norm->min_y = data[0].y;
    norm->max_y = data[0].y;

    /* On compare avec toutes les autres lignes */
    for (i = 1; i < n; i++) {
        for (j = 0; j < NB_ENTREES; j++) {
            if (data[i].x[j] < norm->min_x[j]) norm->min_x[j] = data[i].x[j];
            if (data[i].x[j] > norm->max_x[j]) norm->max_x[j] = data[i].x[j];
        }
        if (data[i].y < norm->min_y) norm->min_y = data[i].y;
        if (data[i].y > norm->max_y) norm->max_y = data[i].y;
    }
}


/* Ramene chaque valeur entre 0 et 1 : x' = (x - min) / (max - min).
   Les min/max viennent de l'apprentissage, meme pour normaliser le test. */
void normaliser(Echantillon *data, int n, const Normalisation *norm)
{
    int i, j;
    for (i = 0; i < n; i++) {
        for (j = 0; j < NB_ENTREES; j++)
            data[i].x[j] = (data[i].x[j] - norm->min_x[j])
                         / (norm->max_x[j] - norm->min_x[j]);
        data[i].y = (data[i].y - norm->min_y) / (norm->max_y - norm->min_y);
    }
}
