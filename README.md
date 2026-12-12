## Projet Crash Tech — Groupe SUP_I _ Info3

Programme en C permettant d'extraire et de consulter des statistiques sur les accidents corporels de la route à partir d'un fichier CSV.

---

# Prérequis

- **Système** : Linux / macOS (ou WSL sous Windows)
- **Outils** : `gcc` et `make`
- **Données** : un fichier `.csv` utilisant `;` comme séparateur

# Forme du GitHub
Tous les fichier ayant la mention "cd" précédent leur nom sont des fichiers liés aux Programmes CRASH_DATA et PLACE_DU_MORT de Théo Ruan.
Nous avons mis a votre disposition un fichier ".zip" permettant de télécharger les fichiers du programme dans leur intégralité, makefile compris

# Compilation
"make" avec tous les fichiers contenus dans le fichier mis a disposition. Effectuer la commande dans le même dossier que les fichiers.

# Éxécution
./exec <mode séléctionné> <fichier.csv>

# Utilisation des modes
**YEAR_DATA:**
- Entrer une année entre 2005 et 2024 pour consulter le nombre d'accidents, et les nombres des différents types de sévérité
- Pendant l'observation d'une année on peut, atout moment, taper une autre année pour consulter ses informations
- Pour quitter le mode on peut appuyer sur 0

**AGE_DATA:**

**CRASH_DATA:**

**PLACE_DU_MORT**

