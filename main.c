#include <stdio.h>
#include <stdlib.h>
#include "board.h"
#include "player.h"
#include "card.h"
#include "interface.h"


#define NUM_PLAYERS 2
#define NUM_TURNS 3

/*Fonctions pour que le joueur arrete quand il veut*/

volatile sig_atomic_t quit_requested = 0;
/*si le joueur fait ctrl c il quitte le jeu*/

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


/*fonction qui decide qui gagne le point*/


int main(){
    setup_signal_handler();
    board b = create_board();
    add_team(b);
    add_team(b);

    player players[NUM_PLAYERS];


    return 0;
}