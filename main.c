#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "year_data.h"
#include "age_data.h"
#include "data.h"
#include "CRASH_DATA.h"
#include "PLACE_DU_MORT.h"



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
		_chainon_age* ages=age_charger_fichier(argv[2]);
		age_menu(ages);
		ages=age_liberer(ages);
	}
	else if(strcmp(argv[1], "CRASH_DATA") == 0){
		_AVL_accident* data_AVL = NULL;
		data_AVL = RecevoirInfoAccidentDuFicier(argv[2]);						/*Lancement de Crash Data si on detecte le mode dans le terminal*/
		print_AVL_accident_interfixe(data_AVL);
		fonction_CRASH_DATA(data_AVL);
	}
	else if(strcmp(argv[1], "PLACE_DU_MORT") == 0){
    	_AVL_accident* data_AVL = NULL;
		data_AVL = RecevoirInfoAccidentDuFicier(argv[2]);	
    	fonction_PLACE_DU_MORT(data_AVL); 
	}
	else{
		printf("Erreur de frappe du mode");
	}
	return 0;
}
