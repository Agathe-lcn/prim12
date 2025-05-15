#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "tache_C3.c"
// le dernier include permet de bénéficier de la fonction distrib

/**
 * @brief Génère la main du joueur J2 conditionnellement à la main du joueur J1.
 * 
 * Cette fonction crée une pioche de 4 cartes en fonction des cartes retirées pour J1,
 * puis tire deux cartes pour J2 à partir de cette pioche.
 *
 * @param i Carte du joueur J1 pour la première position.
 * @param j Carte du joueur J1 pour la deuxième position.
 * @return Un tableau de deux entiers représentant la main de J2 (deux cartes tirées).
 */
int* main_J2(int i, int j){

    //permet d'obtenir le nombre de carte de chaque valeur +1
    int k1 = 2; 
    int k2 = 2;
    int k3 = 2;

    // Mise à jour des compteurs de cartes en fonction des cartes de J1
    switch( i ){
        case 1 : k1-- ; break;
        case 2 : k2-- ; break;
        case 3 : k3-- ; break;
    }
    switch( j ){
        case 1 : k1-- ; break;
        case 2 : k2-- ; break;
        case 3 : k3-- ; break;
    }
    
    // Création de la pioche restante avec 4 cartes 
    //(2 cartes ont été piochées donc il en reste 4)
    int* pioche = malloc(4*sizeof(int));
    for (int k = 0; k<4; k++){
        if(k1>0){
            pioche[k] = 1;
            k1--;
        }
        else if(k2>0){
            pioche[k] = 2;
            k2--;
        }
        else{
            pioche[k] = 3;
        }
    }

    // Distribution de deux cartes pour J2
    int* main = distrib(pioche, 4);

    // Tri des cartes pour J2 (ordre croissant)
    if(main[0]>main[1]){
        main[0] = main[0] + main[1];
        main[1] = main[0] - main[1];
        main[0] = main[0] - main[1];
    }

    // Libération de la mémoire allouée pour la pioche
    return main;
}

/**
 * @brief Estime la probabilité d'obtenir la main (i1, j1) pour J2, conditionnellement à la main (i, j) pour J1.
 * 
 * Cette fonction effectue `n` simulations indépendantes de la main de J2, donnée la main de J1,
 * et calcule la proportion de fois où J2 obtient la main (i1, j1).
 *
 * @param i1 Valeur de la première carte de la main de J2 à vérifier.
 * @param j1 Valeur de la deuxième carte de la main de J2 à vérifier.
 * @param i Valeur de la première carte de la main de J1.
 * @param j Valeur de la deuxième carte de la main de J1.
 * @param n Nombre de simulations indépendantes.
 * @return La proportion d'occurrences de la main (i1, j1) dans les `n` simulations.
 */
double P_approx_2_1_main(int i1, int j1, int i, int j, int n){
    int nb = 0;
    int* main;

    // Effectuer n simulations indépendantes
    for (int k=0; k<n; k++){
        main = main_J2(i,j);
        if (main[0] == i1 && main[1] == j1){
            nb++;
        }
        free(main);
    }

    // Retourner la probabilité estimée
    return (double)nb/(double)n;
}

/**
 * @brief Estime les probabilités des différentes mains possibles pour J2, conditionnellement à la main (i, j) pour J1.
 * 
 * Cette fonction effectue `n` simulations indépendantes de la main de J2 et calcule la probabilité
 * de chaque main possible de J2 (i', j') sur la base de ces simulations.
 *
 * @param i Valeur de la première carte de la main de J1.
 * @param j Valeur de la deuxième carte de la main de J1.
 * @param n Nombre de simulations indépendantes.
 * @return Une matrice 3x3 contenant les probabilités des différentes mains de J2.
 */
double** P_approx_2_1(int i, int j, int n){
    // Allocation de la matrice des probabilités
    double** approx = malloc (3*sizeof(double*));
    for(int k = 0; k<3; k++){
        approx[k] = malloc(3*sizeof(double));
        for(int l =0; l<3; l++){
            approx[k][l] = 0;
        }
    }

    int* main;

    // Effectuer n simulations indépendantes
    for (int k=0; k<n; k++){
        main = main_J2(i,j);
        approx[main[0]-1][main[1]-1]++;
    }

    // Normalisation des résultats pour obtenir des probabilités
    for(int k = 0; k<3; k++){
        for(int l =0; l<3; l++){
            approx[k][l] = (double)approx[k][l]/(double)n;
        }
    }

    // Retourner la matrice des probabilités
    return approx;
}

/**
 * @brief Permet d'écrire dans le fichier a.txt les données nécessaires pour la tache C.7
 * @warning Le main est ici mis en commentaire car, dans les include, 
 * il y a le fichier tache_C3.c qui contient égalment un main, 
 * ce dernier ne peut donc pas être redéfini 
*/
/*
int main(int argc, char * argv[]){
    srand(time(NULL));
    FILE * fd = fopen("./a.txt", "w");
    if ( fd == NULL ) {
        printf( "Cannot open file %s\n", argv[0] );
        exit( 0 );
    }
    for(int i=1; i<100000; i++){
        double approx = P_approx_2_1_main(2, 3, 1, 2, i);
        fprintf(fd,"%d;%lf\n",i, approx);
    }
    fclose(fd);
    return 0;
}
*/



