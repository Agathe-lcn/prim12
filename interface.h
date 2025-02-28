#ifndef INTERFACE_H
#define INTERFACE_H

#include "board.h"
#include "player.h"

// display_board : affiche les informations du jeu
void display_board(board b);

// ask_gamble : demande à la joueuse de donner son pari
int ask_gamble(player p);

// ask_number_of_played_cards : demande à la joueuse combien de cartes elle souhaite poser sur la table
int ask_number_of_played_cards(player p);

// ask_card : demande à la joueuse une carte de sa main qu'elle souhaite jouer
card ask_card(player p);

// display_end_game : affiche un message de fin de jeu
void display_end_game(board b);

// display_message : affiche un message donné en entrée
void display_message(char *message);

#endif