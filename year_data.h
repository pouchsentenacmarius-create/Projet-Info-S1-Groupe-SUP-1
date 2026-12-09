#ifndef YEAR_DATA_H
#define YEAR_DATA_H

#define LONG 20
#define LARG 6

typedef struct abr{
	unsigned int id;
	struct abr* fg;
	struct abr* fd;
}ABR;

int exec_YEAR_DATA(char* nom_fichier);

#endif
