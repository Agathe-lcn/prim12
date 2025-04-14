#include "tache_C3.c"
#include "tache_C6.c"

/**
 * @brief Fonction qui génère la main de J2
 * @details Cette fonction récupère d'abord la main de J1, puis génère la main de J2
 * en excluant les cartes déjà attribuées à J1. La main est retournée triée par ordre croissant.
 * @return Un tableau d'entiers représentant la main de J2, triée par ordre croissant.
 */

int* main_J2(){

    int *main_j1 = main_J1();   //on récupère la main de J1
    int i = main_j1[0];
    int j = main_j1[1];

    int *main_j2 = main_j2(i,j); //on génère la main de J2

    free(main_j1); //on libère la mémoire de la main de J1

    return main_j2; //on retourne la main de J2
}

/**
 * @brief Calcule la probabilité approximative d'une main spécifique pour J2
 * @details Cette fonction simule n tirages de la main de J2 et compte combien de fois
 * la main correspond à la main donnée (i2, j2). La probabilité est calculée comme le rapport
 * du nombre de fois où la main correspond à n.
 * @param i2 La première carte de J2.
 * @param j2 La deuxième carte de J2.
 * @param n Le nombre de tirages à simuler.
 * @return La probabilité approximative d'obtenir la main (i2, j2) pour J2.
 */


double P_approx_2_main(int i2, int j2, int n){

    int nb = 0; //compte le nombre de fois où la main correspond à (i2, j2)

    for (int k = 0; k < n; k++){
        int* main_2 = main_J2(); //on génère la main de J2

        if (main_2[0] == i2 && main_2[1] == j2) //on vérifie si la main correspond à (i2, j2)
            nb++; 

        free(main_2); //on libère la mémoire de la main de J2
    }

    return (double)nb/(double)n; //on retourne la probabilité
}

/**
 * @brief Calcule la matrice complète des probabilités des mains possibles pour J2
 * @details Cette fonction simule n tirages de la main de J2 et compte combien de fois
 * chaque main possible (i, j) est obtenue. La matrice de probabilités est calculée comme le rapport
 * du nombre de fois où chaque main est obtenue sur n.
 * @param n Le nombre de tirages à simuler.
 * @return Un tableau 2D représentant la matrice de probabilités des mains possibles pour J2.
 */


double** P_approx_(int n){
    double** approx = malloc(3 * sizeof(double*));  //allocation de la matrice de probabilités
    for (int i = 0; i < 3; i++){
        approx[i] = malloc(3 * sizeof(double)); //allocation de chaque ligne de la matrice
    }

    fot (int i = 0; i<3; i++){  //initialisation de la matrice à 0
        for (int j=0; j<3; j++)
            approx[i][j] = 0.0;
    }
    
    int* main_2;    
    for (int k = 0; k < n; k++){
        main_2 = main_J2(); //on génère la main de J2
        approx[main_2[0]-1][main_2[1]-1]++; //on incrémente la case correspondante dans la matrice de probabilités
    }
    for (int i = 0; i<3;i++){
        for (int j=0; j<3; j++)
            approx[i][j] = (double)approx[i][j]/(double)n;  //on divise chaque case par n pour obtenir la probabilité
    }
    return approx;  //on retourne la matrice de probabilités
}