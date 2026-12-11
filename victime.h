#ifndef VICTIME_H 
  #define VICTIME_H 

  #include <stdio.h>
  #include <stdlib.h>
  #include "utile.h"

  //declaration de la structure pour la liste chainé de structure victime
  typedef struct _Chainon_victime{ // 8 + 5*1 = 13 octets
    struct _Chainon_victime* p_suivant;
    //donnée de la victime
    char type ;
    char genre ;
    char location ;
    char gravite;		
      
    char age; //[0,255] ans , assez de place pour stocker l'age d'une personne dont l'age est entre [0,100] 
      
  }_chainon_victime;

  int verif_param_victime(char type ,char genre ,int age ,char gravite ,char location);
  _chainon_victime* cree_chainon_victime(char type ,char genre ,int age ,char gravite ,char location);
  _chainon_victime* ajout_liste_victime(_chainon_victime* victimes ,_chainon_victime* victime);
  _chainon_victime* enleve_liste_victime(_chainon_victime* victimes);

#endif
