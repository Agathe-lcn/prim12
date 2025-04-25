#include "../../src/board.c"
#include "../../src/player.c"
#include "../../src/card.c"
#include "../../src/interface.c"
#include "probabiliste.c"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NB_EQUIPES 2
#define NB_JOUEUSES_EQUIPE 2
#define NB_CARTES 5

/**
*\brief calcule la somme des valeurs des cartes jouees sur la table
*\param p la joueuse qui joue les cartes en question
*/

int sum_played_cards_2(board b, int team_id){
    int sum = 0;
    int nb_players = get_number_of_players_in_team(b, team_id);
    for (int i = 0; i <nb_players ; i++){
        player p = get_player(b, team_id, i);
        int n = get_number_of_played_cards(p);
        for (int j = 0; j < n; j++) {
            card c = get_played_card(p, j);
            sum += get_value(c);
        }
    }
    return sum;
}

/**
*\brief evalue qui gagne le point
*\param p1, p2, b, s1, s2 considere le jeu des joueuses pour donner le point
*/
void apply_points_2(board b, player players[NB_EQUIPES][NB_JOUEUSES_EQUIPE], int s0, int s1) {

    if(s0 != s1){
    int winning_team = (s0 > s1) ? 0 : 1;
    int losing_team = 1 - winning_team;

    for (int i = 0; i < NB_JOUEUSES_EQUIPE; i++) {
        if (get_slate(players[winning_team][i]) == 1) {
            int current = get_score_of_team(b, winning_team);
            set_score_of_team(b, winning_team, current + 1);
        }
        if (get_slate(players[losing_team][i]) == 0) {
            int current = get_score_of_team(b, losing_team);
            set_score_of_team(b, losing_team, current + 1);
        }
    }
}
}

/**
 * \brief libère toutes les cartes de la main d'une joueuse
 * \param p la joueuse dont on veut libérer les cartes
 * \details cette fonction libère toutes les cartes de la main d'une joueuse en les retirant de sa main et en les libérant
 */

 void free_all_cards_2(player p){
    while (p ->nb_cartes_main > 0){
        card c = get_card_in_hand(p, 0); //on libère les cartes de la main de chaque joueuse
        remove_card_from_hand(p, c); //on les enlève de la main
        free_card(c);
    }
}


/**
 * \brief libère toutes les cartes jouées par une joueuse
 * \param p la joueuse dont on veut libérer les cartes
 * \details cette fonction libère toutes les cartes jouées par une joueuse en les retirant de sa main et en les libérant
 */

 void free_all_card_2(player p){
    while (p ->nb_cartes_table > 0){
        card c = get_played_card(p, 0); //on libère les cartes jouées par chaque joueuse
        remove_played_card(p, c); //on les enlève de la main
        free_card(c);
    }
}


/**
* \brief simule une partie du jeu
* \details une joueuse utilise la méthode probabiliste tandis que les 3 autres utilisent la méthode agressive 
* \param n le nombre de tours par partie
* \return 1 si l'équipe avec la joueuse qui utilise la méthode probabiliste gagne, 0 sinon */

int partie_2(int n){
    board plateau = create_board(); //on crée un plateau initialement vide
    player players[NB_EQUIPES][NB_JOUEUSES_EQUIPE]; //on déclare un tableau de joueuses

    for (int i=0; i < NB_EQUIPES; i++){
        add_team(plateau);
        for (int j=0; j<NB_JOUEUSES_EQUIPE; j++){
            players[i][j] = create_player();    //on crée les joueuses
            add_player_to_team(plateau,i,players[i][j]);    //on les ajoute dans le tableau de joueuses
            for (int k=0; k<NB_CARTES;k++){
                card c = create_card();
                set_value(c, rand() % 2 + 1);   //on attribue à chaque carte une valeur égale à 1 ou 2
                add_card_to_hand(players[i][j],c);  //on ajoute la carte à la main du joueur
            }
        }
    }

    for (int tour = 0; tour < n; tour++) {
        for (int i = 0; i < NB_EQUIPES; i++) {
            for (int j = 0; j < NB_JOUEUSES_EQUIPE; j++) {
                if (i == 0 && j == 0) {
                    set_slate(players[i][j],probabiliste(players[i][j],plateau));  //cette joueuse utilise la méthose probabiliste
                } else {
                    set_slate(players[i][j], agressive(players[i][j],plateau));   //toutes les autres joueuses utilisent la méthode agressive
                }
            }
        }
    }

    int s0 = sum_played_cards_2(plateau,0);   //on additionne la valeur des cartes jouées par l'équipe 0
    int s1 = sum_played_cards_2(plateau,1);   //on additionne la valeur des cartes jouéees par l'équipe 1
    apply_points_2(plateau,players,s0,s1);    //on donne un point supplémentaire à l'équipe gagnante

    int score0 = get_score_of_team(plateau, 0); 
    int score1 = get_score_of_team(plateau, 1);

    for (int i = 0; i<NB_EQUIPES; i++){
        for (int j=0; j<NB_JOUEUSES_EQUIPE; j++){
            free_all_cards_2(players[i][j]); //on libère toutes les cartes de la main de chaque joueuse
            free_all_card_2(players[i][j]); //on libère toutes les cartes jouées par chaque joueuse
            free_player(players[i][j]); //on libère chaque joueuse
        }
    }
    free_board(plateau);

    return score0 > score1; //on retourne 1 si l'équipe 0 a gagné le jeu et 0 sinon 
}

void afficher_resultats_2(int nb_parties, int victoires, double duree) {
    printf("| %-10d | %-15d | %-20.4f |\n", 
           nb_parties, 
           victoires, 
           duree);
}


int main_2(){
    srand(time(NULL));  //on initialise le générateur

    for (int nb_parties = 3; nb_parties <=20; nb_parties++){
        clock_t debut = clock();    //on enregistre l'heure au début du test
        int victoires0 = 0;
        for (int i=0; i<nb_parties; i++){
            victoires0 += partie_2(nb_parties); //on compte le nombre de victoires de l'équipe avec la joueuse qui a utilisé la méthode probabiliste
        }
        clock_t fin = clock();  //on enreigstre l'heure à la fin du test
        double duree = (double)(fin-debut) / CLOCKS_PER_SEC * 1000;

        afficher_resultats_2(nb_parties, victoires0, duree);
    }

    return EXIT_SUCCESS;
}