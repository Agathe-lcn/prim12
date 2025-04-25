#include <stdio.h>
#include <stdlib.h>
#include "tache_C9.c"


/**
 * @brief Calcule la probabilité approximative modifiée pour une main donnée.
 * Cette fonction calcule la probabilité pour une main donnée en utilisant 
 * les fonctions P_approx_1_main et P_approx_2_1_main. La probabilité totale est 
 * calculée par une somme de produits de probabilités individuelles.
 * @param i1 Index de la première carte de la main de J2.
 * @param j1 Index de la deuxième carte de la main de J2.
 * @param n Nombre total de simulations.
 * @return La probabilité approximative modifiée.
 */
double P_approx_2_main_alter(int i1, int j1, int n){
    double res = 0;
    for (int j = 0; j<3; j++){
        for(int i =0; i<=j; i++){
             res += P_approx_1_main(i,j,n)*P_approx_2_1_main(i1,j1,i,j,n);
        }
    }
    return res;
}

/**
 * @brief Calcule la matrice des probabilités approximatives pour chaque main.
 * Cette fonction utilise la fonction P_approx_2_1 pour chaque combinaison de cartes 
 * et applique la formule des probabilités totales pour déterminer la proportion de 
 * chaque main obtenue par le joueur 2.
 * @param n Nombre total de simulations.
 * @return Une matrice 3x3 des probabilités approximatives pour chaque main.
 */

double** P_approx_2_alter(int n){

    // Allocation de la matrice des probabilités
    double** approx = malloc (3*sizeof(double*));
    for(int k = 0; k<3; k++){
        approx[k] = malloc(3*sizeof(double));
        for(int l =0; l<3; l++){
            approx[k][l] = 0;
        }
    }

    double** P;
    double f;

    //i et j corespondent à la main du joueur 1
    for(int j=0; j<3; j++){
        for (int i = 0; i<=j; i++){
            P = P_approx_2_1(i,j,n);
            // f est calculé à partir du résultat de la tache c2, 
            // il correspond à la probabilité que i,j soit tiré pour le joueur 1
            if (i == j){ 
                f=1.0/15;
            }
            else{
                f=4.0/15;
            }
            for(int j1=0; j1<3; j1++){
                for (int i1 = 0; i1<=j1; i1++){
                    approx[i1][j1] += P[i1][j1]*f;
                }
            }
        }
    }
    return approx;

}

int main(){

    int n = 50000;

    double** approx_2 = P_approx_2(n);
    for(int j=0; j<3; j++){
        for (int i = 0; i<=j; i++){
            printf("P_approx_2 (%d,%d)= %lf \n",i+1,j+1, approx_2[i][j]);
        }
    }

    // Libération de la mémoire allouée
    for (int i = 0; i < 3; i++) {
        free(approx_2[i]);
    }
    free(approx_2);

    double** approx_2_alter = P_approx_2_alter(n);
    for(int j=0; j<3; j++){
        for (int i = 0; i<=j; i++){
            printf("P_approx_2_alter (%d,%d)= %lf \n",i+1,j+1, approx_2_alter[i][j]);
        }//je mets i+1 et j+1 car les cartes vont de 1 à 3 et pas de 0 à 2
    }
    
    // Libération de la mémoire allouée
    for (int i = 0; i < 3; i++) {
        free(approx_2_alter[i]);
    }
    free(approx_2_alter);

    return 0;

    
}