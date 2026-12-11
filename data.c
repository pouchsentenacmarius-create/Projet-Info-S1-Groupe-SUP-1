#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "AVL.h"


//fonction pour récupérer les informations des accidents d'un fichier vers un AVL acident
_AVL_accident* RecevoirInfoAccidentDuFicier(const char* file_name){

    _AVL_accident* data_AVL = NULL;
/*
    char temp_year[10];
    char temp_collision_id[30];
    char temp_birth_year[10];
*/
	//avec allocation dynamique à la suite du code
	char* temp_year = NULL;
    char* temp_collision_id = NULL;
    char* temp_birth_year = NULL;
    //--------------
    
    int temp_location;
    int temp_user_type;
    int temp_severity;
    int temp_gender;
    int temp_age = 0;
    
    int temp_purpose;
	int temp_vehicul_id;


    _AVL_accident* temp_AVL_accident = NULL;
    _chainon_vehicule* temp_vehicule = NULL;
    _chainon_victime* temp_victime = NULL;
    
    FILE* f = fopen(file_name, "r");

    if(f == NULL){
        perror("Erreur ouverture fichier");
        return NULL;
    }

    // Ignorer la première ligne
    char header[256];

    if(fgets(header, sizeof(header), f) == NULL){
        fclose(f);
        return NULL;
    }

    int e;

    while(1){
    
    	temp_year = NULL;
    	temp_collision_id = NULL;
   		temp_birth_year = NULL;
	
        e = fscanf(f,
            " %m[^;];%m[^;];%d;%d;%d;%d;%d;%m[^;];%d",  //%m est comme %s mais avec le malloc qui est inclue
            &temp_year,	//char**
            &temp_collision_id, //char**
            &temp_vehicul_id, //int*
            &temp_location, //int*
            &temp_user_type, //int*
            &temp_severity, //int*
            &temp_gender, //int*
            &temp_birth_year, //char**
            &temp_purpose //int*
        );
	/*
		printf("<e==%d> %s;%s;%d;%d;%d;%d;%d;%s;%d\n",e
    	,temp_year
    	,temp_collision_id
    	,temp_vehicul_id
    	,temp_location
    	,temp_user_type
    	,temp_severity
    	,temp_gender
    	,temp_birth_year
    	,temp_purpose
    	);
    	
    	*/
        // Vérification de la lecture
        if(e == EOF){
            break;
        }

        if(e != 9){
            printf("Erreur de lecture d'une ligne : %d champs lus\n", e);
            break;
        }
       
        
        // Recherche de l'accident dans l'AVL
        temp_AVL_accident = rechercher_accident_dans_AVL(data_AVL,cree_cle(temp_year, temp_collision_id));
        if(!temp_AVL_accident){
        	//cree l'AVL accident
        	temp_AVL_accident = cree_AVL_accident( cree_cle(temp_year, temp_collision_id)  );
        	data_AVL = insert_AVL(data_AVL, temp_AVL_accident);
        }
        
        // Recherche du véhicule
        temp_vehicule = rechercher_vehicule_dans_liste(temp_AVL_accident->vehicules ,(char)temp_vehicul_id);

        if(!temp_vehicule){
            // Création du chainon véhicule
            temp_vehicule = cree_chainon_vehicule(temp_vehicul_id, temp_purpose);
            temp_AVL_accident = ajout_vehicule_a_accident(temp_AVL_accident ,temp_vehicule);
        }
        temp_age = atoi(temp_year) - atoi(temp_birth_year);
        // Création du chainon victime
        temp_victime = cree_chainon_victime((char)temp_user_type ,(char)temp_gender ,temp_age ,(char)temp_severity ,(char)temp_location);
        //printf("	vehicule(%p) victime(%d)\n",temp_vehicule,temp_victime);
        temp_vehicule = ajout_victime_a_vehicule(temp_vehicule ,temp_victime);
        free(temp_year);
        free(temp_collision_id);
        free(temp_birth_year);
    }
	
    fclose(f);

    return data_AVL;
}

_AVL_accident* creeRandomData(int nb_accident ,int nb_vehicule ,int nb_victime){
    /*
    nb_accident accident dans l'AVL accident
    nb_vehicule vehicule par noeud
    nb_victime victime par noeud
    */
    //verification des paramètre
    
    if(nb_accident < 0 ||  nb_vehicule < 0 || nb_victime < 0){
        printf("erreur il y a au moins une des paramètres de _AVL_accident* creeRandomData(...) est négatif \n");
		exit(0);
    }
    else if(nb_accident == 0 && (nb_vehicule || nb_victime) ){
        printf("erreur pas d'accident pour mettre des vehicules/victimes car nb_accident est nul dans _AVL_accident* creeRandomData(...)\n");
		exit(0);
    }
    else if(nb_vehicule == 0 && nb_victime ){
        printf("erreur pas de vehicule pour mettre des victimes car nb_vehicule est nul dans _AVL_accident* creeRandomData(...)\n");
		exit(0);
    }
    
    int location_victime_cas = -1;
	_AVL_accident* accident = NULL;
	_AVL_accident* a = NULL;
	//creation des accident
	for(int i=0;i<nb_accident;i++){
		accident = cree_AVL_accident(rand_char_generator(10));
		
		//creation des vehicules
		for(int i=0;i<nb_vehicule;i++){
			accident = ajout_vehicule_a_accident(accident ,cree_chainon_vehicule(i,randint(1,6)));
		}
		
		//creation des victimes
		for(int i=0;i<nb_victime;i++){
		    //pour la localistaion du victime
    		location_victime_cas = randint(1,5);
    		switch(location_victime_cas){
    		    default:
    		        break;
    		    case(3):
    		        location_victime_cas = 4 ;//locat_passager_arriere;
    		        break;
    		    case(4):
    		        location_victime_cas = 10 ;//locat_pieton;
    		        break;
    		    case(5):
    		        location_victime_cas = 11 ;//locat_autre;
    		        break;
    		}
			accident = ajout_victime_a_accident(accident ,randint(0,nb_vehicule-1) ,cree_chainon_victime(randint(1,3) ,randint(1,3) ,randint(0,100) ,randint(0,4) ,location_victime_cas));
		}
		
        //insertion de l'accident dans l'AVL accident
		a = insert_AVL(a ,accident);
	}

	return a;
	

}
