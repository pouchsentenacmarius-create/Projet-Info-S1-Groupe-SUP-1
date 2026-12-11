#ifndef YEAR_DATA_H
	#define YEAR_DATA_H

	//Bibliothèques
	#include <stdlib.h>
	#include <stdio.h>

	//Constantes de YEAR DATA
	#define LONG 20
	#define LARG 6

	//Structure des ABR
	typedef struct abr{
		unsigned int id;
		struct abr* fg;
		struct abr* fd;
	}ABR;


	//Fonction d'execution de YEAR DATA
	int exec_YEAR_DATA(char* nom_fichier);

#endif
