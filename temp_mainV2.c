#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define  anne_len 4 
#define file_name_max_len 100


//les structures sont défini avec le contraint de >>>>> minimiser <<<<< leur espace dans la mémoire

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

//declaration de la structure pour la liste chainé de structure vehicule

typedef struct _Chainon_vehicule{  // 2*8 + 4 + 1= 21 octets
	struct _Chainon_vehicule* p_suivant;
	
	//donnée du vehicule
	_chainon_victime* victimes;
	int vehicule_id;
	char purpose;
	
}_chainon_vehicule;


//declaration de la structure AVL pour les accidents
typedef struct _AVL_Accident{ // 4*8 + 1 = 33 octets
	struct _AVL_Accident* fg;
	struct _AVL_Accident* fd;
	
	//donnée de l'accident
	_chainon_vehicule* vehicules;
	char* cle;
	
	char eq; // l'equilibre
}_AVL_accident;


//----------- fonction utile

void exit_if_null(void* p){if(!p){printf("got null pointer\n");exit(0);}}//utile après les allocations de memoire
int abs(int a){if(a<0)return -a; return a;}
int randint(int a,int b){if(b<=a)return a; return rand()%(b-a+1)+a;}

int max(int a ,int b){if(a>b){return a;}return b;}
int min(int a ,int b){if(a<b){return a;}return b;}

void flush_scanf()/*ne fonctionne pas ?*/{ 
	char c ;
	do{}while(!scanf("%c",&c));
}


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

//----------- fonctions pour la partie vehicule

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

//----------- fonctions pour la partie accident

_AVL_accident* cree_AVL_accident(char* cle){
	if(!cle){
		printf("erreur le pointeur 'cle' dans _accident* cree_accident(...) est nul\n");
		exit(0);
	}
	
	//allocation
	_AVL_accident* p_new = NULL;
    p_new = malloc(sizeof(_AVL_accident));
    exit_if_null(p_new);
    
    //initialisation
    p_new->fg = NULL;
    p_new->fd = NULL;
    p_new->cle = cle;
    p_new->vehicules = NULL;
	p_new->eq = 0;
	
    return p_new;
}

_AVL_accident* ajout_vehicule_a_accident(_AVL_accident* accident ,_chainon_vehicule* vehicule){
	//verifi si 'accident' et 'vehicule' est bien défini
	if(!accident){
		printf("erreur le pointeur 'accident' dans _accident* ajout_vehicule_a_accident(...) est nul\n");
		exit(0);
	}
	else if(!vehicule){
		printf("erreur le pointeur 'vehicule' dans _accident* ajout_vehicule_a_accident(...) est nul\n");
		exit(0);
	}
	
	//ajoute le vehicule à la liste des vehicules de accident
	accident->vehicules = ajout_liste_vehicule(accident->vehicules ,vehicule);
	return accident;
}

_AVL_accident* ajout_victime_a_accident(_AVL_accident* accident ,int vehicule_id ,_chainon_victime* victime){
	//verifi si 'accident' et 'victime' est bien défini
	if(!accident){
		printf("erreur le pointeur 'accident' dans _accident* ajout_victime_a_accident(...) est nul\n");
		exit(0);
	}
	else if(!victime){
		printf("erreur le pointeur 'victime' dans _accident* ajout_victime_a_accident(...) est nul\n");
		exit(0);
	}
	
	_chainon_vehicule* p_vehicule = rechercher_vehicule_dans_liste(accident->vehicules ,vehicule_id);
	if(p_vehicule)/*verifi si le vehicule recherché est présent dans la liste des vehicules de l'accident*/{
		//printf("%p \n",p_vehicule);
		p_vehicule->victimes = ajout_liste_victime(p_vehicule->victimes ,victime);
	}
	else{
		printf("erreur le vehicule recherché est présent dans la liste des vehicules de l'accident dans _accident* ajout_victime_a_accident(...)\n");
		exit(0);
	}	
	return accident;
}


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

//--fonctions sur la partie cle de l'AVL

int get_char_len(char* c){
	int len = 0;
	while(*c != '\0'){
		len++;
		c++;
	}
	return len;
}

int get_id_collision_len(char* cle){
	return get_char_len(cle + anne_len);
}

int compare_cle(char* cle_A ,char* cle_B)/*return: 1:(A>B) 0:(A==B) -1:(A<B)*/{ 		//"2005--------------------------------\0"
	int len_A = get_id_collision_len(cle_A);
	int len_B = get_id_collision_len(cle_B);
	if(!(len_A && len_B)){
		
		printf("erreur de longueur de id_collision dans int compare_cle(...)\n");
		printf("!(%d && %d)\n",len_A ,len_B);
		exit(0);
	}
	
	//conmparé les années
	for(int i=0;i<anne_len;i++){
		if(cle_A[i] < cle_B[i]){
			return -1;
		}
		else if(cle_A[i] > cle_B[i]){
			return 1;
		}
	}
	//printf("");
	//conmparé les id_collision
	int taille_diff =  max(len_A ,len_B) - min(len_A ,len_B);
	
	if(len_A > len_B){
		for(int i=0;i<taille_diff;i++){
			//printf("%d<%c>",cle_A[i] != '0',cle_A[i]);
			if(cle_A[i+anne_len] != '0'){
				//printf("\n");
				//printf("a1\n");
				return 1;
			}
		};
	}
	else if(len_A < len_B){
		for(int i=0;i<taille_diff;i++){
			if(cle_B[i+anne_len] != '0'){
				//printf("b1\n");
				return -1;
			}
		}
	}
	char* pA = cle_A;
	char* pB = cle_B; 
	if(len_A > len_B){
		pA += taille_diff;
	}
	else if(len_A < len_B){
		pB += taille_diff;
	}
	
	int taille_min = min(len_A ,len_B);
	for(int i=anne_len;i<taille_min+anne_len;i++){
		if(pA[i] > pB[i]){
			return 1;
		}
		else if(pA[i] < pB[i]){
			return -1;
		}	
	}
	return 0;
	
}

char* cree_cle(char* annee ,char* collision_id){
	int collision_id_len = get_char_len(collision_id); //anne_len
	int taille_cle = collision_id_len + anne_len +1;
	char* new = NULL;
	new = malloc(taille_cle*sizeof(char));
	exit_if_null(new);
	
	for(int i=0;i<anne_len;i++){
		new[i] = annee[i];
	}
	
	for(int i=0;i<collision_id_len;i++){
		new[i+anne_len] = collision_id[i];
	}
	new[taille_cle-1] = '\0';
	
	return new;
}

/*utile pour debugger le code(pour creer une cle aleratoire avec len chiffre(s) )*/
char* rand_char_generator(int len){
	char* new = NULL;
	len++;
	new = malloc((len)*sizeof(char)); 
	exit_if_null(new);
	
	for(int i=0;i<len-1;i++){
		new[i] = randint('0','9');
	}
	new[len] = '\0';
	//printf("a <%p> <%s> \n",new,new);
	return new;
}

//--fonctions sur l'equilibrage de L'AVL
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

//fonction pour récupérer les informations des accidents d'un fichier vers un AVL acident
_AVL_accident* getDataFromFile(const char* file_name){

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

//----------- fonctions pour la partie affichage d'information sur la partie victime ,vehicule ,accident ,AVL
//----pour changer la couleur des lettres dans le terminal
void color(unsigned char r, unsigned char g, unsigned char b){    //r ,g ,b apartient à l'intervalle [0,255]
	printf("\x1B[38;2;%d;%d;%dm", r, g, b);// r:red g:green b:blue
}
void reset_color(){// revenir a la couleur par defaut
	printf("\x1B[0m");                                            
}
//----
void print_victime_liste(_chainon_victime* victimes){
	if(!victimes){
		color(173,125,125);
		printf("             |victime : <empty>\n");
		printf("             |________\n");
		reset_color();
		return ;
	}
	

	_chainon_victime* p = victimes;
	color(227,181,181);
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
	reset_color();
}

void print_vehicule_liste(_chainon_vehicule* vehicules){
	if(!vehicules){
		color(177,201,224);
		printf("      |vehicule : NULL\n");
		printf("      |_________\n");
		reset_color();
		return ;
	}

	_chainon_vehicule* p = vehicules;
	
	do{
		color(128,155,181);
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
	reset_color();
}
void print_noeud_AVL_accident(_AVL_accident* a){
	if(!a){
		color(121,161,107);
		printf("|noeud_AVL : NULL\n");
		reset_color();
		return ;
	}
	
	color(185,209,176);
	printf("|noeud_AVL(%p):\n",a);
	printf("|     cle:%s\n",a->cle);
	printf("|     eq:%d\n",a->eq);
	printf("|     fg: %p			|_fg: %p\n",a->fg,a->fd);
	printf("|_____vehicules:\n");
	
	print_vehicule_liste(a->vehicules);
	reset_color();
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

//----------- fonctions pour la partie mode CRASH_DATA
/*mode CRASH_DATA*/void fonction_CRASH_DATA( _AVL_accident* data_AVL){
	if(!data_AVL){
		printf("il y a aucun donnée dans data_AVL pour void fonction_CRASH_DATA(..)\n");
		exit(0);
 	}
 	
 	while(1){
 	
     	char temp_year[5];
     	char temp_collision_id[31];
     	char* cle = NULL;
     	
     	int e = 0;
     	
     	while(!e){
     		printf("Veuillez entrez l'année de l'accident\n");
     		
     		e = scanf(" %4s",temp_year);
     		//printf("e==%d ,temp_year==%s\n",e,temp_year);
     		if(!e){
     			flush_scanf();
     			printf("erreur ,veuillez recommencez\n");
     		}
     	}
     	temp_year[4] = '\0';
     	flush_scanf();
     	e = 0;
     	while(!e){
     		printf("Veuillez entrez l'id de l'accident\n");
     		
     		e = scanf(" %29s",temp_collision_id);
     		if(!e){
     			flush_scanf();
     			printf("erreur ,veuillez recommencez\n");
     		}
     	}
        temp_collision_id[30] = '\0';
        flush_scanf();
        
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

//----------- fonctions pour la partie mode PLACE_DU_MORT(bonus)
void victimes_compter_copilote_mort(_chainon_victime* victimes ,int* nb_mort_total ,int* nb_copilote_mort){
    if(!victimes){
        return;    
    }
    if(victimes->gravite == 2){
        (*nb_mort_total) ++;//augmente le compteur de mort nb_mort_total si la victime est mort
        if(victimes->location == 2){
            (*nb_copilote_mort) ++;//augment le compteur de mort copilote nb_copilote_mort si le passager mort est un copilote
        }
    }
    //on passe à la victime suivante dans liste de victime
    victimes_compter_copilote_mort(victimes->p_suivant ,nb_mort_total ,nb_copilote_mort);
}

void vehicules_compter_copilote_mort(_chainon_vehicule* vehicules ,int* nb_mort_total ,int* nb_copilote_mort){
    if(!vehicules){
        return;    
    }
    //compter le nombre de mort et le nombre de copilote mort dans la liste de victime du vehicule
    victimes_compter_copilote_mort(vehicules->victimes ,nb_mort_total ,nb_copilote_mort);
    //on passe au vehicule suivant dans la liste de vehicule
    vehicules_compter_copilote_mort(vehicules->p_suivant ,nb_mort_total ,nb_copilote_mort);
}

void AVL_compter_copilote_mort(_AVL_accident* a ,int* nb_mort_total ,int* nb_copilote_mort){
    if(!a){
        return;
    }
    //compter le nombre de mort et le nombre de copilote mort dans la liste de vehicule de l'accident du noeud AVL
    vehicules_compter_copilote_mort(a->vehicules ,nb_mort_total ,nb_copilote_mort);
    
    //on passe dans le sous arbre gauche
    AVL_compter_copilote_mort(a->fg ,nb_mort_total ,nb_copilote_mort);
    //on passe dans le sous arbre droite
    AVL_compter_copilote_mort(a->fd ,nb_mort_total ,nb_copilote_mort);
}

/*(mode) PLACE_DU_MORT*/void fonction_PLACE_DU_MORT( _AVL_accident* data_AVL){
    int nb_mort_total = 0;
    int nb_copilote_mort = 0;
    //compter le nombre de mort et le nombre de copilote mort dans l'AVL
    AVL_compter_copilote_mort(data_AVL ,&nb_mort_total ,&nb_copilote_mort);
    
    //calcule de pourcentage pour le nombre de copilote mort par rapport au nombre total de vicime mort
    float pourcentage = 0;
    
    //affichage
    if(nb_mort_total){
        pourcentage = (nb_copilote_mort*100.0)/nb_mort_total;
        printf("le nombre de passager avant mort total par rapport au nombre de victime mort total est de %f %\n",pourcentage);
    }
    else{
        printf("le nombre de passager avant mort total par rapport au nombre de victime mort total est de 0.00%\n");    
    }
    printf("pour:\n");
    printf("    - nombre de passager avant mort total : %d\n",nb_copilote_mort);
    printf("    - nombre de mort total : %d\n",nb_mort_total);
    printf("\n");
}

void main(){
	const char file_name[file_name_max_len] = "cy_crash_tech_big_shuffled.csv\0";
	//const char file_name[file_name_max_len] = "cy_crash_tech_small_shuffled.csv\0";
    _AVL_accident* a = NULL;
    printf("getting data\n");
    
    a = getDataFromFile(file_name);
   // a = creeRandomData(100,3,5);
    printf("finished getting data\n");
	print_AVL_accident_interfixe(a);
    fonction_PLACE_DU_MORT(a);
    //fonction_CRASH_DATA(a);
    a = free_AVL(a);
    print_AVL_accident_interfixe(a);

}




















