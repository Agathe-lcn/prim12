#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "tache_C6.c"


int manche_1(i,j, p_1, q_1){
    int gain[2] = {0,0};
    int* main2 = main_J2(i,j);
    int carte_J1, carte_J2;;
    if (p_1 == 0){
        carte_J1 = i;
    }
    else{
        carte_J1 = j;
    }
    if (q_1 == 0){
        carte_J2 = main2[0];
    }
    else{
        carte_J1 = main2[0];
    }
    if(p_1 == 0){
        if (carte_J1<carte_J2){
            gain[0]++;
        }
    }
    else{
        if (carte_J1>carte_J2){
            gain[0]++;
        }
    }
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