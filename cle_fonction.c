#include <stdio.h>
#include <stdlib.h>
#include "utile.h"
#define  anne_len 4 

int trouve_char_len(char* c){
	int len = 0;
	while(*c != '\0'){
		len++;
		c++;
	}
	return len;
}

int trouve_id_collision_len(char* cle){
	return trouve_char_len(cle + anne_len);
}

int compare_cle(char* cle_A ,char* cle_B)/*return: 1:(A>B) 0:(A==B) -1:(A<B)*/{ 		//"2005--------------------------------\0"
	int len_A = trouve_id_collision_len(cle_A);
	int len_B = trouve_id_collision_len(cle_B);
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
	int collision_id_len = trouve_char_len(collision_id); //anne_len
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
