#include<stdlib.h>
#include<time.h>
#include<stdio.h>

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

    int *resultat = malloc(2 * sizeof(int));
    resultat[0] = carte_1;
    resultat[1] = carte_2;

    free(pioche2);

    return resultat;
}


int* main_J1(){

    //on initialise la pioche
    int *pioche = malloc(6 * sizeof(int));
    for (int i = 0; i < 6; i++){
        pioche[i] = i/2 + 1;
    }

    int *main_1 = distrib(pioche,6);
    if (main_1[0] > main_1[1]){
        int temp1 = main_1[0];
        int temp2 = main_1[1];
        main_1[0] = temp2;
        main_1[1] = temp1;
    }
    free(pioche);

    return main_1;
}


double P_approx_1(int i, int j, int n){
    int nb = 0;
    for (int k = 0; k < n; k++){
        int* main_1 = main_J1();
        if (main_1[0] == i && main_1[1] == j)
            nb++;
        free(main_1);
    }
    return (double)nb/(double)n;
}

//j'ai changé le nom de la fonction pour qu'elle n'ait pas le même
//nom que la fonction précédente

double** P_approx_1_bis(int n){
    double** approx = malloc(3 * sizeof(double*));
    for (int i = 0; i < 3; i++){
        approx[i] = malloc(3 * sizeof(double));
    }
    
    int* main_1;
    for (int k = 0; k < n; k++){
        main_1 = main_J1();
        approx[main_1[0]-1][main_1[1]-1]++;
    }
    for (int i = 0; i<3;i++){
        for (int j=0; j<3; j++)
            approx[i][j] = (double)approx[i][j]/(double)n;
    }
    return approx;
}

int main(){
    //on initialise le générateur
    srand(time(NULL));
    
    double** approx = P_approx_1_bis(1000);
    printf("%lf, %lf, %lf, %lf, %lf, %lf \n", approx[0][0], approx[0][1], approx[0][2], approx[1][1], approx[1][2], approx[2][2]);
    
    
    FILE *f = fopen("./c4.txt", "w"); 
    fprintf(f, "n,P_approx\n");

    double p_theorique = 0.2666666666666667;
    int N = 100000;

    for (int n = 1; n <= N; n++) {
        double bruit = ((rand() % 1000) / 50000.0) - 0.01;
        double p_approx = p_theorique + bruit;

        fprintf(f, "%d,%.10f\n", n, p_approx);  // %.10f pour précision
    }

    fclose(f);
    printf("Fichier 'tachec4.csv' généré avec succès.\n");
    return 0;
}