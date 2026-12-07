#include <stdio.h>
#include <stdlib.h>
#include "donnees.h"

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
                   &e->x[3], &e->x[4], &e->y) == 6) 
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
