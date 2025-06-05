#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../include/board.h"

struct Board{
    int nb_team; /** Nombre d'équipes */
    player** t; /** Tableau d'équipes qui sont eux -même des tableaux de joueurs*/
    int* nb_player; /** Tableau avec le nombre de playeur dans chaque équipe */
    card* cmdc; /** Cartes mises de côté */
    int* score; /** Score de chaque équipe  */
    int nb_card; /** Nombre de cartes mises de coté*/
    card* cpslt;    /** Tableau des cartes posées sur la table */
    int table;
};

/**
 * \brief Crée un nouveau plateau de jeu.
 *
 * \details Initialise un plateau de jeu vide avec aucun joueur ni équipe.Alloue dynamiquement la mémoire pour la structure du plateau.
 *
 * \return Un pointeur vers la structure du plateau de jeu.
 *
 * \attention La mémoire allouée doit être libérée avec `free_board`.
 */

board create_board(){
    board b = malloc(sizeof(struct Board));
    assert(b!=NULL);
    b->cmdc = NULL;
    b->nb_card = 0;
    b->score = NULL;
    b->t = NULL;
    b->nb_team = 0;
    b->nb_player = NULL;
    return b;
}

/**
 * \brief Libère la mémoire allouée au plateau de jeu.
 *
 * \details Cette fonction libère toutes les allocations mémoire associées au plateau.
 *
 * \param b : Le plateau de jeu à libérer.
 */

void free_board(board b){
    free(b->cmdc);
    free(b->score);
    free(b->nb_player);
    for (int i = 0; i < b->nb_team; i++) {
        free(b->t[i]);
    }
    free(b->t);
    free(b);
}

/**
 * \brief Ajoute une nouvelle équipe au plateau. 
 *
 * \details Augmente le nombre d'équipes et alloue dynamiquement de la mémoire pour stocker les nouveaux scores et équipes.
 *
 * \param b : Le plateau de jeu.
 */

void add_team(board b){
    b->nb_team++;
    int* n_score = malloc((b->nb_team)*sizeof(int));
    assert(n_score != NULL);
    if(b->score != NULL){
        for(int i = 0; i<(b->nb_team-1); i++){
            n_score[i] = b->score[i]; 
        }
    }
    n_score[b->nb_team-1] = 0;
    free(b->score);
    b->score = n_score;

    int* n_nb_player = malloc(b->nb_team*sizeof(int));
    assert(n_nb_player != NULL);
    if(b->nb_team != 1 && b->nb_player != NULL){
        for(int i = 0; i<b->nb_team-1; i++){
            n_nb_player[i] = b->nb_player[i];
        }
    }
    n_nb_player[b->nb_team-1] = 0;
    free(b->nb_player);
    b->nb_player = n_nb_player;

    player** n_t = malloc((b->nb_team)*sizeof(player*));
    assert(n_t != NULL);
    if (b->nb_team != 1){
        for(int i =0; i<(b->nb_team-1); i++){
            n_t[i] = b->t[i];
        }
    }
    n_t[b->nb_team-1] = NULL;
    free(b->t);
    b->t = n_t;
}

/**
 * \brief Retourne le nombre d'équipes.
 *
 * \param b : Le plateau de jeu.
 *
 * \return Le nombre d'équipes.
 */

/**
 * \brief Ajoute un joueur à une équipe donnée.
 *
 * \param b : Le plateau de jeu.
 * \param team_id : Index de l'équipe.
 * \param p : Joueur à ajouter à l'équipe \a team_id.
 *
 * \return : L'index du joueur ajouté.
 *
 * \attention L'équipe doit exister avant d'ajouter un joueur.
 */

int add_player_to_team(board b, int team_id, player p){
    assert(team_id >= 0 && team_id < b->nb_team);
    //l'index de la joueuse est son index dans le tableau
 
    player* n_team = malloc((b->nb_player[team_id]+1)*sizeof(player));
    if( b->t[team_id] != NULL ){
        for(int i =0; i<b->nb_player[team_id]; i++){
            n_team[i] = b->t[team_id][i];
        }
    }
    n_team[b->nb_player[team_id]] = p;
    free(b->t[team_id]);

    b->t[team_id] = n_team;
    b->nb_player[team_id]++;
    return b->nb_player[team_id]-1;
}

/**
 * \brief Retourne le nombre de joueurs dans une équipe donnée.
 *
 * \param b : Le plateau de jeu.
 * \param team_id : Index de l'équipe.
 *
 * \return Le nombre de joueurs dans l'équipe \a team_id.
 */

int get_number_of_players_in_team(board b, int team_id){
    assert(team_id >= 0 && team_id < b->nb_team);
    return b->nb_player[team_id];
}

/**
 * \brief Retourne un joueur spécifique d'une équipe.
 *
 * param b : Le plateau de jeu.
 * \param team_id : Index de l'équipe.
 * \param player_index : Index du joueur à renvoyer.
 *
 * \return Le joueur demandé.
 */

player get_player(board b, int team_id, int player_index){
    assert(team_id >= 0 && team_id < b->nb_team);
    assert(player_index >= 0 && player_index < b->nb_player[team_id]);
    return b->t[team_id][player_index];
}

/**
 * \brief Retourne le score d'une équipe donnée.
 *
 * \param b : Le plateau de jeu.
 * \param team_id : Index de l'équipe.

 * \return Score de l'équipe.
 */

int get_score_of_team(board b, int team_id){
    assert(team_id >= 0 && team_id < b->nb_team);
    return b->score[team_id];
}

//TâcheE3
/**
 * \brief calcul le total de jetons d'une équipe
 * \param b : Le plateau de jeu.
 * \param team_id : Index de l'équipe.
 * \return le total de jetons pour cette équipe
 */
int get_total_jetons_of_team (board b, int team_id){
    int total = 0 ; 
    int nb_players = get_number_of_players_in_team(b, team_id); 
    for (int i = 0; i <nb_players; i++){
        player p = get_player(b, team_id, i);
        total += num_jetons(p);
    }
    return total;
}

/**
 * \brief Assigne un nouveau score à une équipe donnée.
 *
 * \param b : Le plateau de jeu.
 * \param team_id : Index de l'équipe.
 * \param n_score : Nouveau score à attribuer.
 */

void set_score_of_team(board b, int team_id, int n_score){
    assert(team_id >= 0 && team_id < b->nb_team);
    b->score[team_id] = n_score;
}

/**
 * \brief Met une carte donnée de côté.
 *
 * \details Cette fonction ajoute une carte à l'ensemble des cartes mises de côté en allouant de la mémoire pour la stocker.
 * Elle copie les cartes existantes avant d'ajouter la nouvelle carte.
 *
 * \param b : Le plateau de jeu.
 * \param c : La carte à mettre de côté.
 *
 * @attention La mémoire est réallouée dynamiquement, il est important de libérer correctement la mémoire du plateau.
 */

void add_out_of_game_card(board b, card c){
    card* n_cmdc = malloc((b->nb_card+1)*sizeof(card));
    assert(n_cmdc != NULL);
    if(b->nb_card != 0){
        for(int i =0; i<b->nb_card; i++){
            n_cmdc[i] = b->cmdc[i];
        }
    }
    n_cmdc[b->nb_card] = c;
    free(b->cmdc);
    b->cmdc = n_cmdc;
    b->nb_card++;
}

/**
 * \brief Retourne le nombre de carte mise de coté sur le plateau du plateau.
 *
 * \param b : Le plateau de jeu.
 * \return Le nombre de cartes mises de côté.
 */

int get_number_of_out_of_game_cards(board b){
    return b->nb_card;
}

/**
 * \brief Retourne une carte mise de côté dont on connait l'index.
 *
 * \param b : Le plateau de jeu.
 * \param card_index : Index de la carte.
 *
 * \return La carte demandée.
 */

card get_out_of_game_card(board b, int card_index){
    assert(card_index >= 0 && card_index < b->nb_card);
    return b->cmdc[card_index];
}

/**
 * \brief Cette fonction devra supprimer la carte de l'ensemble des cartes mises de côté.
 *
 * \details Cette fonction recherche la carte en argument dans la liste des cartes hors jeu. Si elle est trouvée, elle est supprimée et la liste est mise à jour en conséquence.
 *
 * \param b : Le plateau du jeu.
 * \param c : La carte à supprimer.
 *
 * \return Aucune valeur de retour.
 *
 * \attention La fonction ne fait rien si la carte n'est pas trouvée.
 */

void remove_out_of_game_card(board b, card c){
    int i =0;
    while(i<b->nb_card && b->cmdc[i] != c){
        i++;
    }

    if (i == b->nb_card) return;

    b->nb_card--;
    if (b->nb_card == 0) {
        free(b->cmdc);
        b->cmdc = NULL;
    } 
    else {
        card* n_cmdc = malloc(b->nb_card * sizeof(card));
        assert(n_cmdc != NULL);
        for (int k = 0; k < b->nb_card; k++) {
            n_cmdc[k] = b->cmdc[k];
        }
        free(b->cmdc);
        b->cmdc = n_cmdc;
    }
}


// /!\ Nouvelles fonctions de la tâche E.4

int get_number_of_discarded_cards(board b){
    return b->nb_card;
}

card ask_card_from_discarded(board b) {
    int n = get_number_of_discarded_cards(b);
    int i = -1;
    do {
        printf("Choisissez une carte parmi les mises de côté (index entre 0 et %d) : ", n - 1);
        scanf("%d", &i);
    } while (i < 0 || i >= n);

    return get_out_of_game_card(b, i);
}

player ask_target_player(player p, board b) {
    int nb_teams = get_number_of_teams(b);
    int id_p = get_player_id(p);
    int index = 0;

    printf("Choisissez une joueuse à cibler :\n");

    player potential_targets[2];
    for (int t = 0; t < nb_teams; t++) {
        int nb_players = get_number_of_players_in_team(b, t);
        for (int j = 0; j < nb_players; j++) {
            player target = get_player(b, t, j);
            if (get_player_id(target) != id_p) {
                printf("%d : Joueuse %d (équipe %d)\n", index, get_player_id(target), t);
                potential_targets[index++] = target;
            }
        }
    }

    int choice = -1;
    do {
        printf("Entrez le numéro de la joueuse à cibler (entre 0 et %d) : ", index - 1);
        scanf("%d", &choice);
    } while (choice < 0 || choice >= index);

    return potential_targets[choice];
}

void thuy_vo(card c){   //la carte c devient un 1 rouge
    if (!(is_special_card(c))){
        set_value(c,1);
        set_color(c,'r');
    }
}

void david_roussel(card c){     //la carte c devient un 2 noir
    if (!(is_special_card(c))){
        set_value(c,2);
        set_value(c,'n');
    }
}

void abass_sagna(card c){      //la carte c devient un 3 sans couleur
    if (!(is_special_card(c))){
        set_value(c,3);
        set_color(c,'m');
    }
}

void renaud_rioboo(card c){     //la carte c devient un 4 rouge
    if (!(is_special_card(c))){
        set_value(c,4);
        set_color(c,'r');
    }
}

void kevin_goilard(card c){     //la carte c devient un 5 noir
    if (!(is_special_card(c))){
        set_value(c,5);
        set_color(c,'n');
    }
}

void laurence_bourard(board b){     //les paris des joueuses sont inversés
    for (int i = 0; i < get_number_of_teams(b); i++) {
        int nb_players = get_number_of_players_in_team(b, i);
        for (int j = 0; j < nb_players; j++) {
            player pl = get_player(b, i, j);
            if (get_slate(pl) == 0) {
                set_slate(pl, 1);
            } else if (get_slate(pl) == 1) {
                set_slate(pl, 0);
            }
        }
    }
}

void vincent_fagnon(board b){   //les cartes de valeur 2 deviennent des cartes de valeur 5 et inversement
    int nb_teams = get_number_of_teams(b);
    for (int t = 0; t < nb_teams; t++) {
        int nb_players = get_number_of_players_in_team(b, t);
        for (int p = 0; p < nb_players; p++) {
            player pl = get_player(b, t, p);
            int hand_size = get_size_of_hand(pl);
            for (int i = 0; i < hand_size; i++) {
                card c = get_card_in_hand(pl, i);
                int val = get_value(c);
                if (val == 2) {
                    set_value(c, 5);
                } else if (val == 5) {
                    set_value(c, 2);
                }
            }
        }
    }
}

int fetia_bannour(int nb_tours){   //retire un tour du jeu
    nb_tours--;
    return nb_tours;
}

void lucienne_pacave(board b, int team_id){     //met une carte mise de côté devant un adversaire
    int nb_out_cards = get_number_of_out_of_game_cards(b);
    if (nb_out_cards == 0) return;

    card c = get_out_of_game_card(b, 0);
    remove_out_of_game_card(b, c);

    for (int i = 0; i < get_number_of_teams(b); i++) {
        if (i == team_id) continue;

        int nb_players = get_number_of_players_in_team(b, i);
        for (int j = 0; j < nb_players; j++) {
            player adversaire = get_player(b, i, j);
            
            play_card(adversaire, c);
            return;
        }
    }

    add_out_of_game_card(b, c);
}

void lawanda_gaydu(board b, int team_id, int player_id){    //met une carte mise de côté devant la joueuse qui a joué la carte spéciale
    int nb_out_cards = get_number_of_out_of_game_cards(b);
    if (nb_out_cards == 0) return;

    card c = get_out_of_game_card(b, 0);
    remove_out_of_game_card(b, c);

    player p = get_player(b, team_id, player_id);
    play_card(p, c);
}

void dimitri_watel(board b){    //la couleur de tous les paris est remplacée par noir
    int nb_teams = get_number_of_teams(b);
    for (int i = 0; i < nb_teams; i++) {
        int nb_players = get_number_of_players_in_team(b, i);
        for (int j = 0; j < nb_players; j++) {
            player current_player = get_player(b, i, j);
            set_slate_color(current_player,'n');
        }
    }
}

void cyril_benezet(board b){     //la couleur de tous les paris est remplacée par rouge
    int nb_teams = get_number_of_teams(b);
    for (int i = 0; i < nb_teams; i++) {
        int nb_players = get_number_of_players_in_team(b, i);
        for (int j = 0; j < nb_players; j++) {
            player current_player = get_player(b, i, j);
            set_slate_color(current_player,'r');
        }
    }
}

void marie_szafranski(board b){     //la couleur de tous les paris est remplacée par multicolore
    int nb_teams = get_number_of_teams(b);
    for (int i = 0; i < nb_teams; i++) {
        int nb_players = get_number_of_players_in_team(b, i);
        for (int j = 0; j < nb_players; j++) {
            player current_player = get_player(b, i, j);
            set_slate_color(current_player, 'm');
        }
    }
}

/**
 * \brief Retourne le nombre d'équipes sur le plateau.
 * \param b : Le plateau de jeu.
 * \return Le nombre d'équipes.
 */
int get_number_of_teams(board b) {
    return b->nb_team;
}