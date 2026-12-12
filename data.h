#ifndef DATA_H 
  #define DATA_H 
  
  #include <stdio.h>
  #include <stdlib.h>
  #include <string.h>
  #include "avl.h"

  _AVL_accident* RecevoirInfoAccidentDuFicier(const char* file_name);
  _AVL_accident* creeRandomData(int nb_accident ,int nb_vehicule ,int nb_victime);

#endif
