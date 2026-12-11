#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void exit_if_null(void* p){if(!p){printf("got null pointer\n");exit(0);}}//utile après les allocations de memoire
int abs(int a){if(a<0)return -a; return a;}
int randint(int a,int b){if(b<=a)return a; return rand()%(b-a+1)+a;}

int max(int a ,int b){if(a>b){return a;}return b;}
int min(int a ,int b){if(a<b){return a;}return b;}

void flush_scanf()/*ne fonctionne pas ?*/{ 
	char c ;
	do{}while(!scanf("%c",&c));
}
