#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "tache_C6.c"

/**
 * @brief Simule une première manche avec stratégies mixtes.
 * 
 * @param i    première carte de J1
 * @param j    deuxième carte de J1
 * @param p_1  1 si J1 parie Victoire, sinon 0
 * @param q_1  1 si J2 parie Victoire, sinon 0
 * @return  gains simulés au premier tour sachant i,j, p_1, q_1
 */
int* manche_1(int i,int j, int p_1, int q_1){

    // tableau des gains qui sera retourné
    int* gain = malloc(2*sizeof(int));
    gain[0] = 0; 
    gain[1] = 0;
    //main du joueur 2 
    int* main2 = main_J2(i,j);
    // cartes qui seront jouées par chaque équipe en fonction des paris 
    int carte_J1, carte_J2;;

    // Choix des cartes en fonction des paris
    int carte1 = (p_1 == 1 ? j : i);
    int carte2 = (q_1 == 1 ? main2[1] : main2[0]);

    //Attribution des points
    if (carte_J1 > carte_J2) {
        // Victoire équipe J1
        if (p_1 == 1) gain[0]++; // J1 a parié V
        if (q_1 == 0) gain[1]++; // J2 a parié D
    } 
    else if (carte_J1 < carte_J2) {
        // Victoire équipe J2
        if (p_1 == 0) gain[0]++; // J1 a parié D
        if (q_1 == 1) gain[1]++; // J2 a parié V
    }
    free(main2);
    //printf("manche_1\n gain[0] = %d    gain[1] = %d\n", gain[0], gain[1]);
    return gain;
}

/**
 * @brief Approxime la distribution des gains (G1,G2) sur n simulations en stratégie pure.
 * 
 * @param i    carte i de J1
 * @param j    carte j de J1
 * @param p_1  pari du joueur 1
 * @param q_1  pari du Joueur 2
 * @param n    nombre de simulations
 * @return  fréquences de chaque gain possible (G1,G2)
 */
double** P_approx_G1(int i,int j,int p_1,int q_1,int n){
    // Initialisation du tableau 
    double** prop = malloc(2*sizeof(double*));
    for(int a = 0; a<2; a++){
        prop[a] = malloc(2*sizeof(double));
        for(int b=0; b<2; b++){
            prop[a][b] = 0.0;
        }
    }
    
    //On simule n manche_1 indépendantes
    int* gain;
    for(int k=0; k<n; k++){
        gain = manche_1(i,j,p_1, q_1);
        prop[gain[0]][gain[1]]++; //on incrémente la configuration de gain apparue
        free(gain);
    }

    /*Affichage
    printf("\n");
    for (int a=0; a<2; a++){
        for(int b=0; b<2; b++){
            printf("[%d][%d] = %lf  ",a,b,prop[a][b]);
        }
        printf("\n");
    }
    */
    return prop;
}


/**
 * @brief Espérance du gain du joueur 1 en stratégie pure.
 * * 
 * @param i    carte i de J1
 * @param j    carte j de J1
 * @param p_1  pari du joueur 1
 * @param q_1  pari du Joueur 2
 * @param n    nombre de simulations
 * @return  Espérance du gain du joueur 1
 */
double E_approx_G1_J1(int i,int j,int p_1,int q_1,int n){
    double** prop = P_approx_G1(i,j,p_1,q_1,n);
    double res = (prop[1][0] + prop[1][1])/(double)n;

    //on libère la place en mémoire
    for(int a=0; a<2; a++) {
        free(prop[a]);
    }
    free(prop);

    return res;
}

/**
 * @brief Espérance du gain du joueur 2 en stratégie pure.
 * * 
 * @param i    carte i de J1
 * @param j    carte j de J1
 * @param p_1  pari du joueur 1
 * @param q_1  pari du Joueur 2
 * @param n    nombre de simulations
 * @return  Espérance du gain du joueur 2
 */
double E_approx_G1_J2(int i, int j,int p_1, int q_1,int n){
    double** prop = P_approx_G1(i,j,p_1,q_1,n);
    double res = (prop[0][1] + prop[1][1])/(double)n;

    //on libère la place en mémoire
    for(int a=0; a<2; a++) {
        free(prop[a]);
    }
    free(prop);

    return res;
}

int main(){
    srand((unsigned)time(NULL));
    int i = 2;
    int j = 3;
    int p_1 = 1;
    int q_1 = 0;
    int n = 1000;

    printf("espérance de la Joueuse 1 : %lf \n", E_approx_G1_J1(i,j,p_1,q_1,n));
    printf("espérance de la Joueuse 2 : %lf \n", E_approx_G1_J2(i,j,p_1,q_1,n));
    
    return 0;
}