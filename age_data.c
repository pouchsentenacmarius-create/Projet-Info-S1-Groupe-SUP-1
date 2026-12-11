#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#define TAILLE_LIGNE 256
#define AGE_MAX 120          // age maximal accepte
#define LARGEUR_BARRE 30
#define MODE_TYPE 1
#define MODE_GENRE 2

// liste chainee triee des ages
typedef struct _Chainon_age{
	struct _Chainon_age* p_suivant;
	int nb[3][3];  // nb[type][genre] : type 0=conducteur 1=passager 2=pieton ; genre 0=M 1=F 2=autre
	int age;
}_chainon_age;

static void exit_if_null(void* p){
	if(!p){
		printf("Erreur : allocation memoire impossible\n");
		exit(1);
	}
}

_chainon_age* age_inserer(_chainon_age* tete, int age, _chainon_age** trouve){
	_chainon_age* prec=NULL;
	_chainon_age* p=tete;
	while(p&&p->age<age){
		prec=p;
		p=p->p_suivant;
	}
	if(p&&p->age==age){
		*trouve=p;
		return tete;
	}
	_chainon_age* n=malloc(sizeof(_chainon_age));
	exit_if_null(n);
	for(int t=0; t<3; t++){
		for(int g=0; g<3; g++){
			n->nb[t][g]=0;
		}
	}
	n->age=age;
	n->p_suivant=p;
	*trouve=n;
	if(prec){
		prec->p_suivant=n;
		return tete;
	}
	return n; 
}

_chainon_age* age_charger_fichier(char* nom_fichier){
	FILE* f=fopen(nom_fichier, "r");
	if(!f){
		printf("Erreur : impossible d'ouvrir '%s'\n", nom_fichier);
		exit(1);
	}
	char ligne[TAILLE_LIGNE];
	if(!fgets(ligne, sizeof(ligne), f)){ 
		printf("Erreur : fichier vide\n");
		exit(1);
	}

	_chainon_age* tete=NULL;
	_chainon_age* c=NULL;
	long num=1, nb_ignorees=0;
	int annee, type, genre, naissance, age;

	while(fgets(ligne, sizeof(ligne), f)){
		num++;
		if(ligne[0]=='\n'||ligne[0]=='\r'){
			continue;
		}
		if(sscanf(ligne, "%d;%*[^;];%*[^;];%*d;%d;%*d;%d;%d", &annee, &type, &genre, &naissance)!=4){
			printf("Erreur : ligne %ld mal formee dans '%s'\n", num, nom_fichier);
			exit(1);
		}
		age=annee-naissance;
		if(type<1||type>3||age<0||age>AGE_MAX){
			nb_ignorees++;
			continue;
		}
		tete=age_inserer(tete, age, &c);
		if(genre==1||genre==2){
			genre=genre-1;
		}
		else{
			genre=2;
		}
		c->nb[type-1][genre]++;
	}
	fclose(f);

	if(nb_ignorees){
		printf("%ld ligne(s) ignoree(s) (age ou type de victime inexploitable)\n", nb_ignorees);
	}
	return tete;
}

_chainon_age* age_liberer(_chainon_age* ages){
	_chainon_age* p;
	while(ages){
		p=ages;
		ages=ages->p_suivant;
		free(p);
	}
	return NULL;
}

void age_cumuler(_chainon_age* tete, int agmin, int agmax, int mode, int filtre_type, int filtre_genre, long outtt[3]){
	outtt[0]=0;
	outtt[1]=0;
	outtt[2]=0;
	for(_chainon_age* p=tete; p&&p->age<=agmax; p=p->p_suivant){
		if(p->age<agmin){
			continue;
		}
		for(int t=0; t<3; t++){
			if(filtre_type!=-1 && t!=filtre_type){
				continue;
			}
			for(int g=0; g<3; g++){
				if(filtre_genre!=-1&&g!=filtre_genre){
					continue;
				}
				if(mode==MODE_TYPE){
					outtt[t]+=p->nb[t][g]; //on regroupe par type
				}
				else{
					outtt[g]+=p->nb[t][g]; //onregroupe par genre
				}
			}
		}
	}
}

void repeter(char c, int n){
	for(int i=0; i<n; i++){
		putchar(c);
	}
}

int longueur_barre(long v, long vmax){
	if(!v){
		return 0;
	}
	int l;
	l=v*LARGEUR_BARRE/vmax;
	if(l<1){
		return 0;
	}
	return l;
}

void age_afficher(_chainon_age* tete, int mode, int filtre_type, int filtre_genre, int pas){
	char* couleur_type[3]={"\x1B[32m", "\x1B[33m", "\x1B[31m"};// vert , jaune , rouge;
	char* couleur_genre[3]={"\x1B[34m", "\x1B[35m", "\x1B[90m"};//blue , Rose , gris;
	char* reset="\x1B[0m";
	int nb_tranches=AGE_MAX/pas+1;
	long outtt[3], total=0, vmax=0, s;
	char label[16];

	for(int i=0; i<nb_tranches; i++){
		age_cumuler(tete, i*pas, i*pas+pas-1, mode, filtre_type, filtre_genre, outtt);
		s=outtt[0]+outtt[1]+outtt[2];
		total+=s;
		if(mode==MODE_TYPE){
			if(s>vmax){
				vmax=s;
			}
		}
		else{
			if(outtt[0]>vmax) {
				vmax=outtt[0];
			}
			if(outtt[1]>vmax) {
				vmax=outtt[1];
			}
		}
	}
	if(!total){
		printf("\nAucune victime ne correspond a ces filtres.\n\n");
		return;
	}

	printf("\n=== Pyramide des ages (%ld victimes, pourcentages du total filtre) ===\n", total);
	if(mode==MODE_TYPE){
		printf("Legende : %sconducteur%s  %spassager%s  %spieton%s\n\n",
			couleur_type[0], reset, couleur_type[1], reset, couleur_type[2], reset);
	}
	else{
		printf("Legende : %shommes%s (gauche)  %sfemmes%s (droite)  %sgenre non releve%s (a droite)\n\n",
			couleur_genre[0], reset, couleur_genre[1], reset, couleur_genre[2], reset);
	}

	for(int i=0; i<nb_tranches; i++){
		int amin=i*pas;
		int amax=amin+pas-1;
		if(amax>AGE_MAX){
			amax=AGE_MAX;
		}
		age_cumuler(tete, amin, amax, mode, filtre_type, filtre_genre, outtt);
		s=outtt[0]+outtt[1]+outtt[2];
		if(!s){
			continue;
		}
		if(pas==1){
			snprintf(label, sizeof(label), "%3d    ", amin);
		}else{ 	
			snprintf(label, sizeof(label), "%3d-%-3d", amin, amax);
		}
		if(mode==MODE_TYPE){ 
			int len=longueur_barre(s, vmax);
			int l0;
			l0=outtt[0]*len/s;
			int l1;
			l1=outtt[1]*len/s;
			int l2=len-l0-l1;
			printf("%s |", label);
			printf("%s", couleur_type[0]); repeter('#', l0);
			printf("%s", couleur_type[1]); repeter('#', l1);
			printf("%s", couleur_type[2]); repeter('#', l2);
			printf("%s", reset);
			repeter(' ', LARGEUR_BARRE-len);
			printf("| %.2f%%\n", s*100.0/total);
		}else{ 
			int lh=longueur_barre(outtt[0], vmax);
			int lf=longueur_barre(outtt[1], vmax);
			printf("%s %.2f%% ", label, outtt[0]*100.0/total);
			repeter(' ', LARGEUR_BARRE-lh);
			printf("%s", couleur_genre[0]); repeter('#', lh);
			printf("%s|%s", reset, couleur_genre[1]); repeter('#', lf);
			printf("%s", reset);
			repeter(' ', LARGEUR_BARRE-lf);
			printf(" %.2f%%", outtt[1]*100.0/total);
			if(outtt[2]){
				printf("  %s(+%.2f%% n.r.)%s", couleur_genre[2], outtt[2]*100.0/total, reset);
			}
			printf("\n");
		}
	}
	printf("\n");
}


int lire_entier(char* invite, int min, int max){
	char buf[64];
	char* fin;
	long v;
	while(1){
		printf("%s", invite);
		if(!fgets(buf, sizeof(buf), stdin)){ 
			printf("\n");
			exit(0);
		}
		v=strtol(buf,&fin,10);
		if(fin!=buf&&(*fin=='\n'||*fin=='\0')&&v>=min && v<=max){
			return (int)v;
		}
		printf("Entree invalide, entrez un nombre entre %d et %d.\n", min, max);
	}
}

void age_menu(_chainon_age* ages){
	int pas_possibles[3]={1, 5, 10};
	if(!ages){
		printf("Erreur : aucune donnee exploitable pour AGE_DATA\n");
		exit(1);
	}
	while(1){
		printf("\n------ AGE_DATA ------\n");
		int mode=lire_entier("Repartition par :  1) type de personne   2) genre   0) quitter\n> ", 0, 2);
		if(!mode){
			break;
		}
		int filtre_type=lire_entier("Filtre tyype : 0) tous  1) conducteur  2) passager  3) pieton\n> ", 0, 3)-1;
		int filtre_genre=lire_entier("Filtre genre : 0) tous  1) masculin  2) feminin  3) non relevee\n> ", 0, 3)-1;
		int pas=pas_possibles[lire_entier("Affichage: 1) par age  2) tranches de 5 ans  3) tranches de 10 anss\n> ", 1, 3)-1];
		age_afficher(ages, mode, filtre_type, filtre_genre, pas);
	}
}

/*
int main(int argc, char** argv){
	if(argc!=2){
		printf("Usage : %s <fichier.csv>\n", argv[0]);
		return 1;
	}
	_chainon_age* ages=age_charger_fichier(argv[1]);
	age_menu(ages);
	ages=age_liberer(ages);
	return 0;
}
*/
