#include <stdio.h>
#include <stdlib.h>
#include "accident.h"
#include "cle_fonction.h"

int	AVL_est_feuille(_AVL_accident* a){
	if(!a){
		return 0;
	}
	return !(a->fg || a->fd);
}

int	AVL_a_fils_gauche(_AVL_accident* a){
	if(!a){
		return 0;
	}
	return a->fg != NULL;
}

int	AVL_a_fils_droit(_AVL_accident* a){
	if(!a){
		return 0;
	}
	return a->fd != NULL;
}

_AVL_accident* AVL_rotation_droite(_AVL_accident* a){
	if(!AVL_a_fils_gauche(a)){
		return a;
	}
	_AVL_accident* p = a->fg;
	a->fg = p->fd;
	p->fd = a;
	
	//mise à jour de l'equilibre
	int eq_a = a->eq;
	int eq_p = p->eq;
	a->eq = eq_a - min(eq_p ,0) + 1;
	p->eq = max(max(eq_a+2 ,eq_a+eq_p+2) ,eq_p+1);
	
	return p;
}

_AVL_accident* AVL_rotation_gauche(_AVL_accident* a){
	if(!AVL_a_fils_droit(a)){
		return a;
	}
	_AVL_accident* p = a->fd;
	a->fd = p->fg;
	p->fg = a;
	
	//mise à jour de l'equilibre
	int eq_a = a->eq;
	int eq_p = p->eq;
	a->eq = eq_a - max(eq_p ,0) - 1;
	p->eq = min(min(eq_a-2 ,eq_a+eq_p-2) ,eq_p-1);
	
	return p;
}

_AVL_accident* AVL_double_rotation_gauche(_AVL_accident* a){
	if(!AVL_a_fils_droit(a)){
		return a;
	}
	a->fd = AVL_rotation_droite(a->fd);
	a = AVL_rotation_gauche(a);
	return a;
}

_AVL_accident* AVL_double_rotation_droite(_AVL_accident* a){
	if(!AVL_a_fils_gauche(a)){
		return a;
	}
	a->fg = AVL_rotation_gauche(a->fg);
	a = AVL_rotation_droite(a);
	return a;
}

_AVL_accident* equilibrer_AVL(_AVL_accident* a){
	if(!a){
		return a;
	}
	//printf("		cle : %s			eq: %d\n",a->accident->cle ,a->eq);
	if(a->eq <= -2){
		if(a->fg->eq <= 0){
			//printf("			|	rd\n");
			a = AVL_rotation_droite(a);
		}
		else{
			//printf("			|	2rd\n");
			a = AVL_double_rotation_droite(a);
		}
	}
	else if(a->eq >= 2){
		if(a->fd->eq >= 0){
			//printf("			|	rg\n");
			a = AVL_rotation_gauche(a);
		}
		else{
			//printf("			|	2rg\n");
			a = AVL_double_rotation_gauche(a);
		}
	}
	return a;

}

_AVL_accident* insert_AVL_rec(_AVL_accident* a ,_AVL_accident* accident ,int* h){
	if(!a){
	    *h = 1;
		return accident;
	}
	//printf("<%d>\n",compare_cle(a->accident->cle ,accident->cle ));
	switch(compare_cle(accident->cle ,a->cle )){
		default:
			*h = 0;
			return a;
			
		case -1://insert à gauche
			a->fg = insert_AVL_rec(a->fg ,accident ,h);
			*h *= -1;
			break;
			
		case 1://insert à droite
			a->fd = insert_AVL_rec(a->fd ,accident ,h);
			*h *= 1;
			break;
	}
	if((*h)){
		a->eq += *h;
		a = equilibrer_AVL(a);
		*h = a->eq != 0;
	}
	return a;
}

_AVL_accident* insert_AVL(_AVL_accident* a ,_AVL_accident* accident){
	int h = 1;
	//printf("    || <%s> <%p>\n",accident->cle ,accident->cle);
	return insert_AVL_rec(a ,accident ,&h);
}

_AVL_accident* rechercher_accident_dans_AVL(_AVL_accident* a ,char* cle){
    if(!a){
        return NULL;    
    }
    int nb = compare_cle(cle ,a->cle);
    //printf(" %d     <%s> <%s> ",nb ,cle ,a->accident->cle);
    switch(nb){
        case -1: //recherche à gauche
            //printf("g\n");
            return rechercher_accident_dans_AVL(a->fg ,cle);
        case 1: // recherche à droite
            //printf("d\n");
            return rechercher_accident_dans_AVL(a->fd ,cle);
        default: // l'AVL de l'accident recherché est trouvé
            //printf("");
            return a;
    }
}

_AVL_accident* free_AVL(_AVL_accident* a){
    if(!a){
        return a;
    }
    
    //pour free l'AVL on fait un parcour suffixe (gauche -> droite -> racine)
    
    //free la partie gauche
    a->fg = free_AVL(a->fg);
    
    //free la partie droite
    a->fd = free_AVL(a->fd);
    
    //free les vehicules de l'accident
    while(a->vehicules){
        a->vehicules = enleve_liste_vehicule(a->vehicules);
    }
    return NULL;
    
}
