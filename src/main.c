#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <stdbool.h>
#include <time.h>
#include <string.h>

#include "../include/board.h"
#include "../include/player.h"
#include "../include/card.h"
#include "../include/interface.h"
#include "../include/constantes.h"



/**
*\brief permet d'arreter le jeu si le joueur le souhaite par l'envoi d'un signal
*/

volatile sig_atomic_t quit_requested = 0;

/**
*\brief permet de liberer la memoire avant un exit */
board plateau = NULL; 
player players[NUM_TEAMS][PLAYERS_PER_TEAM] = {{NULL}};

void clean_up() {
    // D'abord nettoyer les cartes mises de côté dans le plateau
    if (plateau != NULL) {
        // Libérer les cartes mises de côté
        int num_cards = get_number_of_out_of_game_cards(plateau);
        
        // Création d'un tableau temporaire pour stocker les cartes à libérer
        card* cards_to_free = NULL;
        if (num_cards > 0) {
            cards_to_free = malloc(num_cards * sizeof(card));
            
            // Récupérer toutes les cartes à libérer
            for (int i = 0; i < num_cards; i++) {
                cards_to_free[i] = get_out_of_game_card(plateau, i);
            }
            
            // Vider d'abord les cartes du plateau
            for (int i = num_cards - 1; i >= 0; i--) {
                remove_out_of_game_card(plateau, cards_to_free[i]);
            }
            
            // Ensuite les libérer
            for (int i = 0; i < num_cards; i++) {
                if (cards_to_free[i] != NULL) {
                    free_card(cards_to_free[i]);
                }
            }
            
            free(cards_to_free);
        }
    }
    
    // Ensuite libérer les joueurs
    for (int t = 0; t < NUM_TEAMS; t++) {
        for (int p = 0; p < PLAYERS_PER_TEAM; p++) {
            if (players[t][p] != NULL) {
                free_player(players[t][p]);
                players[t][p] = NULL;
            }
        }
    }
    
    // Enfin libérer le plateau
    if (plateau != NULL) {
        free_board(plateau);
        plateau = NULL;
    }
}
/**
*\brief fonction de gestion du signal déclenchant l'arret du jeu
*\param sig sinal recu*/
void handle_signal(int sig) {
    clean_up();
    exit(-1);
    // Supprimer le printf ici qui ne sera jamais exécuté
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
*\brief calcule la somme des valeurs des cartes jouees sur la table par une equipe
*\param team_id l id de l'équipe des cartes jouées 
*/

int sum_played_cards(board b, int team_id){
    int sum = 0;
    int nb_players = get_number_of_players_in_team(b, team_id);
    for (int i = 0; i < nb_players; i++){
        player p = get_player(b, team_id, i);
        int n = get_number_of_played_cards(p);
        for (int j = 0; j < n; j++) {
            card c = get_played_card(p, j);
            int value = get_value(c);
            sum += value;
            // Ajout d'un log pour déboguer
            printf("Joueur %d de l'équipe %d: carte %d vaut %d points\n", 
                  i, team_id, j, value);
        }
    }
    return sum;
}

int sum_played_cards_by_color(board b, int team_id, char color){
    int sum = 0;
    int nb_players = get_number_of_players_in_team(b, team_id);
    for (int i = 0; i < nb_players; i++){
        player p = get_player(b, team_id, i);
        int n = get_number_of_played_cards(p);
        for (int j = 0; j < n; j++) {
            card c = get_played_card(p, j);
            int value = get_value(c);
            char card_color = get_card_color(c);
            if(card_color == color){
                sum += value;
                // Ajout d'un log pour déboguer
                printf("Joueur %d de l'équipe %d: carte %d vaut %d points\n", i, team_id, j, value);
            }
            printf("La carte %d du Joueur %d de l'équipe %d qui vaut %d points ne sera pas ajouteée car elle est de couleur %c et pas %c\n", j, i, team_id, value,card_color, color );
        }
    }
    return sum;
}

/**
*\brief evalue qui gagne le point
*\param p1, p2, b, s1, s0 considere le jeu des joueuses pour donner le point
*/
void apply_points(board b, player players[NUM_TEAMS][PLAYERS_PER_TEAM], int s0, int s1) {
    if (s0 == s1) {
        display_message("Égalité : aucun point distribué.\n");
        return;
    }

    //Celui qui a le plus grand score est l'équipe gagnante
    int winning_team = (s0 > s1) ? 0 : 1;
    int losing_team = 1 - winning_team;

    for (int i = 0; i < PLAYERS_PER_TEAM; i++) {// on regarde pour chaque joueur de chaque équipe
        if (get_slate(players[winning_team][i]) == 1) {//si le joueur i de l'équipe gagnante pari qu'il gagne 
            int current = get_score_of_team(b, winning_team);
            set_score_of_team(b, winning_team, current + 1);// alors l'équipe gagne un point 
        }
        if (get_slate(players[losing_team][i]) == 0) { //si le joueur i de l'équipe perdante pari qu'il perd
            int current = get_score_of_team(b, losing_team);
            set_score_of_team(b, losing_team, current + 1);// alors l'équipe perd un point
        }
    }
}

//Tâche E.2
/**
*\brief evalue qui gagne le point
*\param p1, p2, b, s1, s0 considere le jeu des joueuses pour donner le point
*/
void apply_points_color(board b, player players[NUM_TEAMS][PLAYERS_PER_TEAM], int s0_n, int s0_r, int s0_m, int s1_n, int s1_r, int s1_m) {
    if (s0_n == s1_n && s0_r == s1_r) {
        display_message("Égalité : aucun point distribué.\n");
        return;
    }

    int s0,s1;
    char pari_couleur;

    for (int i = 0; i < PLAYERS_PER_TEAM; i++) {// on regarde pour chaque joueur de chaque équipe
        // on enregistre le pari de couleur du player de l'équipe 0
        pari_couleur = get_slate_color(players[0][i]);

        //on choisit alors les scores correspondnat au pari
        if (pari_couleur == 'n'){
            s0 = s0_n;
            s1 = s1_n;
        }
        if (pari_couleur == 'r'){
            s0 = s0_r;
            s1 = s1_r;
        }
        if (pari_couleur == 'm'){
            s0 = s0_m;
            s1 = s1_m;
        } 

        //si le score est supérieur à celui de l'autre équipe et qu'il a parié victoire alors il gagne un point 
        //et inversement
        if ((get_slate(players[0][i]) == 1 && s0>s1) || (get_slate(players[0][i]) == 0 && s0<s1)) {
            int current = get_score_of_team(b, 0);
            set_score_of_team(b, 0, current + 1); 
        }

        //on fait la même chose pour le joueur de l'équipe 1 
        pari_couleur = get_slate_color(players[1][i]);
        if (pari_couleur == 'n'){
            s0 = s0_n;
            s1 = s1_n;
        }
        if (pari_couleur == 'r'){
            s0 = s0_r;
            s1 = s1_r;
        }
        if (pari_couleur == 'm'){
            s0 = s0_m;
            s1 = s1_m;
        }

        if ((get_slate(players[1][i]) == 1 && s0>s1) || (get_slate(players[1][i]) == 0 && s0<s1)) { 
            int current = get_score_of_team(b, 0);
            set_score_of_team(b, 1, current + 1); 
        }
    }
}

/**
*\brief les cartes jouees sont mises de cote
*\param b, p le plateau et le joueur 
*/

void collect_played_cards(board b, player p) {
    if (b == NULL || p == NULL) return;
    
    // On ajoute d'abord toutes les cartes aux cartes mises de côté
    int n = get_number_of_played_cards(p);
    for (int i = 0; i < n; i++) {
        card c = get_played_card(p, 0); // Toujours prendre la première carte
        if (c != NULL) {
            add_out_of_game_card(b, c);
            remove_played_card(p, c); // Supprimer la carte après l'avoir déplacée
        }
    }
    
    // Ne pas avoir de deuxième boucle - les cartes sont déjà retirées
}

//// Tache E.4 

/**
 * \brief Demande à l'utilisateur de choisir une carte à cibler
 * \param b Le plateau de jeu
 * \return La carte choisie par l'utilisateur
 */

/**
 * \brief Demande à l'utilisateur de choisir une carte à cibler parmi les mains des joueurs
 * \param b Le plateau de jeu
 * \return La carte choisie par l'utilisateur
 */
card ask_target_card(board b) {

    printf("\n=== Cartes dans les mains des joueurs ===\n");
    int valid_entries = 0;
    card available_cards[NUM_TEAMS * PLAYERS_PER_TEAM * 5]; // Taille max suffisante
    int teams[NUM_TEAMS * PLAYERS_PER_TEAM * 5];
    int players[NUM_TEAMS * PLAYERS_PER_TEAM * 5];
    int cards[NUM_TEAMS * PLAYERS_PER_TEAM * 5];

    // Lister toutes les cartes dans les mains des joueurs
    for (int t = 0; t < NUM_TEAMS; t++) {
        for (int p = 0; p < PLAYERS_PER_TEAM; p++) {
            player pl = get_player(b, t, p);
            if (pl == NULL) continue;

            int hand_size = get_size_of_hand(pl);
            for (int i = 0; i < hand_size; i++) {
                card c = get_card_in_hand(pl, i);
                if (c != NULL) {
                    printf("%d - Equipe %d, Joueur %d, Carte %d (Val: %d, Col: %c)\n",
                           valid_entries, t, p, i, get_value(c), get_card_color(c));
                    
                    available_cards[valid_entries] = c;
                    teams[valid_entries] = t;
                    players[valid_entries] = p;
                    cards[valid_entries] = i;
                    valid_entries++;
                }
            }
        }
    }

    if (valid_entries == 0) {
        printf("Aucune carte disponible dans les mains des joueurs.\n");
        return NULL;
    }

    // Demander sélection
    int choice;
    printf("\nChoisissez une carte à cibler (0-%d) : ", valid_entries-1);
    
    while (1) {
        if (scanf("%d", &choice) != 1) {
            // Nettoyer le buffer en cas d'entrée invalide
            while (getchar() != '\n');
            printf("Entrée invalide. Veuillez entrer un nombre entre 0 et %d : ", valid_entries-1);
            continue;
        }
        
        if (choice >= 0 && choice < valid_entries) {
            break;
        }
        printf("Choix invalide. Veuillez entrer un nombre entre 0 et %d : ", valid_entries-1);
    }

    return available_cards[choice];
}


int main() {
    srand(time(NULL)); 
    setup_signal_handler();
    int score0 = 0; 
    int score1 = 0; 

    plateau = create_board(); // Utiliser la variable globale, pas en déclarer une nouvelle
    // Initialiser les players ici (ils sont déjà déclarés globalement)

    // Créer un deck complet avec 4 cartes de chaque valeur (1-5)
    //TACHE E4 : on ajoute les cartes spéciales dans le deck
    card deck[33];
    for (int i = 0; i < 20; i++) {
        deck[i] = create_card();
        set_value(deck[i], (i / 4) + 1); // 0-3 → 1, 4-7 → 2, 8-11 → 3, 12-15 → 4, 16-19 → 5
    }

    deck[20]=create_special_card("Thuy Vo","Choisissez une carte posée ce tour-ci, elle devient un 1 rouge");
    deck[21]=create_special_card("David Roussel","Choisissez une carte posée ce tour-ci, elle devient un 2 noir");
    deck[22]=create_special_card("Abass Sagna","Choisissez une carte posée ce tour-ci, elle devient un 3 sans couleur");
    deck[23]=create_special_card("Renaud Rioboo","Choisissez une carte posée ce tour-ci, elle devient un 4 rouge");
    deck[24]=create_special_card("Kevin Goilard", "Choisissez une carte posée ce tour-ci, elle devient un 5 noir");
    deck[25]=create_special_card("Laurence Bourard", "Inversez le pari de toutes les joueuses");
    deck[26]=create_special_card("Vincent Fagnon", "Les cartes de valeur 2 deviennent de valeur 5 et inversement");
    deck[27]=create_special_card("Fetia Bannour","Retirez un tour du jeu");
    deck[28]=create_special_card("Lucienne Pacave","CHoisissez une carte mise de côté et mettez là devant un adversaire avec les cartes qu il a joué ce tour-ci");
    deck[29]=create_special_card("Lawanda Gaydu","Choisissez une carte mise de côté et mettez là devant vous avec les cartes que vous avez jouées ce tour-ci");
    deck[30]=create_special_card("Dimitri Watel","La couleur de tous les paris est remplacée par noir");
    deck[31]=create_special_card("Cyril Benezet","La couleur de tous les paris est remplacée par rouge");
    deck[32]=create_special_card("Marie Szafranski","La couleur de tous les paris est remplacée par multicolore");

    
    // Mélanger le deck
    for (int i = 0; i < 33; i++) {
        int j = rand() % 33;
        card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
    
    // Distribuer les cartes
    int card_index = 0;
    for (int t = 0; t < NUM_TEAMS; t++) {
        add_team(plateau);
        for (int p = 0; p < PLAYERS_PER_TEAM; p++) {
            players[t][p] = create_player();
            initialise_player_jetons(players[t][p]); //TACHE E3
            add_player_to_team(plateau, t, players[t][p]);
            
            // Distribuer 5 cartes à chaque joueur
            for (int i = 0; i < INITIAL_CARDS; i++) {
                add_card_to_hand(players[t][p], deck[card_index++]);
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
                pari_jetons(p, mise);
            }
        }

        
        
        for (int t = 0; t < NUM_TEAMS; t++) {
            for (int p = 0; p < PLAYERS_PER_TEAM; p++) {
                player pl = players[t][p];
                int cards_played_so_far = INITIAL_CARDS - get_size_of_hand(pl);
                int max_cards_to_play = 2; // Maximum 2 cartes par tour
                                           
                // Limiter à 2 cartes par tour et 5 au total
                if (cards_played_so_far + max_cards_to_play > 5) {
                    max_cards_to_play = 5 - cards_played_so_far;
                }

                int nb = ask_number_of_played_cards(pl);
                // S'assurer que le joueur ne joue pas plus que le maximum autorisé
                if (nb > max_cards_to_play) {
                    printf("Vous ne pouvez pas jouer plus de %d cartes ce tour-ci.\n", max_cards_to_play);
                    nb = max_cards_to_play;
                }

                for (int i = 0; i < nb && !quit_requested; i++) {
                    card chosen = ask_card(pl);

                    play_card(pl, chosen);

                    //TACHE E4

                    if (is_special_card(chosen)){
                        char* nom_carte = get_special_card_name(chosen);

                        if (strcmp(nom_carte, "Thuy Vo") == 0){
                            card cible = ask_target_card(plateau);     //demander quelle carte modifier

                            while (cible == NULL) {
                                printf("La carte ciblée est invalide, choisissez-en une autre.\n");
                                cible = ask_target_card(plateau); // Redemander une carte valide
                            }

                            thuy_vo(cible);
                        }

                        else if (strcmp(nom_carte, "David Roussel") == 0) {
                            card cible = ask_target_card(plateau);     //demander quelle carte modifier

                            while (cible == NULL) {
                                printf("La carte ciblée est invalide, choisissez-en une autre.\n");
                                cible = ask_target_card(plateau); // Redemander une carte valide
                            }

                            david_roussel(cible);
                        }

                        else if (strcmp(nom_carte, "Abass Sagna") == 0) {
                            card cible = ask_target_card(plateau);     //demander quelle carte modifier

                            while (cible == NULL) {
                                printf("La carte ciblée est invalide, choisissez-en une autre.\n");
                                cible = ask_target_card(plateau); // Redemander une carte valide
                            }

                            abass_sagna(cible);
                        }

                        else if (strcmp(nom_carte, "Renaud Rioboo") == 0) {
                            card cible = ask_target_card(plateau);     //demander quelle carte modifier

                            while (cible == NULL) {
                                printf("La carte ciblée est invalide, choisissez-en une autre.\n");
                                cible = ask_target_card(plateau); // Redemander une carte valide
                            }

                            renaud_rioboo(cible);
                        }

                        else if (strcmp(nom_carte, "Kevin Goilard") == 0) {
                            card cible = ask_target_card(plateau);     //demander quelle carte modifier

                            while (cible == NULL) {
                                printf("La carte ciblée est invalide, choisissez-en une autre.\n");
                                cible = ask_target_card(plateau); // Redemander une carte valide
                            }

                            kevin_goilard(cible);
                        }

                        else if (strcmp(nom_carte, "Laurence Bourard") == 0) {
                            laurence_bourard(plateau);
                        }

                        else if (strcmp(nom_carte, "Vincent Fagnon") == 0) {
                            vincent_fagnon(plateau);
                        }

                        else if (strcmp(nom_carte, "Fetia Bannour") == 0) {
                            tour = fetia_bannour(tour);
                        }

                        else if (strcmp(nom_carte, "Lucienne Pacave") == 0) {
                            int team_id = t;
                            lucienne_pacave(plateau, team_id);
                        }

                        else if (strcmp(nom_carte, "Lawanda Gaydu") == 0) {
                            int team_id = t;
                            int player_id = p;
                            lawanda_gaydu(plateau, team_id, player_id);
                        }

                        else if (strcmp(nom_carte, "Dimitri Watel") == 0) {
                            dimitri_watel(plateau);
                        }

                        else if (strcmp(nom_carte, "Cyril Benezet") == 0) {
                            cyril_benezet(plateau);
                        }

                        else if (strcmp(nom_carte, "Marie Szafranski") == 0) {
                            marie_szafranski(plateau);
                        }
                    }

                    remove_card_from_hand(pl, chosen); // Pour ne pas la rejouer
                     
                }
            }
             
        }
         

        int score0_n = sum_played_cards_by_color(plateau, 0,'n');//Tâche E.2
        int score1_n = sum_played_cards_by_color(plateau, 1,'n');//Tâche E.2

        int score0_r = sum_played_cards_by_color(plateau, 0,'r');//Tâche E.2
        int score1_r = sum_played_cards_by_color(plateau, 1,'r');//Tâche E.2

        int score0_m = score0_n + score0_r ;//Tâche E.2
        int score1_m = score1_n + score1_r ;//Tâche E.2      


        printf("Équipe 0 a joué : %d noir et %d rouge donc %d points\n", score0_n, score0_r, score0_m);//Tâche E.2
        printf("Équipe 1 a joué : %d noir et %d rouge donc %d points\n", score1_n, score1_r, score1_m);//Tâche E.2

        apply_points_color(plateau, players, score0_n, score0_r, score0_m, score1_n, score1_r, score1_m);////Tâche E.2

        for (int t = 0; t < NUM_TEAMS; t++) {
            for (int p = 0; p < PLAYERS_PER_TEAM; p++) {
                collect_played_cards(plateau, players[t][p]);
            }
        }

    }

//TACHE E3 - calcul score
    int winning_team = -1;
        if (score0 > score1) {
            winning_team = 0;
        } else if (score1 > score0) {
            winning_team = 1;
        }

    //TACHE E3 -  Résolution des mises 
    if (winning_team != -1) {
        for (int i = 0; i < NUM_TEAMS; i++) {
            for (int j = 0; j < PLAYERS_PER_TEAM; j++) {
                player p = get_player(plateau, i, j);
                int pari = get_slate(p); 
                int victoire_reelle = (i == winning_team); 
                resolve_bet(p, pari == victoire_reelle);
            }
        }
    }

    // Fin de partie
    display_board(plateau);
    display_end_game(plateau);

    //TACHE E3 - deduction equipe gagnante
    int max_jetons = -1;
    int equipe_gagnante = -1;

    for (int i = 0; i < NUM_TEAMS; i++) {
        int total_jetons = 0;
    for (int j = 0; j < PLAYERS_PER_TEAM; j++) {
        total_jetons += num_jetons(players[i][j]);
    }

    printf("Équipe %d a %d jetons au total.\n", i, total_jetons);

    if (total_jetons > max_jetons) {
        max_jetons = total_jetons;
        equipe_gagnante = i;
    }
}

printf("\nL'équipe gagnante est' %d avec %d jetons\n", equipe_gagnante, max_jetons);


    // Utiliser clean_up au lieu de répéter le code de libération
    clean_up();
    
    return EXIT_SUCCESS;
}


