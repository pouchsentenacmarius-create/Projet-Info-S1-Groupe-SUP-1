#include "crash_data.h"

//----------- fonctions pour la partie mode CRASH_DATA
/*mode CRASH_DATA*/void fonction_CRASH_DATA( _AVL_accident* data_AVL){
	if(!data_AVL){
		printf("il y a aucun donnée dans data_AVL pour void fonction_CRASH_DATA(..)\n");
		exit(0);
 	}
 	
 	while(1){
 	
     	char temp_year[5];
     	char* temp_collision_id = NULL;
     	char* cle = NULL;
     	
     	int e = 0;
     	
     	while(!e){
     		printf("Veuillez entrez l'année de l'accident (Entrer 0 en tant qu'année pour quitter le mode)\n");
     		
     		e = scanf(" %4s",temp_year);
     		//printf("e==%d ,temp_year==%s\n",e,temp_year);
     		if(!e){
     			flush_scanf();
     			printf("erreur ,veuillez recommencez\n");
     		}
     	}
		
		if(atoi(temp_year) == 0){//quitter le mode si l'année est 0
			return;	
		}
		
     	temp_year[4] = '\0';
     	flush_scanf();
     	e = 0;
     	while(!e){
     		printf("Veuillez entrez l'id de l'accident\n");
     		
     		e = scanf(" %ms",&temp_collision_id);
     		if(!e){
     			flush_scanf();
     			printf("erreur ,veuillez recommencez\n");
     		}
     	}

        //flush_scanf();
        
    	cle = cree_cle(temp_year ,temp_collision_id);
    	printf("\ncle : %s\n\n\n",cle);
    	
     	_AVL_accident* accident_recherher = rechercher_accident_dans_AVL(data_AVL ,cle);
     	
     	if(!accident_recherher){
     		printf("aucun accident coorespondant a été trouvé pour la clé:%s\n",cle);
     	}
     	else{
     		print_noeud_AVL_accident(accident_recherher);
     	}
 	
 	}
}
