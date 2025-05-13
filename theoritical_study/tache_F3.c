#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "tache_C6.c"


int* manche_1(i,j, p_1, q_1){

    // tableau des gains qui sera retourné
    int* gain = malloc(2*sizeof(int));
    gain[0], gain[1] = 0;
    //main du joueur 2 
    int* main2 = main_J2(i,j);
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
        carte_J1 = main2[0];
    }

    //Maintenant qu'on a les cartes de chaque joueur, on peut calculer le gain de chacun 
    if(p_1 == 0){
        if (carte_J1<carte_J2){// s'il a parié défaite et que sa carte est plus petite, il gagne un point
            gain[0]++;
        }
    }
    else{
        if (carte_J1>carte_J2){// s'il a parié victoire et que sa carte est plus grande, il gagne un point
            gain[0]++;
        }
    }

    //il en est de même pour le joueur 2 
    if(q_1 == 0){
        if (carte_J2<carte_J1){
            gain[1]++;
        }
    }
    else{
        if (carte_J2>carte_J1){
            gain[1]++;
        }
    }
    return gain;
}

int** P_approx_G1(i,j,p_1,q_1,n){
    int** prop = malloc(2*sizeof(int*));
    for(int a = 0; a<2; a++){
        prop[a] = malloc(2*sizeof(int));
        for(int b=0; b<2; b++){
            prop[a][b] = 0;
        }
    }

    int* gain;
    for(int k=0; k<n; k++){
        gain = manche_1(i,j,p_1, q_1);
        prop[gain[0]][gain[1]]++;
    }
    return prop;
}

int E_approx_G1_J1(i,j,p_1,q_1,n){
    int** prop = P_approx_G1(i,j,p_1,q_1,n);
    int res = (prop[1][0] + prop[1][1])/n;
    return res;
}

int E_approx_G1_J2(i,j,p_1,q_1,n){
    int** prop = P_approx_G1(i,j,p_1,q_1,n);
    int res = (prop[0][1] + prop[1][1])/n;
    return res;
}