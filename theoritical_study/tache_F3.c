#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "tache_C6.c"


int manche_1(i,j, p_1, q_1){
    // tableau des gains qui sera retourné
    int gain[2] = {0,0};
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