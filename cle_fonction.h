#ifndef CLE_FONCTION_H 
  #define CLE_FONCTION_H 

  #include <stdio.h>
  #include <stdlib.h>
  #include "utile.h"
  #define  anne_len 4 

  int trouve_char_len(char* c);
  int trouve_id_collision_len(char* cle);
  int compare_cle(char* cle_A ,char* cle_B);
  char* cree_cle(char* annee ,char* collision_id);
  char* rand_char_generator(int len);

#endif
