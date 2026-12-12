
all crashTech: place_du_mort.o crash_data.o affichage.o data.o avl.o cle_fonction.o accident.o vehicule.o victime.o utile.o year_data.o main.o age_data.o
	gcc $^ -o crashTech


place_du_mort.o: place_du_mort.c avl.h
	gcc -c $< -o $@

crash_data.o: crash_data.c avl.h
	gcc -c $< -o $@

affichage.o: affichage.c avl.h
	gcc -c $< -o $@

data.o: data.c avl.h
	gcc -c $< -o $@

avl.o: avl.c accident.h cle_fonction.h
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

main.o: main.c year_data.h age_data.h data.h crash_data.h place_du_mort.h
	gcc -c $< -o $@

year_data.o: year_data.c
	gcc -c $< -o $@


age_data.o: age_data.c
	gcc -c $< -o $@

clean:
	rm -f *.o crashTech exec












