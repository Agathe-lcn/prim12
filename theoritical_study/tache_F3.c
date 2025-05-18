#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "tache_C6.c"


int* manche_1(int i,int j, int p_1, int q_1){

    // tableau des gains qui sera retourné
    int* gain = malloc(2*sizeof(int));
    gain[0] = 0; 
    gain[1] = 0;
    //main du joueur 2 
    int* main2 = main_J2(i,j);
    //printf("main2 = (%d,%d)\n",main2[0],main2[1]);
    // cartes qui seront jouées par chaque équipe en fonction des paris 
    int carte_J1, carte_J2;;

    //si le joueur 1 a parié défaite, il jouera sa carte la plus basse et inversement 
    if (p_1 == 0){
        carte_J1 = i;
    }
    else{
        carte_J1 = j;
    }

    //il en est de même pour le joueur 2
    if (q_1 == 0){
        carte_J2 = main2[0];
    }
    else{
        carte_J2 = main2[1];
    }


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

    printf("\n");
    for (int a=0; a<2; a++){
        for(int b=0; b<2; b++){
            printf("[%d][%d] = %lf  ",a,b,prop[a][b]);
        }
        printf("\n");
    }

    return prop;
}


double E_approx_G1_J1(int i,int j,int p_1,int q_1,int n){
    double** prop = P_approx_G1(i,j,p_1,q_1,n);
    double res = (prop[1][0] + prop[1][1])/(double)n;

    for(int a=0; a<2; a++) {
        free(prop[a]);
    }
    free(prop);

    return res;
}

double E_approx_G1_J2(int i, int j,int p_1, int q_1,int n){
    double** prop = P_approx_G1(i,j,p_1,q_1,n);
    double res = (prop[0][1] + prop[1][1])/(double)n;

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
    
}