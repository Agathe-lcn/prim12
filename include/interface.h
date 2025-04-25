/**
 * \file interface.h
 *
 * Ce fichier décrit un ensemble de fonctions pour interagir avec l'interface du jeu.
 * Il contient des fonctions pour afficher le plateau, demander des actions aux joueuses, et afficher des messages :
    * - display_board : affiche toutes les infos du jeu (plateau, joueuses, équipes, scores, mains, paris, etc.).
    * - ask_gamble : demande à la joueuse de donner son pari et renvoie un entier encodant ce pari.
    * - ask_number_of_played_cards : demande à la joueuse combien de cartes elle souhaite poser sur la table et renvoie ce nombre.
    * - ask_card : demande à la joueuse une carte de sa main qu'elle souhaite jouer et renvoie cette carte.
    * - display_end_game : affiche un message de fin de jeu avec les informations associées.
    * - display_message : affiche le message donné en entrée.
 */
#ifndef INTERFACE_H
#define INTERFACE_H

#include "board.h"
#include "player.h"

/**
 * \brief Affiche toutes les infos du jeu (plateau, joueuses, équipes, scores, mains, paris, etc.).
 * \param b Le plateau de jeu à afficher.
 */
void display_board(board b);

/**
 * \brief Demande à la joueuse de donner son pari et renvoie un entier encodant ce pari.
 * \param p La joueuse à qui demander le pari.
 * \return Le pari de la joueuse encodé en entier.
 */
int ask_gamble(player p);

/**
 * \brief Demande à la joueuse combien de cartes elle souhaite poser sur la table et renvoie ce nombre.
 * \param p La joueuse à qui demander le nombre de cartes.
 * \return Le nombre de cartes que la joueuse souhaite poser.
 */
int ask_number_of_played_cards(player p);

/**
 * \brief Demande à la joueuse une carte de sa main qu'elle souhaite jouer et renvoie cette carte.
 * \param p La joueuse à qui demander la carte.
 * \return La carte que la joueuse souhaite jouer.
 */
card ask_card(player p);

/**
 * \brief Affiche un message de fin de jeu avec les informations associées.
 * \param b Le plateau de jeu à afficher à la fin du jeu.
 */
void display_end_game(board b);

/**
 * \brief Affiche le message donné en entrée.
 * \param message Le message à afficher.
 */
void display_message(char *message);

/**
* TACHE E3
 * \brief Demande à la joueuse combien de jetons elle souhaite poser sur la table et renvoie ce nombre.
 * \param p La joueuse à qui demander le nombre de jetons.
 * \return Le nombre de jetons que la joueuse souhaite poser.
 */
 int ask_number_of_jetons(player p);

#endif // INTERFACE_H