#ifndef BOARD_H
#define BOARD_H

#include "player.h"
#include "card.h"

typedef struct Board board; 

/*
@requires
@assigns
@ensures
*/

/*
@requires : rien
@assigns : alloue la mémoire nécessaire pour créer un nouveau plateau
@ensures : renvoie un board sans joueuse et sans carte mise de côté. Le fait de ne rien initialiser ici vous permettra dans la partie recherche de faire des expériences en modifiant le nombre d'équipes ou de joueuses par équipe ou en mettant des cartes de côté au début du jeu.
*/
//une signature de fonction create_board qui ne prend rien en entrée et renvoie un board
// initialement . Cette fonction devra allouer
// la mémoire nécessaire pour créer un nouveau plateau. Le fait de ne rien initialiser ici
// vous permettra dans la partie recherche de faire des expériences en modifiant le nombre 
// d'équipes ou de joueuses par équipe ou en mettant des cartes de côté au début du jeu.
board create_board();

//Cette fonction devra libérer toute la mémoire allouée au plateau donné en entrée.
void free_board(board b);


// Cette fonction devra ajouter une équipe au plateau. Cette équipe sera initialement vide et a un score nul. 
// Chaque équipe se voit attribuer un id. La première équipe a l'id 0, la seconde l'id 1, ...
void add_team(board b);


// Cette fonction devra renvoyer le nombre d'équipes présentes dans sur le plateau.
int get_number_of_teams(board b);

// une signature de fonction add_player_to_team qui prend un board, un entier team_id et une joueuse 
// en entrée et ne renvoie rien. Cette fonction devra ajouter la joueuse à l'équipe dont l'id est team_id. 
// Chaque joueuse ajoutée se voit attribuer un index dans l'équipe. La première joueuse de l'équipe 
// a l'index 0, la seconde l'index 1, ...
int add_player_to_team(board b);

// Cette fonction devra renvoyer le nombre de joueuses dans l'équipe dont l'id est team_id.
int get_number_of_players_in_team(board b, int team_id);

// une signature de fonction add_player_to_team qui prend un board, un entier team_id et une joueuse en entrée et 
// ne renvoie rien. Cette fonction devra ajouter la joueuse à l'équipe dont l'id est team_id. Chaque joueuse ajoutée 
// se voit attribuer un index dans l'équipe. La première joueuse de l'équipe a l'index 0, la seconde l'index 1, ... 
player get_player(board b, int team_id, int player_index);

// Cette fonction devra renvoyer le score de l'équipe dont l'id est team_id.
int get_score_of_team(board b, int team_id);

// Cette fonction devra remplacer le score de l'équipe dont l'id est team_id par la valeur donnée en entrée.
void set_score_of_team(board b, int team_id, int n_score);


// ajouter la carte à l'ensemble des cartes mises de côté. 
// Cette fonction ne modifie pas les mains ou les cartes posées sur la table. 
// Chaque carte se voit attribuer un index. La première carte a l'index 0, la seconde a l'index 1, ...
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