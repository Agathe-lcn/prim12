#include <stdio.h>
#include <stdlib.h>
#include "board.h"

struct Board{
    int nb_team;
    player** t;
    int* nb_player;
    card* cmdc; //cartes mises de côté
    int* score;
    int nb_card;
}

board create(){
    board b = malloc(sizeof(struct Board));

    b->cmdc = NULL;
    b->nb_cartes = 0;

    b->score = NULL;
    b->t = NULL;
    b->nb_team = 0;
    b->nb_player = NULL;
    // le nombre d'équipe est null pour l'instant donc je n'alloue pas de mémoire pour le score
    return b;
}

void free_board(board b){
    free(b->cmdc);
    free(b);
}

void add_team(board b){
    b->nb_team++;

    int* n_score = malloc((b->nb_team+1)*sizeof(int));
    for(int i = 0; i<(b->nb_team-1); i++){
        n_score[i] = b->score[i]; 
    }
    n_score[b->nb_team-1] = 0;
    free(b->score);
    b->score = n_score;

    team* n_t = malloc((b->nb_team+1)*sizeof(team));
    if (nb_team !=1){
        for(int i =0; i<(b->nb_team-1); i++){
            n_t[i] = b->t[i]
        }
    }
    n_t[b->nb_team-1] = NULL;
    free(b->t);
    b->t = n_t;
}

int get_number_of_teams(board b){
    return b->nb_teams;
}

int add_player_to_team(board b, int team_id, player p){
    assert(team_id >= 0);
    assert(team_id < nb_team);
    //l'index de la joueuse est son index dans le tableau
 
    if( b->team[team_id] == NULL ){
        b-
    }
}

int get_number_of_players_in_team(board b, int team_id){
    return b->nb_player[team_id];
}

player get_player(board b, int team_id, int player_index){
    return b->t[team_id][player_index];
}

int get_score_of_team(board b, int team_id){
    return b->score[team_id];
}

void set_score_of_team(board b, int team_id, int n_score){
    b->score[team_id] = n_score;
}

void add_out_of_game_card(board b, card c){
    assert(team_id >= 0);
    assert(team_id < nb_team);
    card* n_card = malloc((b->nb_card+1)*sizeof(card));
    if(b->nb_card != 0){
        for(int i =0; i<b->nb_card; i++){
            n_card[i] = card[i];
        }
    }
    n_card[nb_card] = c;
    b->nb_card++;
}

int get_number_of_out_of_game_cards(board b){
    return b->nb_card;
}

card get_out_of_game_card(board b, int card_index){
    
}

