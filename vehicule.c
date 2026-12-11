#include <stdio.h>
#include <stdlib.h>
#include "utile.h"
#include "victime.h"

//declaration de la structure pour la liste chainé de structure vehicule
  typedef struct _Chainon_vehicule{  // 2*8 + 4 + 1= 21 octets
  	struct _Chainon_vehicule* p_suivant;
  	
  	//donnée du vehicule
  	_chainon_victime* victimes;
  	int vehicule_id;
  	char purpose;
  	
  }_chainon_vehicule;


int verif_param_vehicule(int vehicule_id ,char purpose){
	int e = 0;
	//compte le nombre d'erreur
	//e += !(purpose==0||purpose==1||purpose==2||purpose==3||purpose==4||purpose==5||purpose>=6);
	e += !(purpose >= 0);
	// on suppose que vehicule_id < 0 est autorisé donc pas besoin de le vérifier
	
	//renvoie 1 si il y a aucun erreur sinon 0 (= !e)
	return !e;
}

_chainon_vehicule* cree_chainon_vehicule(int vehicule_id ,char purpose){
	//veification des valeur d'initialisation du vehicule
	if(!verif_param_vehicule(vehicule_id ,purpose)){
		printf("erreur l'un des parramètres dans _chainon_vehicule* cree_chainon_vehicule(...) a une mauvaise valeur\n");
		printf("vehicule_id:%d purpose:%d\n",vehicule_id ,purpose);
		exit(0);	
	}
	
    //allocation
    _chainon_vehicule* p_new = NULL;
    p_new = malloc(sizeof(_chainon_vehicule));
    exit_if_null(p_new);    
   
    //initialisation
    p_new->p_suivant = NULL;
    p_new->victimes = NULL;
    p_new->vehicule_id = vehicule_id;
    p_new->purpose = purpose;
   
    return p_new;
}

_chainon_vehicule* ajout_victime_a_vehicule(_chainon_vehicule* vehicule, _chainon_victime* victime){
	//verifi si 'vehicule' et 'victime' est bien défini
	if(!vehicule){
		printf("erreur le pointeur 'vehicule' dans _vehicule* ajout_victime_a_vehicule(...) est nul\n");
		exit(0);
	}
	else if(!victime){
		printf("erreur le pointeur 'victime' dans _accident* ajout_victime_a_vehicule(...) est nul\n");
		exit(0);
	}
	
	//ajoute la victime à la liste de victime du vehicule
	vehicule->victimes = ajout_liste_victime(vehicule->victimes ,victime);
	return vehicule;
}

_chainon_vehicule* ajout_liste_vehicule(_chainon_vehicule* vehicules ,_chainon_vehicule* vehicule){//ajout un chainon victime au debut de la liste victime
	if(!vehicule){
		printf("erreur le pointeur 'victime' dans _chainon_victime* ajout_liste_victime(...) est nul\n");
		exit(0);
	}
    vehicule->p_suivant = vehicules;
    return vehicule;
}

_chainon_vehicule* rechercher_vehicule_dans_liste(_chainon_vehicule* vehicules ,int vehicule_id){
	if(!vehicules){
		//printf("erreur le pointeur 'vehicules' dans _vehicule* rechercher_vehicule_dans_liste(...) est nul\n");
		//exit(0);
		return NULL;
	}
	_chainon_vehicule* p = vehicules;
	while(p){
	
		//si on a trouvé le vehicule recherché 
		if(p->vehicule_id == vehicule_id){
			return p;
		}

		p = p->p_suivant;
	}
	//si le vehicule recherché n'est pas présent
	return NULL;
}

_chainon_vehicule* enleve_liste_vehicule(_chainon_vehicule* vehicules){
    if(!vehicules){
        return vehicules;    
    }

 	//free les victiùmes du 1er chainon vehicule
	while(vehicules->victimes){
    	vehicules->victimes = enleve_liste_victime(vehicules->victimes);
    }
        
    //free le 1er chainon vehicule et renvoie le chainon vehicule suivant
    _chainon_vehicule* p = vehicules;
    vehicules = vehicules->p_suivant;
    free(p);
    return vehicules;
}
