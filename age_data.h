#ifndef AGE_DATA_H 
  #define AGE_DATA_H 

  #define TAILLE_LIGNE 256
  #define AGE_MAX 120          // age maximal accepte
  #define LARGEUR_BARRE 30
  #define MODE_TYPE 1
  #define MODE_GENRE 2
  
  #include <string.h>
  #include <stdio.h>
  #include <stdlib.h>


  // liste chainee triee des ages
  typedef struct _Chainon_age{
    struct _Chainon_age* p_suivant;
  	int nb[3][3];  // nb[type][genre] : type 0=conducteur 1=passager 2=pieton ; genre 0=M 1=F 2=autre
  	int age;
  }_chainon_age;

  _chainon_age* age_inserer(_chainon_age* tete, int age, _chainon_age** trouve);
  _chainon_age* age_charger_fichier(char* nom_fichier);
  _chainon_age* age_liberer(_chainon_age* ages);
  void age_cumuler(_chainon_age* tete, int agmin, int agmax, int mode, int filtre_type, int filtre_genre, long outtt[3]);
  void repeter(char c, int n);
  int longueur_barre(long v, long vmax);
  void age_afficher(_chainon_age* tete, int mode, int filtre_type, int filtre_genre, int pas);
  int lire_entier(char* invite, int min, int max);
  void age_menu(_chainon_age* ages);

#endif
  
