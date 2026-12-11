#include <stdio.h>
#include <stdlib.h>
#include "vehicule.h"
#include "utile.h"

#define  anne_len 4 

//declaration de la structure AVL pour les accidents
typedef struct _AVL_Accident{ // 4*8 + 1 = 33 octets
  struct _AVL_Accident* fg;
  struct _AVL_Accident* fd;
  	
  //donnée de l'accident
  _chainon_vehicule* vehicules;
  char* cle;
  	
  char eq; // l'equilibre
}_AVL_accident;

//----------- fonctions pour la partie accident

_AVL_accident* cree_AVL_accident(char* cle){
	if(!cle){
		printf("erreur le pointeur 'cle' dans _accident* cree_accident(...) est nul\n");
		exit(0);
	}
	
	//allocation
	_AVL_accident* p_new = NULL;
    p_new = malloc(sizeof(_AVL_accident));
    exit_if_null(p_new);
    
    //initialisation
    p_new->fg = NULL;
    p_new->fd = NULL;
    p_new->cle = cle;
    p_new->vehicules = NULL;
	p_new->eq = 0;
	
    return p_new;
}

_AVL_accident* ajout_vehicule_a_accident(_AVL_accident* accident ,_chainon_vehicule* vehicule){
	//verifi si 'accident' et 'vehicule' est bien défini
	if(!accident){
		printf("erreur le pointeur 'accident' dans _accident* ajout_vehicule_a_accident(...) est nul\n");
		exit(0);
	}
	else if(!vehicule){
		printf("erreur le pointeur 'vehicule' dans _accident* ajout_vehicule_a_accident(...) est nul\n");
		exit(0);
	}
	
	//ajoute le vehicule à la liste des vehicules de accident
	accident->vehicules = ajout_liste_vehicule(accident->vehicules ,vehicule);
	return accident;
}

_AVL_accident* ajout_victime_a_accident(_AVL_accident* accident ,int vehicule_id ,_chainon_victime* victime){
	//verifi si 'accident' et 'victime' est bien défini
	if(!accident){
		printf("erreur le pointeur 'accident' dans _accident* ajout_victime_a_accident(...) est nul\n");
		exit(0);
	}
	else if(!victime){
		printf("erreur le pointeur 'victime' dans _accident* ajout_victime_a_accident(...) est nul\n");
		exit(0);
	}
	
	_chainon_vehicule* p_vehicule = rechercher_vehicule_dans_liste(accident->vehicules ,vehicule_id);
	if(p_vehicule)/*verifi si le vehicule recherché est présent dans la liste des vehicules de l'accident*/{
		//printf("%p \n",p_vehicule);
		p_vehicule->victimes = ajout_liste_victime(p_vehicule->victimes ,victime);
	}
	else{
		printf("erreur le vehicule recherché est présent dans la liste des vehicules de l'accident dans _accident* ajout_victime_a_accident(...)\n");
		exit(0);
	}	
	return accident;
}










