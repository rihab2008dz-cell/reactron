#include "biblio.h"

void initialiserJoueur(Joueur *j) {
    system("cls");
    Color(11, 0);
    printf("=== REACTRON SYSTEM v2026 ===\n\n");
    Color(15, 0);
    printf("Entrez votre identifiant d'operateur : ");
    scanf("%49s", j->nom);
    j->niveau_actuel = 1;
    j->surcharge = 0;
    chargerSauvegarde(j);
}

int main() {
    srand((unsigned int)time(NULL));

    Joueur joueur;
    int choix;

    while (1) {
        system("cls");
        afficherMenuPrincipal();
        Color(15, 0);
        printf("\nChoix : ");
        if (scanf("%d", &choix) != 1) {
            // entrée invalide : vider le buffer
            while (getchar() != '\n');
            continue;
        }

        switch (choix) {
            case 1:
                initialiserJoueur(&joueur);
                jouerNiveau(&joueur);
                break;
            case 2:
                reglesDuJeu();
                break;
            case 3:
                afficherCredits();
                break;
            case 4:
                system("cls");
                Color(11, 0);
                printf("Systeme ferme. Au revoir, operateur.\n");
                Color(15, 0);
                return 0;
            default:
                Color(12, 0);
                printf("Choix invalide.\n");
                Color(15, 0);
                Sleep(800);
                break;
        }
    }
    return 0;
}
