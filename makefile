
all exec: PLACE_DU_MORT.o CRASH_DATA.o affichage.o data.o AVL.o cle_fonction.o accident.o vehicule.o victime.o utile.o year_data.o main.o age_data.o
	gcc $^ -o exec


PLACE_DU_MORT.o: PLACE_DU_MORT.c AVL.h
	gcc -c $< -o $@

CRASH_DATA.o: CRASH_DATA.c AVL.h
	gcc -c $< -o $@

affichage.o: affichage.c AVL.h
	gcc -c $< -o $@

data.o: data.c AVL.h
	gcc -c $< -o $@

AVL.o: AVL.c accident.h cle_fonction.h
	gcc -c $< -o $@

cle_fonction.o: cle_fonction.c 
	gcc -c $< -o $@

accident.o: accident.c vehicule.h utile.h
	gcc -c $< -o $@

vehicule.o: vehicule.c victime.h utile.h
	gcc -c $< -o $@

victime.o: victime.c utile.h
	gcc -c $< -o $@

utile.o: utile.c
	gcc -c $< -o $@

utile.o: utile.c
	gcc -c $< -o $@



main.o: main.c year_data.h age_data.h data.h CRASH_DATA.h PLACE_DU_MORT.h
	gcc -c $< -o $@

year_data.o: year_data.c
	gcc -c $< -o $@


age_data.o: age_data.c
	gcc -c $< -o $@














