#include <stdio.h>
#include <stdlib.h>
#include "AVL.h"

//----------- fonctions pour la partie affichage d'information sur la partie victime ,vehicule ,accident ,AVL
//----pour changer la couleur des lettres dans le terminal
void couleur(unsigned char r, unsigned char g, unsigned char b){    //r ,g ,b apartient à l'intervalle [0,255]
	printf("\x1B[38;2;%d;%d;%dm", r, g, b);// r:red g:green b:blue
}
void reset_couleur(){// revenir a la couleur par defaut
	printf("\x1B[0m");                                            
}
//----
void print_victime_liste(_chainon_victime* victimes){
	if(!victimes){
		couleur(173,125,125);
		printf("             |victime : <empty>\n");
		printf("             |________\n");
		reset_couleur();
		return ;
	}
	

	_chainon_victime* p = victimes;
	couleur(227,181,181);
	do{
		printf("                  ||\n");
		printf("                  ||\n");
		printf("                  \\/\n");

		printf("             |victime (%p):\n",p);
		printf("             |       type    :%d\n",p->type);
		printf("             |       genre   :%d\n",p->genre);
		printf("             |       location:%d\n",p->location);
		printf("             |       age     :%d ans\n",p->age);
		printf("             |_______gravite :%d\n",p->gravite);
		p = p->p_suivant;
	}while(p);
	reset_couleur();
}

void print_vehicule_liste(_chainon_vehicule* vehicules){
	if(!vehicules){
		couleur(177,201,224);
		printf("      |vehicule : NULL\n");
		printf("      |_________\n");
		reset_couleur();
		return ;
	}

	_chainon_vehicule* p = vehicules;
	
	do{
		couleur(128,155,181);
		printf("          ||\n");
		printf("          ||\n");
		printf("          \\/\n");

		printf("       |vehicule (%p):\n",p);
		printf("       |       id      :%d\n",p->vehicule_id);
		printf("       |       purpose :%d\n",p->purpose);
		printf("       |_______victimes:\n");
		print_victime_liste(p->victimes);
		p = p->p_suivant;
	}while(p);
	reset_couleur();
}
void print_noeud_AVL_accident(_AVL_accident* a){
	if(!a){
		couleur(121,161,107);
		printf("|noeud_AVL : NULL\n");
		reset_couleur();
		return ;
	}
	
	couleur(185,209,176);
	printf("|noeud_AVL(%p):\n",a);
	printf("|     cle:%s\n",a->cle);
	printf("|     eq:%d\n",a->eq);
	printf("|     fg: %p			|_fd: %p\n",a->fg,a->fd);
	printf("|_____vehicules:\n");
	
	print_vehicule_liste(a->vehicules);
	reset_couleur();
}

void print_AVL_accident_suffixe(_AVL_accident* a){
		if(AVL_a_fils_gauche(a)){
			print_AVL_accident_suffixe(a->fg);	
		}
		if(AVL_a_fils_droit(a)){
			print_AVL_accident_suffixe(a->fd);
		}
		print_noeud_AVL_accident(a);	
		printf("\n");
}

void print_AVL_accident_prefixe(_AVL_accident* a){
		print_noeud_AVL_accident(a);	
		printf("\n");
		if(AVL_a_fils_gauche(a)){
			print_AVL_accident_prefixe(a->fg);
		}
		if(AVL_a_fils_droit(a)){
			print_AVL_accident_prefixe(a->fd);	
		}
}

void print_AVL_accident_interfixe(_AVL_accident* a){
		if(AVL_a_fils_gauche(a)){
			print_AVL_accident_interfixe(a->fg);	
		}
		print_noeud_AVL_accident(a);	
		printf("\n");
		if(AVL_a_fils_droit(a)){
			print_AVL_accident_interfixe(a->fd);
		}
}
