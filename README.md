# EcoSmart Building — Réseau de neurones en C


Le programme est un **réseau de neurones codé en C, sans bibliothèque d'IA**. À partir de 5 mesures de capteurs, il prédit la **consommation énergétique d'un bâtiment** en kWh.

## Les données

Le fichier `data/energie_batiment.csv` contient 520 relevés horaires. Chaque ligne associe 5 entrées à une sortie :

| Entrées | Sortie |
|---|---|
| Température intérieure, température extérieure, humidité, luminosité, présence (0 / 1) | Consommation en kWh |

## Fonctionnement

1. **Préparation des données** (`src/csv.c`) : lecture et contrôle du CSV, mélange (Fisher-Yates, `srand(42)`), séparation 80 % apprentissage / 20 % test, normalisation min-max calculée sur l'apprentissage seulement.
2. **Réseau** (`src/reseau.c`) : réseau 5 → 8 → 4 → 1 stocké sous forme de matrices d'adjacence `W1[5][8]`, `W2[8][4]`, `W3[4][1]` et de biais, poids initialisés au hasard (jamais à 0).
3. **Apprentissage** (`src/apprentissage.c`) : propagation avant (ReLU), rétropropagation, 3 000 époques avec un taux d'apprentissage de 0,01, évaluation sur le jeu de test (MAE, RMSE, R²) et prédiction au clavier.

## Compilation

```
make
```

Le Makefile compile avec `gcc -Wall -Wextra -std=c99 -lm`, sans avertissement.
Sous Windows avec MSYS2, la commande s'appelle `mingw32-make` (ou `make` si une copie `make.exe` a été créée).

Sans `make`, la commande équivalente est :

```
gcc -Wall -Wextra -std=c99 -Iinclude src/main.c src/csv.c src/reseau.c src/apprentissage.c -o energie -lm
```

Pour supprimer les fichiers compilés : `make clean`.

## Exécution

Le programme se lance **depuis la racine du projet**, pour trouver `data/` et `resultats/` :

```
./energie          # Linux / Git Bash
.\energie.exe      # PowerShell
```

À la fin, il demande les 5 valeurs d'une situation et affiche la consommation estimée.

## Exemple de sortie

Sortie obtenue sous Windows (extrait). Les valeurs exactes dépendent du système, car `rand()` ne donne pas les mêmes nombres sous Windows et sous Linux.

```
Lignes lues : 520
Apprentissage : 416 lignes | Test : 104 lignes
TempExt : min -5.0, max 40.0
Conso   : min 84.0, max 603.0

--- Entrainement complet (3000 epoques) ---
Epoque    1/3000 | MSE app : 0.033377 | MSE test : 0.025853
Epoque  500/3000 | MSE app : 0.000704 | MSE test : 0.000499
Epoque 1000/3000 | MSE app : 0.000477 | MSE test : 0.000430
Epoque 3000/3000 | MSE app : 0.000392 | MSE test : 0.000424

--- Evaluation finale sur le jeu de test (104 lignes) ---
MAE  : 7.74 kWh
RMSE : 10.68 kWh
R2   : 0.9857

--- Prediction interactive ---
Temperature interieure (C) : 12
Temperature exterieure (C) : 20
Humidite (%) : 34
Luminosite (lux) : 34
Presence (0 ou 1) : 1
Consommation estimee : 255.64 kWh
```

## Fichiers générés

Le programme écrit trois fichiers dans `resultats/` :

| Fichier | Contenu |
|---|---|
| `erreurs_epoques.csv` | MSE d'apprentissage et de test à chaque époque (`epoque;mse_train;mse_test`) |
| `poids_finaux.txt` | Hyperparamètres, min/max de normalisation, puis W1, b1, W2, b2, W3, b3 |
| `predictions_test.csv` | Valeur réelle, valeur prédite et écart en kWh pour chaque ligne de test (`reel;predit;ecart`) |

## Mémoire

Vérification avec Valgrind sous Ubuntu (WSL), qui envoie aussi les 5 valeurs demandées au clavier :

```
echo "21 8 50 400 1" | valgrind --leak-check=full ./energie
```

Résultat : toute la mémoire allouée est libérée, sans aucune erreur.

```
==2365== HEAP SUMMARY:
==2365==     in use at exit: 0 bytes in 0 blocks
==2365==   total heap usage: 11 allocs, 11 frees, 52,192 bytes allocated
==2365==
==2365== All heap blocks were freed -- no leaks are possible
==2365==
==2365== ERROR SUMMARY: 0 errors from 0 contexts (suppressed: 0 from 0)
```

![Capture Valgrind](docs/valgrind.png)

## Structure du projet

```
├── Makefile
├── README.md
├── CONTRIBUTIONS.md
├── data/        → energie_batiment.csv
├── include/     → csv.h, reseau.h, apprentissage.h
├── src/         → main.c, csv.c, reseau.c, apprentissage.c
└── resultats/   → fichiers générés par le programme
```

