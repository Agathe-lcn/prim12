#include <tache_C3.c>
#include <tache_C6.c>

int* main_J2(){

    int *main_j1 = main_J1();   //on récupère la main de J1
    int i = main_j1[0];
    int j = main_j1[1];

    int *main_j2 = main_j2(i,j); //on génère la main de J2

    free(main_j1); //on libère la mémoire de la main de J1

    return main_j2;
}