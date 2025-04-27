#include "../TâcheC10/tache_C10.c"


/**
 * @brief fonction qui écrit dans le fichier c11.txt les données nécéssaires pour la tâche C11
 */

 int main(){
    FILE *fd1 = fopen("c11_partie1.txt", "w");

    if (!fd1){
        printf("Erreur d'ouverture du fichier c11_partie1.txt\n");
        exit(0);
    }

    fprintf(fd1, "(i',j');P_approx_2(n);P_approx_2_alter(n)\n");

    int n = 50000; //nombre de tirages
    double** approx_2 = P_approx_2(n); //matrice de probabilités des mains possibles pour J2
    double** approx_2_alter = P_approx_2_alter(n); //matrice de probabilités des mains possibles pour J2
    for (int j=0; j<3; j++){
        for (int i = 0; i<=j; i++){
            fprintf(fd1, "(%d,%d);%lf;%lf\n",i+1,j+1, approx_2[i][j], approx_2_alter[i][j]);
        }
    }
    
    fclose(fd1); //fermeture du fichier c11_partie1.txt
    free(approx_2); //libération de la mémoire allouée pour la matrice de probabilités des mains possibles pour J2
    free(approx_2_alter); //libération de la mémoire allouée pour la matrice de probabilités des mains possibles pour J2

    FILE *fd2 = fopen("c11_partie2.txt", "w");

    if (!fd2){
        printf("Erreur d'ouverture du fichier c11_partie2.txt\n");
        exit(0);
    }

    fprintf(fd2, "n;P_approx_2_main(2,3,n);P_approx_2_main_alter(2,3,n)\n");

    for (int n = 1; n <= 100000; n += 500){
        double P_approx_2_2_3 = P_approx_2_main(2,3,n); //probabilité d'obtenir la main (2,3) pour J2
        double P_approx_2_alter_2_3 = P_approx_2_main_alter(2,3,n); //probabilité d'obtenir la main (2,3) pour J2
        fprintf(fd2, "%d;%lf;%lf\n",n,P_approx_2_2_3,P_approx_2_alter_2_3);
    }

    fclose(fd2); //fermeture du fichier c11_partie2.txt
    return 0; //retourne 0 pour indiquer que le programme s'est bien terminé
 }
 