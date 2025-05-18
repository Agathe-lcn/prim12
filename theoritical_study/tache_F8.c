#include <stdio.h>
#include <stdlib.h>
#include "tache_C6.c"

/**
 * @brief calcule l'espérance théorique des gains de J1 après la première manche
 * 
 * Cette fonction calcule l'espérance théorique des gains de J1 après la première manche 
 * en fonction des cartes dans la main de J1 et des stratégies des deux joueuses
 *
 * @param i la première carte dans la main de J1
 * @param j la seconde carte dans la main de J1
 * @param p_1 la stratégie de J1
 * @param q_1 la stratégie de J2
 * @return l'espérance théorique de G1
 */

double E_G1_J1_mixte(int i, int j, int p_1, int q_1){
    double e = 0.0;

    int cartes[4] = {0,2,2,2}; //on crée un tableau qui contient le nombre de cartes restantes qui ont pour valeur l'indice dans le tableau (par exemple, il y a 2 cartes de valeur 2)
    cartes[i]--;    //on supprime les cartes dans la main de J1 du tableau des cartes restantes
    cartes[j]--;

    double** main2 = malloc(3*sizeof(double*)); //on crée un tableau de tableaux pour stocker les probabilités des mains possibles de J2
    for (int k = 0; k < 3; k++){
        main2[k] = malloc(3*sizeof(double));
    }

    main2 = P_approx_2_1(i,j,10000);

    for (int i2 = 1; i2 <= 3; i2++){    //on parcourt toutes les mains possibles
        for (int j2 = i2; j2 <=3; j2++){
            double prob = main2[i2-1][j2-1]; //on récupère la probabilité de la main courante

            int carte_j1;   //on choisit quelle carte J1 va jouer
            if (p_1 == 0)
                carte_j1 = i;
            else carte_j1 = j;

            int carte_j2;   //on choisit quelle carte J2 va jouer
            if (q_1 == 0)
                carte_j2 = i2;
            else carte_j2 = j2;

            int gain1;    //on calcule le gain de J1
            
            if (p_1 == 0 && carte_j1 < carte_j2)
                gain1 = 1;
            else if (p_1 == 1 && carte_j1 > carte_j2)
                gain1 = 1;
            else gain1 = 0;

            
            e += prob * gain1;
        }
    }

    //on libère la mémoire allouée
    for (int k=0; k<3; k++){
        free(main2[k]);
    }
    free(main2);

    return e;
}

/**
 * @brief calcule l'espérance théorique des gains de J2 après la première manche
 * 
 * Cette fonction calcule l'espérance théorique des gains de J2 après la première manche 
 * en fonction des cartes dans la main de J1 et des stratégies des deux joueuses
 *
 * @param i la première carte dans la main de J1
 * @param j la seconde carte dans la main de J1
 * @param p_1 la stratégie de J1
 * @param q_1 la stratégie de J2
 * @return l'espérance théorique de G2
 */


double P_G1_J2_mixte(int i, int j, int p_1, int q_1){
    double e = 0.0;

    int cartes[4] = {0,2,2,2}; //on crée un tableau qui contient le nombre de cartes restantes qui ont pour valeur l'indice dans le tableau (par exemple, il y a 2 cartes de valeur 2)
    cartes[i]--;    //on supprime les cartes dans la main de J1 du tableau des cartes restantes
    cartes[j]--;

    double** main2 = malloc(3*sizeof(double*)); //on crée un tableau de tableaux pour stocker les probabilités des mains possibles de J2
    for (int k = 0; k < 3; k++){
        main2[k] = malloc(3*sizeof(double));
    }

    main2 = P_approx_2_1(i,j,10000);

    for (int i2 = 1; i2 <= 3; i2++){    //on parcourt toutes les mains possibles
        for (int j2 = i2; j2 <=3; j2++){
            double prob = main2[i2-1][j2-1]; //on récupère la probabilité de la main courante

            int carte_j1;   //on choisit quelle carte J1 va jouer
            if (p_1 == 0)
                carte_j1 = i;
            else carte_j1 = j;

            int carte_j2;   //on choisit quelle carte J2 va jouer
            if (q_1 == 0)
                carte_j2 = i2;
            else carte_j2 = j2;

            int gain2;    //on calcule le gain de J2
            
            if (q_1 == 0 && carte_j1 > carte_j2)
                gain2 = 1;
            else if (q_1 == 1 && carte_j1 < carte_j2)
                gain2 = 1;
            else gain2 = 0;

            
            e += prob * gain2;
        }
    }

    //on libère la mémoire allouée
    for (int k=0; k<3; k++){
        free(main2[k]);
    }
    free(main2);

    return e;
}


/**
 * @brief Calcule la meilleure réponse de J1 étant donnée la stratégie de J2
 * 
 * @param i la première carte dans la main de J1
 * @param j la seconde carte dans la main de J1
 * @param q_1 la stratégie de J2
 * @return la meilleure stratégie p_1 pour J1
 */

int best_response_J1(int i, int j, int q_1) {
    double e0 = E_G1_J1_mixte(i, j, 0, q_1);    //espérance pour p_1 = 0
    
    double e1 = E_G1_J1_mixte(i, j, 1, q_1);    //espérence pour p_1 = 1

    return (e0 >= e1) ? 0 : 1;
}

/**
 * @brief Calcule la meilleure réponse de J2 étant donnée la stratégie de J1
 * 
 * @param i la première carte dans la main de J2
 * @param j la seconde carte dans la main de J2
 * @param p_1 la stratégie de J1
 * @return la meilleure stratégie q_1 pour J2
 */
int best_response_J2(int i, int j, int p_1) {
    double e0 = P_G1_J2_mixte(i, j, p_1, 0);    //espérence pour q_1 = 0
    
    double e1 = P_G1_J2_mixte(i, j, p_1, 1);    //espérence pour q_1 = 1
    
    return (e0 >= e1) ? 0 : 1;
}

/**
 * @brief Calcule l'équilibre de Nash pour le jeu
 * 
 * Cette fonction calcule l'équilibre de Nash pour le jeu. Elle renvoie les stratégies optimales pour J1 et J2.
 *
 * @param i la première carte dans la main de J1
 * @param j la seconde carte dans la main de J1
 * @return un tableau contenant les stratégies optimales pour J1 et J2
 */

 int* Nash(int i, int j) {
    static int result[2]; // tableau statique pour conserver les valeurs après la fin de la fonction
    int p0 = 0;  // la stratégie initiale de J1
    int q0 = 0;  // la stratégie initiale de J2
    int p1 = 1;
    int q1 = 1;
    
    while (p0 != p1 || q0 != q1) {
        p1 = p0;
        q1 = q0;
        
        p0 = best_response_J1(i, j, q1);
        q0 = best_response_J2(i, j, p0);
        
    }
    
    result[0] = p0;
    result[1] = q0;
    
    return result;
}
