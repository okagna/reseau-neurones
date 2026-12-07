#define NB_ENTREES 5


typedef struct {
    double x[NB_ENTREES];   /* TempInt, TempExt, Humid, Luminosite, Presence */
    double y; /* Conso en kWh */
} Echantillon;