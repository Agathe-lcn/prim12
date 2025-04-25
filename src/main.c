#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <stdbool.h>
#include <time.h>

#include "../include/board.h"
#include "../include/player.h"
#include "../include/card.h"
#include "../include/interface.h"


#define PLAYERS_PER_TEAM 2
#define NUM_TEAMS 2
#define NUM_TURNS 3
#define INITIAL_CARDS 5

/**
*\brief permet d'arreter le jeu si le joueur le souhaite par l'envoi d'un signal
*/

volatile sig_atomic_t quit_requested = 0;

/**
*\brief permet de liberer la memoire avant un exit */

void clean_up() {
    for (int t = 0; t < NUM_TEAMS; t++) {
        for (int p = 0; p < PLAYERS_PER_TEAM; p++) {
            free_player(player[t][p]);
        }
    }
    free_board(plateau);
}

/**
*\brief fonction de gestion du signal déclenchant l'arret du jeu
*\param sig sinal recu*/
void handle_signal (int sig){
    clean_up();
    exit(-1);
    printf("lance\n");
}


/**
*\brief installe le gestionnaire de signal pour capter SIGINT (ctrl c)
*/

void setup_signal_handler(){
    printf("lance1\n");
    struct sigaction sa;
    sa.sa_handler = handle_signal;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGINT, &sa, NULL);
    printf("lance1\n");
}

/**
*\brief calcule la somme des valeurs des cartes jouees sur la table
*\param p la joueuse qui joue les cartes en question
*/

int sum_played_cards(board b, int team_id){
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
void apply_points(board b, player players[NUM_TEAMS][PLAYERS_PER_TEAM], int s0, int s1) {
    if (s0 == s1) {
        display_message("Égalité : aucun point distribué.\n");
        return;
    }

    int winning_team = (s0 > s1) ? 0 : 1;
    int losing_team = 1 - winning_team;

    for (int i = 0; i < PLAYERS_PER_TEAM; i++) {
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

/**
*\brief les cartes jouees sont mises de cote
*\param b, p le plateau et le joueur 
*/

void collect_played_cards(board b, player p) {
    int n = get_number_of_played_cards(p);
    for (int i = 0; i < n; i++) {
        card c = get_played_card(p, i);
        add_out_of_game_card(b, c); // Les cartes jouées sont mises de côté
    }
}


int main() {
    srand(time(NULL)); 
    setup_signal_handler();

    board plateau = create_board();
    player players[NUM_TEAMS][PLAYERS_PER_TEAM];

    for (int t = 0; t < NUM_TEAMS; t++) {
        add_team(plateau);
        for (int p = 0; p < PLAYERS_PER_TEAM; p++) {
            players[t][p] = create_player();
            add_player_to_team(plateau, t, players[t][p]);

            
            for (int i = 0; i < INITIAL_CARDS; i++) {
                card c = create_card();
                set_value(c, rand() % 3 + 1);
                add_card_to_hand(players[t][p], c);
            }
        }
    }

    for (int tour = 0; tour < NUM_TURNS && !quit_requested; tour++) {
        display_board(plateau);

        for (int t = 0; t < NUM_TEAMS; t++) {
            for (int p = 0; p < PLAYERS_PER_TEAM; p++) {
                int first_bet = ask_gamble(players[t][p]);
                set_slate(players[t][p], first_bet);
            }
             
        }
         
        display_board(plateau);

        for (int t = 0; t < NUM_TEAMS; t++) {
            for (int p = 0; p < PLAYERS_PER_TEAM; p++) {
                int second_bet = ask_gamble(players[t][p]);
                set_slate(players[t][p], second_bet);
                 
            }
             
        }
         

        //TACHE E3
        for (int i = 0; i< NUM_TEAMS; i ++){
            for(int j=0; j<PLAYERS_PER_TEAM; j++){
                player p = get_player(plateau, i , j);
                int mise = ask_number_of_jetons(p);
                jetons_paries(p, mise);
            }
        }

        int winning_team = 0; 
        for (int i = 0; i <NUM_TEAMS; i++){
            for (int j=0; j<PLAYERS_PER_TEAM; j++){
                player p = get_player(plateau, i, j);
                int pari = get_slate(p); 
                int victoire_reelle = (i==winning_team);
                resolve_bet(p, pari == victoire_reelle);
            }
        }
        
        for (int t = 0; t < NUM_TEAMS; t++) {
            for (int p = 0; p < PLAYERS_PER_TEAM; p++) {
                player pl = players[t][p];
                int nb = ask_number_of_played_cards(pl);

                for (int i = 0; i < nb && !quit_requested; i++) {
                    card chosen = ask_card(pl);
                    play_card(pl, chosen);
                    remove_card_from_hand(pl, chosen); // Pour ne pas la rejouer
                     
                }
            }
             
        }
         

        int score0 = sum_played_cards(plateau, 0);
        int score1 = sum_played_cards(plateau, 1);

        printf("Équipe 0 a joué : %d points\n", score0);
        printf("Équipe 1 a joué : %d points\n", score1);

        apply_points(plateau, players, score0, score1);

        for (int t = 0; t < NUM_TEAMS; t++) {
            for (int p = 0; p < PLAYERS_PER_TEAM; p++) {
                collect_played_cards(plateau, players[t][p]);
            }
        }

    }

    // Fin de partie
    display_board(plateau);
    display_end_game(plateau);

    for (int t = 0; t < NUM_TEAMS; t++) {
        for (int p = 0; p < PLAYERS_PER_TEAM; p++) {
            free_player(players[t][p]);
        }
    }

    free_board(plateau);
    return EXIT_SUCCESS;
}


