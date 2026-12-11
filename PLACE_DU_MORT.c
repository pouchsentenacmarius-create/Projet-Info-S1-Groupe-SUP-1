#include <stdio.h>
#include <stdlib.h>
#include "AVL.h"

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
