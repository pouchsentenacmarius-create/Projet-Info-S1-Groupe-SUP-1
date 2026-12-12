#include <stdio.h>
#include <stdlib.h>
#include "year_data.h"

//Creation d'un noeud pour l'ABR des ID (Pk? un ABR pour les ID? Voir ligne 95, 50 et 127-129)
static ABR* CreaNoeud(int val){
	ABR* nouv = malloc(sizeof(ABR));
	nouv->id = val;
	nouv->fg = NULL;
	nouv->fd = NULL;
	return nouv;
}

//Fonction d'insertion pour l'ABR des ID (Pk? un ABR pour les ID? Voir ligne 95, 50 et 127-129)
static ABR* InserNoeud(ABR* pArb, int val){
    ABR* tmp = pArb;
	if(tmp == NULL){
		return CreaNoeud(val);
	}
	else if(tmp->id == val){
		return pArb;
	}
	else if(tmp->id > val){
		tmp->fg = InserNoeud(tmp->fg, val);
	}
	else if(tmp->id < val){
	    tmp->fd = InserNoeud(tmp->fd, val);
	}
	return pArb;
}


//Fonction de recherche pour l'ABR des ID (Pk? un ABR pour les ID? Voir ligne 95 et 127-129)
static int EstdansAbr(ABR* pArb, int val){							/*On utilise un ABR dans chaque case du tableau afin de baisser la compléxité de recherche, une liste chainée aurait été plus complexe*/
    if(pArb == NULL){												/*O(log(n)) en moyenne pour l'ABR et O(n) pour une liste chainée*/
        return 0;
    }
    else if(pArb->id == val){
        return 1;
    }
    else if(pArb->id > val){
        return EstdansAbr(pArb->fg, val);
    }
    else if(pArb->id < val){
        return EstdansAbr(pArb->fd, val);
    }
}

//Fonction de libération de la memoire apres utilisation de l'ABR des ID (Pk un ABR pour les ID? Voir ligne 95 et 127-129)
static void libererAbr(ABR* pArb){								/*Pour éviter d'utiliser une trop grosse place à cause du tableau qui peut contenir plusieurs centaines de milliers d'ID par année*/
    if(pArb == NULL){											/*On libère l'espace alloué pour le construire une case a la fois grâce a libererAbr puis le tableau statique a la fin avec free(tabid)*/
        return;
    }
    libererAbr(pArb->fg);
    libererAbr(pArb->fd);
    free(pArb);
}

static void afficher_stats_annee(int tab[LONG][LARG], int annee){
    printf("\n=== Statistiques pour l'annee %d ===\n", annee);
    printf("Nombre total d'accidents : %d\n", tab[annee - 2005][0]);
    printf("Severite 0 (non renseigne / autre) : %d\n", tab[annee - 2005][1]);
    printf("Severite 1 (indemne)               : %d\n", tab[annee - 2005][2]);
    printf("Severite 2 (tue)                   : %d\n", tab[annee - 2005][3]);
    printf("Severite 3 (blesse grave)           : %d\n", tab[annee - 2005][4]);
    printf("Severite 4 (blesse leger)          : %d\n", tab[annee - 2005][5]);
}

static void menu(int tab[LONG][LARG]) {
    int choix = 0;
    while (1) {
        printf("\n--- MENU YEAR_DATA (2005 - 2024) ---\n");
        printf("Entrez une annee entre 2005 et 2024 pour consulter les statistiques,\n");
        printf("ou entrez 0 pour quitter : \n");

        if (scanf("%d", &choix) != 1) {
            printf("Saisie invalide. Fin de la consultation.\n");
            break;
        }

        if (choix == 0) {
            printf("Fermeture du menu YEAR_DATA.\n");
            break;
        }

        if (choix < 2005 || choix > 2024) {
            printf("Annee hors plage (2005-2024). Veuillez reessayer.\n");
            continue;
        }

        afficher_stats_annee(tab, choix);
    }
}

int exec_YEAR_DATA(char* nom_fichier){				/*Fonction permettant de lancer le mode depuis main.c*/
	int tab[LONG][LARG] = {0};
	ABR** tabid = calloc(LONG, sizeof(ABR*)); /*Je crée un tableau d'ABR pour stocker les ID croisés par année et contrer le problème d'ID qui ne sont pas croissants 1 à 1*/
	if(tabid == NULL){
	    printf("Erreur d'allocation du tableau d'ID\n");
	    return 1;;
	}
	FILE* fichier = fopen(nom_fichier, "r");
	if(fichier == NULL){
		printf("Erreur d'ouverture\n");
		free(tabid);
		return 1;
	}
	unsigned int id_accident, id_vehicule, localisation;
	unsigned int type_usagers, genre, annee_naissance;
	int but, severite;
	unsigned int annee;
	
	fscanf(fichier, "%*[^\n]");		/*Saut de la première ligne du dossier avec l'ordre des infos */
	
	while(fscanf(fichier, "%u;%u;%u;%u;%u;%d;%u;%u;%d",				/*Je vérifie toutes le lignes du tableau a la suite pour en récupérer les infos et m'arrété dès qu'une ligne est incomplète(cad à la fin)*/
		&annee, &id_accident, &id_vehicule, &localisation, &type_usagers, &severite, &genre, &annee_naissance, &but) == 9){
			if ((annee < 2005) || (annee > 2024)){
				printf("Erreur d'année");
				fclose(fichier);
				for (int a = 0; a < LONG; a++) {					/*Bien que spécifié dans le pdf du projet je libère quand même le tableau des ID*/
                libererAbr(tabid[a]);
            	}
            	free(tabid);
            	return 1;
			}
			if(severite >= 0 && severite <= 4){						/*Je rajoute une sévérité dans la case du tableau correspondante à la sévérité de la ligne du fichier et je la place dans l'&nnée de la ligne du fichier*/ 
				tab[annee-2005][severite + 1]++;
			}
			if(EstdansAbr(tabid[annee - 2005], id_accident) != 1){							/* Si on ne trouve pas l'ID dans le tableau d'ID de l'année correspondante alors on crée son noeud dans l'ABR*/
			    tabid[annee - 2005] = InserNoeud(tabid[annee - 2005], id_accident);			/*	et on ajoute un accident de plus au tableau statique à l'année correspondante*/
			    tab[annee-2005][0]++;
			}
	}
	fclose(fichier);
	for(int a = 0; a < LONG; a++){
		libererAbr(tabid[a]);
	}
	free(tabid);

	menu(tab);
	return 0;
}
