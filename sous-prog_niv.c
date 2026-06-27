#include "biblio.h"

void configurerNiveau(int niveau, Objectifs *obj) {
    obj->max_coups = 25 - (niveau * 2);
    if (obj->max_coups < 12) obj->max_coups = 12;

    obj->temps_max = 200 - (niveau * 15);
    if (obj->temps_max < 60) obj->temps_max = 60;

    obj->req_R = 10 + (niveau * 4);
    obj->req_B = 10 + (niveau * 4);
    obj->req_G = (niveau >= 2) ? 12 + (niveau * 3) : 0;
    obj->req_Y = (niveau >= 3) ? 12 + (niveau * 3) : 0;
    obj->req_V = (niveau >= 4) ? 15 : 0;
}

void chargerSauvegarde(Joueur *j) {
    FILE *f = fopen("score.txt", "r");
    if (f != NULL) {
        char nom_lu[50];
        int niv, surch;
        while (fscanf(f, "%s %d %d\n", nom_lu, &niv, &surch) != EOF) {
            if (strcmp(nom_lu, j->nom) == 0) {
                j->niveau_actuel = niv;
                j->surcharge = surch;
                printf("\n[PROFIL TROUVE] Reprise au niveau %d (Surcharge: %d/5)\n",
                       j->niveau_actuel, j->surcharge);
                system("pause");
                fclose(f);
                return;
            }
        }
        fclose(f);
    }
    printf("\n[NOUVEAU PROFIL] Creation des acces pour %s.\n", j->nom);
    system("pause");
}

void enregistrerSauvegarde(Joueur j) {
    char noms[100][50];
    int niveaux[100], surcharges[100];
    int count = 0;
    int trouve = 0;

    FILE *f = fopen("score.txt", "r");
    if (f != NULL) {
        while (fscanf(f, "%s %d %d\n", noms[count], &niveaux[count], &surcharges[count]) != EOF) {
            if (strcmp(noms[count], j.nom) == 0) {
                niveaux[count] = j.niveau_actuel;
                surcharges[count] = j.surcharge;
                trouve = 1;
            }
            count++;
        }
        fclose(f);
    }

    if (!trouve) {
        strcpy(noms[count], j.nom);
        niveaux[count] = j.niveau_actuel;
        surcharges[count] = j.surcharge;
        count++;
    }

    f = fopen("score.txt", "w");
    if (f != NULL) {
        for (int i = 0; i < count; i++)
            fprintf(f, "%s %d %d\n", noms[i], niveaux[i], surcharges[i]);
        fclose(f);
    }
}

static char randomCellule() {
    char types[] = {'R', 'B', 'G', 'Y', 'V'};
    return types[rand() % 5];
}

void genererGrille(char grille[LIGNES][COLONNES]) {
    for (int i = 0; i < LIGNES; i++)
        for (int j = 0; j < COLONNES; j++)
            grille[i][j] = randomCellule();

    int marque[LIGNES][COLONNES] = {0};
    int dummy = 0;
    int securite = 0;

    while (detecterEtMarquer(grille, marque, &dummy, &dummy, &dummy, &dummy, &dummy)
           && securite < 10) {
        for (int i = 0; i < LIGNES; i++)
            for (int j = 0; j < COLONNES; j++)
                if (marque[i][j]) grille[i][j] = randomCellule();
        memset(marque, 0, sizeof(marque));
        securite++;
    }
}
