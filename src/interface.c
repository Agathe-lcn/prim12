#include "../include/interface.h"
#include "../include/board.h"
#include "../include/player.h"
#include "../include/card.h"
#include <stdio.h>

/**
 * \brief Affiche toutes les infos du jeu (plateau, joueuses, équipes, scores, mains, paris, etc.).
 * \param b Le plateau de jeu à afficher.
 */
void display_board(board b) {
    printf("=== État du plateau ===\n");
    int num_teams = get_number_of_teams(b); // Récupère le nombre d'équipes sur le plateau
    for (int i = 0; i < num_teams; i++) {
        printf("Équipe %d - Score: %d\n", i, get_score_of_team(b, i)); // Affiche le score de l'équipe
        int num_players = get_number_of_players_in_team(b, i); // Récupère le nombre de joueuses dans l'équipe
        for (int j = 0; j < num_players; j++) {
            player p = get_player(b, i, j); // Récupère la joueuse
            printf("Joueuse %d (ID: %d):\n", j, get_player_id(p)); // Affiche l'ID de la joueuse
            printf("Main (%d cartes): ", get_size_of_hand(p)); // Affiche le nombre de cartes dans la main
            for (int k = 0; k < get_size_of_hand(p); k++) {
                card c = get_card_in_hand(p, k); // Récupère chaque carte dans la main
                printf("[ID: %d, Valeur: %d Couleur: %c ", get_card_id(c), get_value(c), get_card_color(c)); // Affiche les détails de la carte (ajout tâche E.2)

                // Tâche E.4 : Vérifie si la carte est spéciale
                if (is_special_card(c)) { 
                    printf("Spéciale: %s ", get_special_card_name(c)); // Affiche le nom de la carte spéciale
                }
                printf("] "); // Ferme l'affichage de la carte

            }
            printf("\nCartes jouées (%d cartes): ", get_number_of_played_cards(p)); // Affiche le nombre de cartes jouées
            for (int k = 0; k < get_number_of_played_cards(p); k++) {
                card c = get_played_card(p, k); // Récupère chaque carte jouée
                printf("[ID: %d, Valeur: %d, Couleur: %c] ", get_card_id(c), get_value(c), get_card_color(c)); // Affiche les détails de la carte jouée (ajout tâche E.2)
            }
            printf("\nPari: %d\n", get_slate(p)); // Affiche le pari de la joueuse
            printf("\nPari: %d\n", get_slate_color(p)); // Tâche E.2 : Affiche le pari de couleur de la joueuse
        }
    }
    printf(" =======================\n");
}

/**
 * \brief Demande à la joueuse de donner son pari et renvoie un entier encodant ce pari.
 * \param p La joueuse à qui demander le pari.
 * \return Le pari de la joueuse encodé en entier.
 */
int ask_gamble(player p) {
    int gamble;
    printf("Joueuse %d, entrez votre pari (0 pour Défaite, 1 pour Victoire) : ", get_player_id(p)); // Demande à la joueuse d'entrer son pari
    while (scanf("%d", &gamble) != 1 || (gamble != 0 && gamble != 1)) { // Vérifie que l'entrée est 0 ou 1
        printf("Entrée invalide. Veuillez entrer 0 pour Défaite ou 1 pour Victoire : ");
        while (getchar() != '\n'); // Nettoie le buffer d'entrée
    }
    set_slate(p, gamble); // Enregistre le pari de la joueuse
    return gamble; // Retourne le pari
}

//Tâche E.2
/**
 * \brief Demande à la joueuse de donner son pari et renvoie un entier encodant ce pari.
 * \param p La joueuse à qui demander le pari.
 * \return Le pari de la joueuse encodé en entier.
 */
char ask_gamble_color(player p) {
    char gamble;
    printf("Joueuse %d, entrez votre pari de couleur (n pour noir, r pour rouge, ou m pour multicolore) : ", get_player_id(p)); // Demande à la joueuse d'entrer son pari de couleur
    while (scanf("%c", &gamble) != 1 || (gamble == 'n' && gamble == 'r' && gamble == 'm')) { // Vérifie que l'entrée est n ou r ou m 
        printf("Entrée invalide. Veuillez entrer n pour noir, r pour rouge, ou m pour multicolore : ");
        while (getchar() != '\n'); // Nettoie le buffer d'entrée
    }
    set_slate_color(p, gamble); // Enregistre le pari de la joueuse
    return gamble; // Retourne le pari
}

/**
* TACHE E3
 * \brief Demande à la joueuse combien de jetons elle souhaite poser sur la table et renvoie ce nombre.
 * \param p La joueuse à qui demander le nombre de jetons.
 * \return Le nombre de jetons que la joueuse souhaite poser.
 */
 int ask_number_of_jetons(player p) {
    int jetons_paries;
    printf("Joueuse %d, combien de jetons souhaitez-vous parier ? ", get_player_id(p)); // Demande le nombre de jetons à poser
    while (scanf("%d", &jetons_paries) != 1 || jetons_paries < 0 || jetons_paries > num_jetons(p)) { // Vérifie que l'entrée est valide
        printf("Entrée invalide. Veuillez entrer un nombre valide (entre 0 et %d): ", num_jetons(p));
        while (getchar() != '\n'); // Nettoie le buffer d'entrée
    }
    return jetons_paries; // Retourne le nombre de cartes
}

/**
 * \brief Demande à la joueuse combien de cartes elle souhaite poser sur la table et renvoie ce nombre.
 * \param p La joueuse à qui demander le nombre de cartes.
 * \return Le nombre de cartes que la joueuse souhaite poser.
 */
int ask_number_of_played_cards(player p) {
    int num_cards;
    printf("Joueuse %d, combien de cartes souhaitez-vous poser sur la table ? ", get_player_id(p)); // Demande le nombre de cartes à poser
    while (scanf("%d", &num_cards) != 1 || num_cards < 0 || num_cards > get_size_of_hand(p)) { // Vérifie que l'entrée est valide
        printf("Entrée invalide. Veuillez entrer un nombre valide (entre 0 et %d): ", get_size_of_hand(p));
        while (getchar() != '\n'); // Nettoie le buffer d'entrée
    }
    return num_cards; // Retourne le nombre de cartes
}



/**
 * \brief Demande à la joueuse une carte de sa main qu'elle souhaite jouer et renvoie cette carte.
 * \param p La joueuse à qui demander la carte.
 * \return La carte que la joueuse souhaite jouer.
 */
card ask_card(player p) {
    int card_index;

    // Afficher les cartes disponibles dans la main
    printf("Joueuse %d, voici vos cartes :\n", get_player_id(p));
    for (int i = 0; i < get_size_of_hand(p); i++) {
        card c = get_card_in_hand(p, i);
        printf("Index %d: [ID: %d, Valeur: %d", i, get_card_id(c), get_value(c));

        // Tâche E.4 : Vérifie si la carte est spéciale
        if (is_special_card(c)) {
            printf(", Spéciale: %s", get_special_card_name(c)); // Affiche le nom de la carte spéciale
        }
        printf("]\n"); // Ferme l'affichage de la carte
    }

    // Demander à la joueuse de choisir une carte
    printf("Choisissez une carte à jouer (index entre 0 et %d) : ", get_size_of_hand(p) - 1);
    while (scanf("%d", &card_index) != 1 || card_index < 0 || card_index >= get_size_of_hand(p)) {
        printf("Entrée invalide. Veuillez entrer un index valide (entre 0 et %d) : ", get_size_of_hand(p) - 1);
        while (getchar() != '\n'); // Nettoie le buffer d'entrée
    }

    // Récupérer et jouer la carte choisie
    card c = get_card_in_hand(p, card_index);
    return c; // Retourne la carte jouée
}

/**
 * \brief Affiche un message de fin de jeu avec les informations associées.
 * \param b Le plateau de jeu à afficher à la fin du jeu.
 */
void display_end_game(board b) {
    printf("\n=== Fin du jeu ===\n");
    printf("Scores finaux des équipes:\n");
    for (int i = 0; i < get_number_of_teams(b); i++) {
        printf("Équipe %d: %d points\n", i, get_score_of_team(b, i)); // Affiche le score final de chaque équipe
    }
    printf("Merci d'avoir joué !\n"); // Message de remerciement
}

/**
 * \brief Affiche le message donné en entrée.
 * \param message Le message à afficher.
 */
void display_message(char *message) {
    printf("%s\n", message); // Affiche le message
}
