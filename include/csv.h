#define NB_ENTREES 5


typedef struct {
    double x[NB_ENTREES];   /* TempInt, TempExt, Humid, Luminosite, Presence */
    double y; /* Conso en kWh */
} Echantillon;

int lire_csv(const char *chemin, Echantillon *data, int max);
void melanger(Echantillon *data, int n);
void separer(Echantillon *data, int n,
             Echantillon **app, int *n_app,
             Echantillon **test,  int *n_test);
