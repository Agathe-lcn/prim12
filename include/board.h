#ifndef BOARD_H
#define BOARD_H

#include "player.h"
#include "card.h"

/**
* permet d'accéder à toutes les informationsrelatives au plateau de jeu
*/
typedef struct Board* board; 


/**
* \param rien
* \return  renvoie un board initialement sans joueuse et sans carte mise de côté
* \bref Alloue la mémoire nécessaire pour créer un nouveau plateau.
* \details  Le fait de ne rien initialiser ici vous permettra dans la partie recherche de faire des expériences en modifiant le nombre d'équipes ou de joueuses par équipe ou en mettant des cartes de côté au début du jeu.
*/
board create_board();


/**
* \param un board \b
* \bref Libère toute la mémoire allouée au plateau donné en entrée.
* \return rien 
*/
void free_board(board b);


/**
* \param un board \b
* \return rien
* \bref Ajoute une équipe au plateau.
* \details Cette équipe sera initialement vide et a un score nul. Chaque équipe se voit attribuer un id. La première équipe a l'id 0, la seconde l'id 1, ...
*/
void add_team(board b);


/**
* \param un board \b
* \return le nombre d'équipes présentes sur le plateau
*/
int get_number_of_teams(board b);


/**
* \bref Cette fonction devra ajouter la joueuse à l'équipe dont l'id est team_id.
* \param un board \b, un entier \team_id, une joueuse \p  
* \attention \team_id doit être un entier positif 
* \details Chaque joueuse ajoutée se voit attribuer un index dans l'équipe. La première joueuse de l'équipe a l'index 0, la seconde l'index 1, ...
* \return l'index de la joueuse ajoutée
*/
int add_player_to_team(board b, int team_id, player p);


/**
* \bref Cette fonction devra ajouter la joueuse à l'équipe dont l'id est \team_id.
* \param un board \b, un entier \team_id
* \attention \team_id doit être un entier positif 
* \return  le nombre de joueuses dans l'équipe dont l'id est \team_id
*/
int get_number_of_players_in_team(board b, int team_id);


/**
* \bref Cette fonction devra renvoyer la joueuse de l'équipe dont l'id est \team_id et dont l'indice dans l'équipe est \player_index.
* \param un board \b, un entier \team_id et un indice de joueuse \player_index
* \attention \team_id doit être un entier positif et \player_index doit être un entier positif 
* \return rien
*/
player get_player(board b, int team_id, int player_index);


/**
* \bref Cette fonction devra renvoyer le score de l'équipe dont l'id est \team_id.
* \param un board \b, un entier \team_id 
* \attention \team_id doit être un entier positif 
* \return un entier qui correspond au score de la team \team_id
*/
int get_score_of_team(board b, int team_id);


/**
* \bref Cette fonction devra remplacer le score de l'équipe dont l'id est \team_id par la valeur donnée en entrée.
* \param un board \b, un entier \team_id, un entier \n_score
* \attention \team_id doit être un entier positif et \n_score doit être un entier positif
* \return rien
*/
void set_score_of_team(board b, int team_id, int n_score);


/**
* \bref Ajoute la carte à l'ensemble des cartes mises de côté.
* \param un board \b, un entier \team_id, un entier \n_score
* \attention \team_id doit être un entier positif et \n_score doit être un entier positif
* \attention Cette fonction ne modifie pas les mains ou les cartes posées sur la table.
* \details Chaque carte se voit attribuer un index. La première carte a l'index 0, la seconde a l'index 1, ...
* \return rien
*/
void add_out_of_game_card(board b, card c);


/** 
* \param un board \b
* \return le nombre de cartes mises de côté.
*/
int get_number_of_out_of_game_cards(board b);


/**
* \param un board \b, un entier \card_index
* \attention \card_indexdoit être un entier positif
* \return la carte mise de côté dont l'indice est \card_index
*/
card get_out_of_game_card(board b, int card_index);


/**
* \bref Cette fonction devra supprimer la carte de l'ensemble des cartes mises de côté.
* \details Les cartes se voient alors réattribuer un index de sorte que les index soient entre 0 et le nombre de cartes mises de côté moins une.
* \param un board \b, une carte \c
* \return rien
*/
void remove_out_of_game_card(board b, card c);


#endif