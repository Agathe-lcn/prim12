#include "../include/board.h"
#include "../include/player.h"
#include "../include/card.h"
#include "../include/interface.h"
#include "../src/main.c"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NB_EQUIPES 2
#define NB_JOUEUSES_EQUIPE 2
#define NB_TOURS 3

/**
* \brief simule une partie du jeu
* \details une joueuse utilise la méthode probabiliste tandis que les 3 autres utilisent la méthode aggressive 
* \param n le nombre de cartes par joueuses
* \return 1 si l'équipe avec la joueuse qui utilise la méthode probabiliste gagne, 0 sinon */

int partie(int n){
    board plateau = create_board(); //on crée un plateau initialement vide
    player players[NB_EQUIPES][NB_JOUEUSES_EQUIPE]; //on déclare un tableau de joueuses

    for (int i=0; i < NB_EQUIPES; i++){
        add_team(plateau);
        for (int j=0; j<NB_JOUEUSES_EQUIPE; j++){
            players[i][j] = create_player();    //on crée les joueuses
            add_player_to_team(plateau,i,players[i][j]);    //on les ajoute dans le tableau de joueuses
            for (int k=0; k<n;k++){
                card c = create_card();
                set_value(c, rand() % 2 + 1);   //on attribue à chaque carte une valeur égale à 1 ou 2
                add_card_to_hand(players[i][j],c);  //on ajoute la carte à la main du joueur
            }
        }
    }

    for (int tour = 0; tour < NB_TOURS; tour++) {
        for (int i = 0; i < NB_EQUIPES; i++) {
            for (int j = 0; j < NB_JOUEUSES_EQUIPE; j++) {
                if (i == 0 && j == 0) {
                    set_slate(players[i][j],probabiliste[i][j]);  //cette joueuse utilise la méthose probabiliste
                } else {
                    set_slate(players[i][j], aggressive[i][j]);   //toutes les autres joueuses utilisent la méthode aggressive
                }
                card c = ask_card(players[i][j]);
                play_card(players[i][j], c);
                remove_card_from_hand(players[i][j], c);
            }
        }
    }

    int s0 = sum_played_cards(plateau,0);   //on additionne la valeur des cartes jouées par l'équipe 0
    int s1 = sum_played_cards(plateau,1);   //on additionne la valeur des cartes jouéees par l'équipe 1
    apply_points(plateau,players,s0,s1);    //on donne un point supplémentaire à l'équipe gagnante

    int score0 = get_score_of_team(plateau, 0); 
    int score1 = get_score_of_team(plateau, 1);

    for (int i = 0; i<NB_EQUIPES; i++){
        for (int j=0; j<NB_JOUEUSES_EQUIPE; j++){
            free_player(players[t][p]);
        }
    }
    free_board(plateau);

    return score0 > score1; //on retourne 1 si l'équipe 0 a gagné le jeu et 0 sinon 
}


int main(){
    srand(time(NULL));  //on initialise le générateur

    for (int nb_cartes =2; nb_cartes <=10; nb_cartes++){
        clock_t debut = clock();    //on enregistre l'heure au début du test
        int victoires0 = 0;
        for (int i=0; i<NB_TOURS; i++){
            victoires0 += partie(nb_cartes) //on compte le nombre de victoires de l'équipe avec la joueuse qui a utilisé la méthode probabiliste
        }
        clock_t fin = clock();  //on enreigstre l'heure à la fin du test
        double durée = (double)(fin-debut) / CLOCK_PER_SEC * 1000;
    }

    return EXIT_SUCCESS;
}