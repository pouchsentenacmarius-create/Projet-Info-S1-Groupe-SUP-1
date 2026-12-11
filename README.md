# Projet Crash Tech — Groupe SUP_I

Programme en C permettant d'extraire et de consulter des statistiques sur les accidents corporels de la route à partir d'un fichier CSV.


## Prérequis

- Système : Linux / macOS (ou WSL sous Windows)
- Outils : `gcc` et `make`
- Données : un fichier `.csv` utilisant `;` comme séparateur contenant des données données sur les accidents de la route de la forme: year;collision_id;vehicul_id;location;user_type;severity;gender;birth_year;purpose

## Forme du GitHub
Toute fonction ayant la mention "CD" avant son nom signifie qu'elle est rattachée aux programmes CRASH_DATA et PLACE_DU_MORT de Theo.
Nous avons mis a votre disposition une fichier contenant toutes les fonctions ".h" et ".c" et le makefile permettant d'éxécuter tout le programme.
Les fonctions pour les autres modes sont seulement en 2 fichier, 1 en ".h" et un en ".c".
