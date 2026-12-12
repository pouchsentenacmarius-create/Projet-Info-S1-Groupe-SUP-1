## Projet Crash Tech — Groupe SUP_I _ Info3

Programme en C permettant d'extraire et de consulter des statistiques sur les accidents corporels de la route à partir d'un fichier CSV.

---

# Prérequis

- **Système** : Linux / macOS (ou WSL sous Windows)
- **Outils** : `gcc` et `make`
- **Données** : un fichier `.csv` utilisant `;` comme séparateur

# Forme du GitHub
Les modes Year_Data et Age_Data sont compris dans les fichier .h et.c, tous les autres fichiers .h et .c sont utilisés pour Crash_Data et Place_Du_Mort.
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
- Entrer une année jusqu'à 4 chiffre au maximum puis entrer l'ID de l'accident (par exemple: année:2006, l'ID de l'accident:10 ou 000010 )
- Après la saisi de l'année et l'ID de l'accident recherché si l'accident recherché existe le programme afficherai les information sur 
  l'accident, les véhicule et les victimes impliqué
- le programme bouclera et redemandera une année et un ID de l'accident pour commencer une autre recherche
  
**PLACE_DU_MORT**
- Apres l'exécution, le programme affichera le nombre de personne mort et le nombre de passager à l'avant qui sont mort d'un véhicule
   avec le pourcentage qu'il représente par rapport au nombre total de mort
- Puis le programme s'arrêtera 

