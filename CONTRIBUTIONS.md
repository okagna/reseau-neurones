# Contributions

Dépôt Git : https://github.com/okagna/reseau-neurones

## Membre 1 – Acquisition et normalisation des données

**Yohann Ondongo Okagna**

Fichiers : `include/csv.h`, `src/csv.c`, première version de `src/main.c`

| Fonction / structure | Rôle |
| --- | --- |
| `Echantillon` | Structure d'un relevé : 5 entrées et la consommation |
| `Normalisation` | Structure des min/max de chaque colonne |
| `lire_csv` | Lecture du CSV ligne par ligne, en ignorant l'en-tête |
| `valeurs_valides` | Vérification des plages de valeurs de chaque ligne |
| `melanger` | Mélange des lignes (Fisher-Yates, `srand(42)`) |
| `separer` | Séparation apprentissage 80 % / test 20 %, sans copie |
| `calculer_min_max` | Calcul des min/max sur le jeu d'apprentissage |
| `normaliser` | Normalisation min-max des deux jeux |

Autres : architecture du dépôt (`include/`, `src/`, `data/`), Makefile, README.

## Membres 2 et 3 – Modélisation du réseau et apprentissage

**Diallo Alpha** 

Fichiers : `include/reseau.h`, `src/reseau.c`

| Fonction / structure | Rôle |
| --- | --- |
| `Reseau`, `Activation` | Structure du réseau (matrices W1, W2, W3, biais, activations) et choix ReLU / sigmoïde |
| `initialiser_reseau` | Initialisation aléatoire des poids (jamais à 0) et des biais |
| `afficher_poids` | Affichage console de quelques poids |
| `sauvegarder_poids` | Écriture des poids et biais dans un fichier |
| `lire_csv_dynamique` | Lecture du CSV avec `malloc` / `realloc` (dans `src/csv.c`) |



Fichiers : `include/apprentissage.h`, `src/apprentissage.c`

| Fonction | Rôle |
| --- | --- |
| `forward_pass` | Propagation avant 5 → 8 → 4 → 1 |
| `calculer_mse` | Erreur quadratique moyenne sur un jeu de données |
| `retropropagation_1_iter` | Calcul des deltas et mise à jour des poids sur un exemple |
| `entrainer_reseau` | Boucle d'apprentissage sur plusieurs époques, export des erreurs |
| `denormaliser_y` | Conversion de la sortie normalisée en kWh |
| `evaluer_test` | MAE, RMSE et R² sur le jeu de test, export des prédictions |
| `sauvegarder_modele_complet` | Sauvegarde des poids, des min/max et des hyperparamètres |
| `predire_clavier` | Prédiction à partir de 5 valeurs saisies au clavier |
