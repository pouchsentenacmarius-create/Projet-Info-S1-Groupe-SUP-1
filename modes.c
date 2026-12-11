#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "year_data.h"



int main(int argc, char *argv[]){
	if( argc<3){
		printf("Erreur, pas assez d'arguments");					/*Si on a pas les arguments nécessaires on arrête le progamme*/
		exit(1);
	}
	else if(argc>3){
		printf("Erreur, trop d'arguments");
		exit(1);
	}
	if(strcmp(argv[1], "YEAR_DATA") == 0){ 
		exec_YEAR_DATA(argv[2]);									/*Lancement de Year Data si on detecte le mode dans le terminal*/
	}
	else if(strcmp(argv[1], "AGE_DATA") == 0){
		printf("Age\n");
	}
	else if(strcmp(argv[1], "CRASH_DATA") == 0){
		_AVL_accident* data_AVL = NULL;
		data_AVL = getDataFromFile(argv[2]);						/*Lancement de Crash Data si on detecte le mode dans le terminal*/
		fonction_CRASH_DATA(data_AVL);
	}
	else if(strcmp(argv[1], "PLACE_DU_MORT") == 0){
		printf("PDM\n");
	}
	else{
		printf("Erreur de frappe du mode");
	}
	return 0;
}
