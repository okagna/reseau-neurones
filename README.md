# EcoSmart Building — Réseau de neurones en C

Projet d'équipe réalisé en Bachelor 2 Informatique à l'**ESGI** (2026-2027) : un **réseau de neurones codé en C**, sans bibliothèque, qui prédit la **consommation énergétique d'un bâtiment** à partir de mesures de capteurs.

> Projet en cours, réalisé à 3. Ce dépôt contient pour l'instant la partie **acquisition et préparation des données**, dont je suis responsable (membre 1).

---

## Les données

Le fichier `data/energie_batiment.csv` contient les mesures d'un bâtiment. Chaque ligne associe 5 entrées à une sortie :

| Entrées (`x`) | Sortie (`y`) |
|---|---|
| Température intérieure, température extérieure, humidité, luminosité, présence (0 / 1) | Consommation en kWh |

## Ce qui est fait : préparation des données (`src/csv.c`)

- **Lecture du CSV** dans un tableau de structures `Echantillon`, en ignorant l'en-tête.
- **Contrôle des valeurs** : les lignes incomplètes ou hors des plages réalistes (ex. température intérieure entre 18 et 26 °C) sont écartées et signalées.
- **Mélange aléatoire** des lignes (algorithme de Fisher-Yates), avec une graine fixe pour des résultats reproductibles.
- **Séparation** en 80 % pour l'apprentissage et 20 % pour le test, sans recopier les données (pointeurs).
- **Normalisation min-max** entre 0 et 1. Les minimums et maximums sont calculés **uniquement sur les données d'apprentissage**, puis appliqués aux données de test, pour ne pas fausser l'évaluation.

## Prochaines étapes (équipe)

- Réseau de neurones : propagation avant, rétropropagation, entraînement
- Évaluation des prédictions sur les données de test
- Export des résultats (`resultats/`)

## Compiler et lancer

```bash
gcc -Wall -Iinclude src/*.c -o energie
./energie
```

Sous Windows : `energie.exe`. Le programme affiche le nombre de lignes lues, la répartition apprentissage / test et les valeurs min / max de chaque colonne.

## Structure

```
├── data/        → jeu de données (CSV)
├── include/     → csv.h (structures et prototypes)
├── src/         → csv.c (lecture, contrôle, mélange, séparation, normalisation), main.c
└── resultats/   → résultats du modèle
```

---

Partie données : **Yohann Ondongo Okagna** · [Portfolio](https://okagna.github.io/portfolio)
