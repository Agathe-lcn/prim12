#ifndef BOARD_H
#define BOARD_H

#include "player.h"
#include "card.h"

typedef struct Board board; 


/*
@requires : rien
@assigns : alloue la mémoire nécessaire pour créer un nouveau plateau
@ensures : renvoie un board sans joueuse et sans carte mise de côté. 
Le fait de ne rien initialiser ici vous permettra dans la partie recherche de faire des expériences en modifiant le nombre d'équipes ou de joueuses par équipe ou en mettant des cartes de côté au début du jeu.
*/
board create_board();


/*
@requires : un plateau 
@assigns : libère la mémoire
@ensures : rien
*/
void free_board(board b);


/*
@requires : rien
@assigns : rien
@ensures : ajoute une équipe au tableau qui est intialement vide et a un score nul, elle a un id qui correspond à l'ordre d'apparutiond es équipes en commençant par 0
*/
void add_team(board b);


/*
@requires : rien
@assigns : 
@ensures : Renvoie le nombre d'équipes présentes dans sur le plateau.
*/
int get_number_of_teams(board b);

/*
@requires
@assigns
@ensures
*/

/**
* \bref Cette fonction devra ajouter la joueuse à l'équipe dont l'id est team_id.
* \param un board b, un entier team_id, une joueuse p  
* \attention \team_id doit être un entier positif 
*  Chaque joueuse ajoutée se voit attribuer un index dans l'équipe. La première joueuse de l'équipe 
* a l'index 0, la seconde l'index 1, ...
* \return l'index de la joueuse ajoutée
*/
int add_player_to_team(board b, int team_id, player p);

/**
* \bref Cette fonction devra ajouter la joueuse à l'équipe dont l'id est team_id.
* \param un board b, un entier team_id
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
* \detail Chaque carte se voit attribuer un index. La première carte a l'index 0, la seconde a l'index 1, ...
* \return rien
*/
void add_out_of_game_card(board b, card c);

// renvoyer le nombre de cartes mises de côté.
int get_number_of_out_of_game_cards(board b);

// Cette fonction devra renvoyer la carte mise de côté dont l'indice est card_index.
card get_out_of_game_card(board b, int card_index);

//Cette fonction devra supprimer la carte de l'ensemble des cartes mises de côté. 
//Les cartes se voient alors réattribuer un index de sorte que les index soient entre 
//0 et le nombre de cartes mises de côté moins une.
void remove_out_of_game_card(board b, card c);


#endif