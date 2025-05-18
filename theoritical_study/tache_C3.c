#include<stdlib.h>
#include<time.h>
#include<stdio.h>

/**
 * @brief distribue 2 cartes de manière aléatoire à partir d'une pioche
 * @details cette fonction tire 2 cartes de la pioche de manière aléatoire sans répétition, et retourne un tableau contenant ces 2 cartes
 * @param pioche un tableau d'entiers représentant les cartes disponibles dans la pioche
 * @param s la taille de la pioche
 * @return un tableau d'entiers de taille 2 contenant les 2 cartes tirées
 */

int* distrib(int *pioche, int s){

    //on tire aléatoirement et uniformément l'indice de la première carte
    int indice_1 = rand() % s;

    //on tire la carte associée
    int carte_1 = pioche[indice_1];

    //on la retire de la pioche
    int *pioche2 = malloc((s-1)*sizeof(int));
    int ind = 0;
    for (int i = 0; i < s; i++){    
        if (i != indice_1){
            pioche2[ind] = pioche[i];
            ind ++;
        }
    }

    //on réitère pour tirer la 2e carte

    int indice_2 = rand() % (s-1);
    int carte_2 = pioche2[indice_2];

    int *resultat = malloc(2 * sizeof(int));    //on stocke les deux cartes tirées
    resultat[0] = carte_1;
    resultat[1] = carte_2;

    free(pioche2);  //on libère la mémoire

    return resultat;
}


/**
 * @brief génère la main de J1 
 * @details cette fonction initialise une pioche de 6 cartes, tire deux cartes aléatoires, et retourne la main de J1 triée dans l'ordre croissant
 * @return un tableau d'entiers de taille 2 contenant les 2 cartes tirées et triées
 */

int* main_J1(){

    //on initialise la pioche
    int *pioche = malloc(6 * sizeof(int));
    for (int i = 0; i < 6; i++){
        pioche[i] = i/2 + 1;
    }

    //on distribue deux cartes à partir de la pioche
    int *main_1 = distrib(pioche,6);

    //si la 1ère carte est plus grande que la 2e, on les échange
    if (main_1[0] > main_1[1]){
        int temp1 = main_1[0];
        int temp2 = main_1[1];
        main_1[0] = temp2;
        main_1[1] = temp1;
    }

    free(pioche);   //on libère la mémoire

    return main_1;
}


/** 
 * @brief calcule la probabilité approximative d'obtenir une main (i,j) en tirant n mains
 * @details cette fonction simule n tirages de mains, et calcule la probabilité que la main tirée soit exactement égale à (i,j)
 * @param i la première carte de la main
 * @param j la deuxième carte de la main
 * @param n le nombre de tirages
 * @return la probabilité approximative d'obtenir la main (i,j)
 */

double P_approx_1_main(int i, int j, int n){

    int nb = 0; //compteur pour les occurences de la main (i,j)

    for (int k = 0; k < n; k++){
        int* main_1 = main_J1();    //on génère la main de J1
        if (main_1[0] == i && main_1[1] == j)   //si la main correspond à (i,j), on incrémente le compteur
            nb++;
        free(main_1);   //on libère la mémoire
    }

    return (double)nb/(double)n;    //on calcule et retourne la probabilité approximative
}


/**
 * @brief calcule la probabilité approximative pour toutes les combinaisons de cartes possibles
 * @details cette fonction simule n tirages de cartes, et calcule la probabilité pour toutes les combinaisons possibles de cartes
 * @param n le nombre de tirages
 * @return un tableau 3x3 contenant les probabilités approximatives pour chaque combinaison de cartes
 */

double** P_approx_1(int n){

    double** approx = malloc(3 * sizeof(double*));  //on alloue un tableau 3x3 pour stocker les résultats
    for (int i = 0; i < 3; i++){
        approx[i] = malloc(3 * sizeof(double));
    }
    
    int* main_1;

    for (int k = 0; k < n; k++){
        main_1 = main_J1(); //on génère une main aléatoire
        approx[main_1[0]-1][main_1[1]-1]++; //on incrémente le compteur pour cette combinaise de cartes
    }

    for (int i = 0; i<3;i++){
        for (int j=0; j<3; j++)
            approx[i][j] = (double)approx[i][j]/(double)n;  //on calcule les probabilités approximatives
    }

    return approx;
}

/**
 * @brief fonction principale du programme
 * @details cette fonction initialise le générateur de nombres aléatoires, appelle la fonction P_approx_1, et affiche les résultats
 * @return 0 pour indiquer que le programme s'est terminé avec succès
 */
/*
int main(){
    //on initialise le générateur
    srand(time(NULL));

    double** approx = P_approx_1(1000); //on caclcule la probabilité approximative pour 1000 tirages
    //on affiche les résultats
    printf("%lf, %lf, %lf, %lf, %lf, %lf \n", approx[0][0], approx[0][1], approx[0][2], approx[1][1], approx[1][2], approx[2][2]);

    return 0;
}
    */