#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <stdbool.h>
#include "board.h"
#include "player.h"
#include "card.h"
#include "interface.h"


#define NUM_PLAYERS 2
#define NUM_TURNS 3
#define JOUEUSE_1 0
#define JOUEUSE_2 1

/*Fonctions pour que le joueur arrete quand il veut*/

volatile sig_atomic_t quit_requested = 0;

void handle_signal (int sig){
    quit_requested = 1;
}

void setup_signal_handler(){
    struct sigaction sa;
    sa.sa_handler = handle_signal;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGINT, &sa, NULL);
}

/*fonction qui calcule la somme des valeurs des cartes jouees sur la table*/
int sum_played_cards(player p){
    int sum = 0;
    int n = get_number_of_played_cards(p);
    for (int i = 0; i <n ; i++){
        card c= get_played_card(p, i);
        sum += get_value(c);

    }
    return sum;
}

/*fonction qui decide qui gagne le point*/
void apply_points(board b, player p1, player p2, int s1, int s2){
    if (s1 > s2) {
        if (get_slate(p1) == 1) set_score_of_team(b, JOUEUSE_1, get_score_of_team(b, JOUEUSE_1) +1);
        if (get_slate(p2) == 0) set_score_of_team(b, JOUEUSE_2, get_score_of_team(b, JOUEUSE_2));
    }
    if (s1 < s2){
        if (get_slate(p1) == 0) set_score_of_team(b, JOUEUSE_1, get_score_of_team(b, JOUEUSE_1));
        if (get_slate(p2) == 1) set_score_of_team(b, JOUEUSE_2, get_score_of_team(b, JOUEUSE_2) +1);
    }
    else {
        display_message ("Il y a égalité donc aucun point attribué \n")
    }
}


int main(){
    setup_signal_handler();

    board b = create_board();
    add_team(b); 
    add_team(b);

    player j1 = create_player();
    player j2 = create_player();

    add_player_to_team (0, JOUEUSE_1, joueuse1);
    add_player_to_team (1, JOUEUSE_2, joueuse2);

    //Distribution cartes 
    for (int i = 0; i < 5; i ++){
        card c1= create_card();
        set_value(c1, rand() %10 +1);
        add_card_to_hand(joueuse1, c1);

        card c2 = create_card();
        set_value (c2, rand() %10 + 1); 
        add_card_to_hand(joueuse2, c2);
    }

    for(int tour=0; tour < NUM_TURNS && !quit_requested; tour ++){
        display_board(b);

        int pari1 = ask_gamble(joueuse1); 
        int pari2 = ask_gamble(joueuse2); 

        pari1 = ask_gamble(joueuse1); 
        pari2 = ask_gamble(joueuse2);

        set_slate(joueuse1, pari1);
        set_slate(joueuse2, pari2);

        if (!quit_requested) {
            int nb1 = ask_number_of_played_cards(joueuse1);
            for (int i = 0; i < nb1; i++) {
                card c = ask_card(joueuse1);
                play_card(joueuse1, c);
            }
        }
        
        if (!quit_requested) {
            int nb2 = ask_number_of_played_cards(joueuse2);
            for (int i = 0; i < nb2; i++) {
                card c = ask_card(joueuse2);
                play_card(joueuse2, c);
            }
        }

    //Calcul des scores
    int score1 = sum_played_cards(joueuse1);
    int score2 =  sum_played_cards(joueuse2);

    //Attribution des points
    apply_points(b, joueuse1, joueuse2, score1, score2);

    }


    display_end_game(b);
    free_player(joueuse1);
    free_player(joueuse2);
    free_board(b);

    return 0;
}