#ifndef AVL_H 
  #define AVL_H 

  #include <stdio.h>
  #include <stdlib.h>
  #include "accident.h"
  #include "cle_fonction.h"

  int	AVL_est_feuille(_AVL_accident* a);
  int	AVL_a_fils_gauche(_AVL_accident* a);
  int	AVL_a_fils_droit(_AVL_accident* a);
  _AVL_accident* AVL_rotation_droite(_AVL_accident* a);
  _AVL_accident* AVL_rotation_gauche(_AVL_accident* a);
  _AVL_accident* AVL_double_rotation_droite(_AVL_accident* a);
  _AVL_accident* equilibrer_AVL(_AVL_accident* a);
  _AVL_accident* insert_AVL_rec(_AVL_accident* a ,_AVL_accident* accident ,int* h);
  _AVL_accident* insert_AVL(_AVL_accident* a ,_AVL_accident* accident);
  _AVL_accident* rechercher_accident_dans_AVL(_AVL_accident* a ,char* cle);
  _AVL_accident* free_AVL(_AVL_accident* a);
#endif
  
