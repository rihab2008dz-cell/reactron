#include "biblio.h"

void gotoligcol(int lig, int col) {
    COORD mycoord;
    mycoord.X = col;
    mycoord.Y = lig;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), mycoord);
}

void Color(int couleurDuTexte, int couleurDeFond) {
    HANDLE H = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(H, couleurDeFond * 16 + couleurDuTexte);
}

/*
 * CORRECTION BUG CURSEUR :
 * Le curseur clignotant de la console Windows saute à chaque gotoligcol(0,0)
 * car Windows repositionne le curseur visible à l'endroit d'écriture.
 * La solution : masquer le curseur console une bonne fois pour toutes
 * au lancement du jeu. Le joueur voit alors UNIQUEMENT le fond coloré
 * de la case sélectionnée, sans aucun saut/clignotement parasite.
 */
void masquerCurseurConsole() {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(hConsole, &cursorInfo);
    cursorInfo.bVisible = FALSE; // on éteint la visibilité
    SetConsoleCursorInfo(hConsole, &cursorInfo);
}

void afficherMenuPrincipal() {
    Color(11, 0); // Cyan
    printf("==================================================\n");
    printf("               REACTRON SYSTEM v2026              \n");
    printf("==================================================\n");
    Color(15, 0);
    printf("  1. Lancer la stabilisation du reacteur (Jouer)\n");
    printf("  2. Regles de securite (Regles du jeu)\n");
    printf("  3. Credits techniques\n");
    printf("  4. Fermer le systeme (Quitter)\n");
}

void reglesDuJeu() {
    system("cls");
    Color(14, 0);
    printf("=== REGLES DE STABILISATION DU REACTRON ===\n\n");
    Color(15, 0);
    printf("- Matrice de 12x20 representant le coeur quantique.\n");
    printf("- Deplacez le curseur avec Z, Q, S, D ou les Fleches.\n");
    printf("- Selectionnez avec ESPACE, puis permutez avec une case adjacente.\n");
    printf("- Un coup doit obligatoirement creer un alignement de 3 elements minimum.\n");
    printf("- Un alignement de 5 elements absorbe TOUTES les cellules de ce type !\n");
    printf("- Si vous echouez a un niveau, la Surcharge augmente de 1.\n");
    printf("- A 5 de Surcharge, c'est l'EXPLOSION du reacteur (Game Over).\n\n");
    system("pause");
}

void afficherCredits() {
    system("cls");
    Color(13, 0);
    printf("=== CREDITS DU PROJET ===\n\n");
    Color(15, 0);
    printf("Developpe pour l'ECE Paris - Annee 2026\n");
    printf("Algorithmique et Programmation Structuree en C\n");
    printf("Sujet original : Reactron\n\n");
    system("pause");
}

/* Affiche uniquement la grille à partir de la ligne 3 de la console.
 * cx/cy  = position du curseur joueur  (fond gris  = couleur 8)
 * sx/sy  = case selectionnee           (fond rouge = couleur 4)
 * sx==-1 signifie "aucune sélection active".
 */
static void afficherGrille(char grille[LIGNES][COLONNES], int cx, int cy, int sx, int sy) {
    gotoligcol(3, 0);
    printf("    ");
    for (int j = 0; j < COLONNES; j++) printf("%2d ", j + 1);
    printf("\n   +");
    for (int j = 0; j < COLONNES; j++) printf("---");
    printf("+\n");

    for (int i = 0; i < LIGNES; i++) {
        printf("%2d | ", i + 1);
        for (int j = 0; j < COLONNES; j++) {
            int bg = 0;
            if (i == cx && j == cy)            bg = 8; // gris  : curseur
            if (sx != -1 && i == sx && j == sy) bg = 4; // rouge : sélection

            switch (grille[i][j]) {
                case 'R': Color(12, bg); break;
                case 'B': Color(9,  bg); break;
                case 'G': Color(10, bg); break;
                case 'Y': Color(14, bg); break;
                case 'V': Color(13, bg); break;
                default:  Color(15, bg); break;
            }
            printf(" %c ", grille[i][j]);
            Color(15, 0);
        }
        printf("|\n");
    }
    printf("   +");
    for (int j = 0; j < COLONNES; j++) printf("---");
    printf("+\n");
}

void afficherJeu(char grille[LIGNES][COLONNES], Joueur j, Objectifs obj, int coups_joues,
                 int cx, int cy, int sx, int sy,
                 int score_R, int score_B, int score_G, int score_Y, int score_V, int temps_restant) {

    // Repositionne l'écriture en haut à gauche SANS déplacer un curseur visible
    // (le curseur console est masqué par masquerCurseurConsole au lancement)
    gotoligcol(0, 0);

    Color(11, 0);
    printf("OPERATEUR : %-15s | NIVEAU : %d | SURCHARGE : %d/5\n",
           j.nom, j.niveau_actuel, j.surcharge);
    Color(14, 0);
    printf("COUPS : %d/%d | TEMPS RESTANT : %3ds   \n", coups_joues, obj.max_coups, temps_restant);
    Color(15, 0);

    afficherGrille(grille, cx, cy, sx, sy);

    /* Ligne de base après la grille :
     * en-tête (3 lignes) + grille (LIGNES+3 lignes) = 3+15 = 18  → on se place à 18 */
    gotoligcol(3 + LIGNES + 3, 0);
    printf("\n=== OBJECTIFS ET ENERGIES ABSORBEES ===\n");
    printf("Thermique (R)      : %3d / %3d  \n", score_R, obj.req_R);
    printf("Cryogenique (B)    : %3d / %3d  \n", score_B, obj.req_B);
    printf("Plasma (G)         : %3d / %3d  \n", score_G, obj.req_G);
    printf("Photonique (Y)     : %3d / %3d  \n", score_Y, obj.req_Y);
    printf("Gravitationnelle(V): %3d / %3d  \n", score_V, obj.req_V);
    printf("\n(Z,Q,S,D / Fleches : Bouger | ESPACE : Selectionner/Permuter)  \n");
}
