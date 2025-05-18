#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "tache_C6.c"   // contient main_J2(i,j)

/**
 * @brief Simule une première manche avec stratégies mixtes.
 * 
 * @param i    première carte de J1
 * @param j    deuxième carte de J1
 * @param p1   probabilité que J1 parie Victoire
 * @param q1   probabilité que J2 parie Victoire
 * @return  tableau des gains
 */
int* manche_1_mixte(int i, int j, double p_1, double q_1) {
    int* gain = malloc(2 * sizeof(int));
    gain[0] = gain[1] = 0;
    int* main2 = main_J2(i, j);

    // Tirage aléatoire des paris selon les stratégies mixtes
    int bet1 = ( (double)rand() / RAND_MAX < p_1 ) ? 1 : 0;
    int bet2 = ( (double)rand() / RAND_MAX < q_1 ) ? 1 : 0;

    // Choix des cartes en fonction des paris
    int carte1 = (bet1 ? j : i);
    int carte2 = (bet2 ? main2[1] : main2[0]);

     //Attribution des points
     if (carte1 > carte2) {
        // Victoire équipe J1
        if (bet1 == 1) gain[0]++; // J1 a parié V
        if (bet2 == 0) gain[1]++; // J2 a parié D
    } 
    else if (carte1 < carte2) {
        // Victoire équipe J2
        if (bet1 == 0) gain[0]++; // J1 a parié D
        if (bet2 == 1) gain[1]++; // J2 a parié V
    }

    free(main2);
    return gain;
}

/**
 * @brief Approxime la distribution des gains (G1,G2) sur n simulations en stratégie mixte.
 * 
 * @param i    carte i de J1
 * @param j    carte j de J1
 * @param p1   probabilité que J1 parie V
 * @param q1   probabilité que J2 parie V
 * @param n    nombre de simulations
 * @return  fréquences de chaque gain possible (G1,G2)
 */
double** P_approx_G1_mixte(int i, int j, double p1, double q1, int n) {
    // Initialisation du tableau 
    double** prop = malloc(2 * sizeof(double*));
    for (int a = 0; a < 2; a++) {
        prop[a] = malloc(2 * sizeof(double));
        for (int b = 0; b < 2; b++) prop[a][b] = 0.0;
    }

    //On simule n manche_1 indépendantes
    int* gain;
    for (int k = 0; k < n; k++) {
        gain = manche_1_mixte(i, j, p1, q1);
        prop[gain[0]][gain[1]]++;//on incrémente la configuration de gain apparue
        free(gain);
    }

    return prop;
}

/**
 * @brief Espérance du gain du joueur 1 en stratégie mixte.
 * * 
 * @param i    carte i de J1
 * @param j    carte j de J1
 * @param p_1  probabilité que le joueur 1 parie Victoire
 * @param q_1  probabilité que le Joueur 2 parie Victoire
 * @param n    nombre de simulations
 * @return  Espérance du gain du joueur 1
 */
double E_approx_G1_J1_mixte(int i, int j, double p1, double q1, int n) {
    double** prop = P_approx_G1_mixte(i, j, p1, q1, n);
    double esp = (prop[1][0] + prop[1][1])/(double)n;

    //on libère la place en mémoire
    for(int a=0; a<2; a++) {
        free(prop[a]);
    }
    free(prop);
    
    return esp;
}

/**
 * @brief Espérance du gain du joueur 2 en stratégie mixte.
 * * 
 * @param i    carte i de J1
 * @param j    carte j de J1
 * @param p_1  probabilité que le joueur 1 parie Victoire
 * @param q_1  probabilité que le Joueur 2 parie Victoire
 * @param n    nombre de simulations
 * @return  Espérance du gain du joueur 2
 */
double E_approx_G1_J2_mixte(int i, int j, double p1, double q1, int n) {
    double** prop = P_approx_G1_mixte(i, j, p1, q1, n);
    double esp = (prop[0][1] + prop[1][1])/(double)n;
    
    //on libère la place en mémoire
    for(int a=0; a<2; a++) {
        free(prop[a]);
    }
    free(prop);
    
    return esp;
}

int main() {
    srand((unsigned) time(NULL));
    int i = 2; 
    int j = 3;
    double p1 = 0.7;  // probabilité que J1 parie V
    double q1 = 0.3;  // probabilité que J2 parie V
    int n = 10000;

    double e1 = E_approx_G1_J1_mixte(i, j, p1, q1, n);
    double e2 = E_approx_G1_J2_mixte(i, j, p1, q1, n);

    printf("Espérance de gain de la Joueuse 1 (stratégie mixte) = %lf\n", e1);
    printf("Espérance de gain de la Joueuse 2 (stratégie mixte) = %lf\n", e2);

    return 0;
}
