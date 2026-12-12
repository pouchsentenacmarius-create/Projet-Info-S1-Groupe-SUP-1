#ifndef PLACE_DU_MORT_H
  #define PLACE_DU_MORT_H 

  #include <stdio.h>
  #include <stdlib.h>
  #include "avl.h"

  void victimes_compter_copilote_mort(_chainon_victime* victimes ,int* nb_mort_total ,int* nb_copilote_mort);
  void vehicules_compter_copilote_mort(_chainon_vehicule* vehicules ,int* nb_mort_total ,int* nb_copilote_mort);
  void AVL_compter_copilote_mort(_AVL_accident* a ,int* nb_mort_total ,int* nb_copilote_mort);
  void fonction_PLACE_DU_MORT( _AVL_accident* data_AVL);

#endif
