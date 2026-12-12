#include "year_data.h"

static int max_int(int a, int b) {
    return (a > b) ? a : b;
}

static int min_int(int a, int b) {
    return (a < b) ? a : b;
}

static AVL_ID* CreaNoeudAVL(unsigned int val) {
    AVL_ID* nouv = malloc(sizeof(AVL_ID));
    if (!nouv) {
        return NULL;
    }
    nouv->id = val;
    nouv->eq = 0;
    nouv->fg = NULL;
    nouv->fd = NULL;
    return nouv;
}

static AVL_ID* rot_droite(AVL_ID* a) {
    AVL_ID* p = a->fg;
    int eq_a = a->eq;
    int eq_p = p->eq;

    a->fg = p->fd;
    p->fd = a;

    a->eq = eq_a - min_int(eq_p, 0) + 1;
    p->eq = max_int(max_int(eq_a + 2, eq_a + eq_p + 2), eq_p + 1);
    return p;
}

static AVL_ID* rot_gauche(AVL_ID* a) {
    AVL_ID* p = a->fd;
    int eq_a = a->eq;
    int eq_p = p->eq;

    a->fd = p->fg;
    p->fg = a;

    a->eq = eq_a - max_int(eq_p, 0) - 1;
    p->eq = min_int(min_int(eq_a - 2, eq_a + eq_p - 2), eq_p - 1);
    return p;
}

static AVL_ID* double_rot_droite(AVL_ID* a) {
    a->fg = rot_gauche(a->fg);
    return rot_droite(a);
}

static AVL_ID* double_rot_gauche(AVL_ID* a) {
    a->fd = rot_droite(a->fd);
    return rot_gauche(a);
}

static AVL_ID* equilibrer_avl(AVL_ID* a) {
    if (!a) {
        return NULL;
    }
    if (a->eq <= -2) {
        if (a->fg && a->fg->eq <= 0) {
            return rot_droite(a);
        }
        return double_rot_droite(a);
    }
    if (a->eq >= 2) {
        if (a->fd && a->fd->eq >= 0) {
            return rot_gauche(a);
        }
        return double_rot_gauche(a);
    }
    return a;
}

static AVL_ID* InserNoeudAVL_rec(AVL_ID* pArb, unsigned int val, int* h, int* ajoute) {
    if (pArb == NULL) {
        *h = 1;
        *ajoute = 1;
        return CreaNoeudAVL(val);
    }
    if (val < pArb->id) {
        pArb->fg = InserNoeudAVL_rec(pArb->fg, val, h, ajoute);
        *h = -(*h);
    } else if (val > pArb->id) {
        pArb->fd = InserNoeudAVL_rec(pArb->fd, val, h, ajoute);
    } else {
        *h = 0;
        *ajoute = 0;
        return pArb;
    }

    if (*h != 0) {
        pArb->eq += *h;
        pArb = equilibrer_avl(pArb);
        *h = (pArb->eq != 0);
    }
    return pArb;
}

static AVL_ID* InserNoeudAVL(AVL_ID* pArb, unsigned int val, int* ajoute) {
    int h = 1;
    *ajoute = 0;
    return InserNoeudAVL_rec(pArb, val, &h, ajoute);
}

static void libererAVL(AVL_ID* pArb) {
    if (pArb == NULL) {
        return;
    }
    libererAVL(pArb->fg);
    libererAVL(pArb->fd);
    free(pArb);
}

static void afficher_stats_annee(int tab[LONG][LARG], int annee) {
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

int exec_YEAR_DATA(char* nom_fichier) {
    int tab[LONG][LARG] = {0};
    AVL_ID** tabid = calloc(LONG, sizeof(AVL_ID*));
    if (tabid == NULL) {
        printf("Erreur d'allocation du tableau d'ID\n");
        return 1;
    }

    FILE* fichier = fopen(nom_fichier, "r");
    if (fichier == NULL) {
        printf("Erreur d'ouverture\n");
        free(tabid);
        return 1;
    }

    unsigned int id_accident, id_vehicule, localisation;
    unsigned int type_usagers, genre, annee_naissance;
    int but, severite;
    unsigned int annee;

    fscanf(fichier, "%*[^\n]");

    while (fscanf(fichier, "%u;%u;%u;%u;%u;%d;%u;%u;%d",
        &annee, &id_accident, &id_vehicule, &localisation, &type_usagers, &severite, &genre, &annee_naissance, &but) == 9) {
        if ((annee < 2005) || (annee > 2024)) {
            printf("Erreur d'année");
            fclose(fichier);
            for (int a = 0; a < LONG; a++) {
                libererAVL(tabid[a]);
            }
            free(tabid);
            return 1;
        }
        if (severite >= 0 && severite <= 4) {
            tab[annee - 2005][severite + 1]++;
        }
        int ajoute = 0;
        tabid[annee - 2005] = InserNoeudAVL(tabid[annee - 2005], id_accident, &ajoute);
        if (ajoute) {
            tab[annee - 2005][0]++;
        }
    }

    fclose(fichier);
    for (int a = 0; a < LONG; a++) {
        libererAVL(tabid[a]);
    }
    free(tabid);

    menu(tab);
    return 0;
}
