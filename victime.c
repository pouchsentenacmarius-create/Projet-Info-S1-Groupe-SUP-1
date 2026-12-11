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

//----------- fonction pour la partie victime
int verif_param_victime(char type ,char genre ,int age ,char gravite ,char location){
	int e = 0;
	//compte le nombre d'erreur
	//e += !(type==1||type==2||type==3);
	//e += !(genre==1||genre==2||genre==3);
	//e += !(gravite==1||gravite==2||gravite==3||gravite==4);
	//e += !(location==1||location==2||location==3||location==4||location==10||location==11); avec les autre pour autre donc tout valeur est correct
	e += !(age >= 0);
	//renvoie 1 si il y a aucun erreur sinon 0 (= !e)
	return !e;
}

_chainon_victime* cree_chainon_victime(char type ,char genre ,int age ,char gravite ,char location){
	//veification des valeur d'initialisation du victime
	if(!verif_param_victime(type ,genre ,age ,gravite ,location)){
		printf("erreur l'un des parramètres dans _chainon_victime* cree_chainon_victime(...) a une mauvaise valeur\n");
		printf("type:%d genre:%d age:%d gravite:%d location:%d\n",type ,genre ,age ,gravite ,location);
		exit(0);	
	}
	
    //allocation
    _chainon_victime* p_new = NULL;
    p_new = malloc(sizeof(_chainon_victime));
    exit_if_null(p_new);    
   
    //initialisation
    p_new->p_suivant = NULL;
    p_new->type = type;
    p_new->genre = genre;
    p_new->age = age;
    p_new->gravite = gravite;
    p_new->location = location;
   
    return p_new;
}

_chainon_victime* ajout_liste_victime(_chainon_victime* victimes ,_chainon_victime* victime){//ajout un chainon victime au debut de la liste victime
	if(!victime){
		printf("erreur le pointeur 'victime' dans _chainon_victime* ajout_liste_victime(...) est nul\n");
		exit(0);
	}
    victime->p_suivant = victimes;
    return victime;
}

_chainon_victime* enleve_liste_victime(_chainon_victime* victimes){
    if(!victimes){
        return victimes;    
    }
    
    //free le 1er chainon victime et renvoie le chainon victime suivant
    _chainon_victime* p = victimes;
    victimes = victimes->p_suivant;
    free(p);
    return victimes;
}














