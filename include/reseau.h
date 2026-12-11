#include <stdio.h>
#include <stdlib.h>
/*
Déclarations et structures

Ce fichier définit les constantes, les types et les prototypes des fonctions que
le Membre 2 implémente dans reseau.c et que les autres fichiers (apprentissage.c, main.c) peuvent utiliser.
*/

#ifndef RESEAU_H //Garde d'inclusion: Empèchent que le contenu de reseau.h soit inclus plusieurs fois dans
                 //une même compilation, ce qui provoquerait des erreurs de redéfinition de types ou de fonctions
                 //ifndef define et endif RESEAU_H
#define RESEAU_H

#include "csv.h" /* pour réutiliser ce que le Membre 1 a défini */

// Tailles des couches cachées, sortie et graine aleatoire
#define N_H1 8
#define N_H2 4
#define N_OUT 1
#define GRAINE 42

// Choix de la fonction d'activation
typedef enum {
    ACT_RELU,
    ACT_SIGMOIDE
} Activation;

// Poids, biais et sorties du reseau (5 -> 8 -> 4 -> 1)
// on utilise double pour plus de pr�cision car il prend en compte plus de chiffres apr�s la virgule
typedef struct {
    double W1[NB_ENTREES][N_H1];
    double b1[N_H1];

    double W2[N_H1][N_H2];
    double b2[N_H2];

    double W3[N_H2][N_OUT];
    double b3[N_OUT];

    double h1[N_H1];
    double h2[N_H2];
    double out[N_OUT];

    Activation act;
} Reseau;

// Fonctions principales du reseau
void initialiser_reseau(Reseau *r, Activation act);
void afficher_poids(const Reseau *r);
int sauvegarder_poids(const char *chemin, const Reseau *r);

#endif
