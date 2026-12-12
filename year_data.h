#ifndef YEAR_DATA_H
	#define YEAR_DATA_H

	//Bibliothèques
	#include <stdlib.h>
	#include <stdio.h>

	//Constantes de YEAR DATA
	#define LONG 20
	#define LARG 6

	// Structure d'arbre AVL pour stocker les identifiants d'accidents
	typedef struct avl_id {
	    unsigned int id;
	    int eq;
	    struct avl_id* fg;
	    struct avl_id* fd;
	} AVL_ID;


	//Fonction d'execution de YEAR DATA
	int exec_YEAR_DATA(char* nom_fichier);

#endif
