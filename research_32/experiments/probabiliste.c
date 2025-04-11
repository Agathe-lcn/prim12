#include "probabiliste.h"
#include <stdlib.h>
#include <stdio.h>

/**
 * \brief Calcule la valeur moyenne des cartes jouées par une équipe.
 * \param b Le plateau de jeu.
 * \param team_id L'identifiant de l'équipe.
 * \return La valeur moyenne des cartes jouées par l'équipe.
 */
static float calculate_average_played_cards(board b, int team_id) {
    int total_value = 0; // Somme des valeurs des cartes jouées
    int total_cards = 0; // Nombre total de cartes jouées

    // Récupère le nombre de joueuses dans l'équipe
    int num_players = get_number_of_players_in_team(b, team_id);
    for (int i = 0; i < num_players; i++) {
        // Récupère la joueuse de l'équipe
        player p = get_player(b, team_id, i);

        // Récupère le nombre de cartes jouées par cette joueuse
        int num_played_cards = get_number_of_played_cards(p);
        for (int j = 0; j < num_played_cards; j++) {
            // Récupère chaque carte jouée et ajoute sa valeur au total
            card c = get_played_card(p, j);
            total_value += get_value(c);
            total_cards++;
        }
    }

    // Retourne la moyenne des valeurs des cartes jouées, ou 0.0 si aucune carte n'a été jouée
    return total_cards > 0 ? (float)total_value / total_cards : 0.0f;
}

/**
 * \brief Implémente une stratégie probabiliste pour parier et jouer des cartes.
 * \param p La joueuse qui effectue le pari et joue les cartes.
 * \param b Le plateau de jeu contenant les informations sur les équipes et les cartes mises de côté.
 * \return Un entier représentant le pari de la joueuse (0 pour Défaite, 1 pour Victoire).
 */
int probabiliste(player p, board b) {
    // Détermine l'équipe de la joueuse et l'équipe adverse
    int team_id = get_player_id(p) % 2;
    int opponent_team_id = 1 - team_id;

    // Calcule la moyenne des cartes jouées par le partenaire et les adversaires
    float partner_average = calculate_average_played_cards(b, team_id);
    float opponent_average = calculate_average_played_cards(b, opponent_team_id);
    float M = (partner_average + opponent_average) / 2; // Moyenne globale

    // Récupère les cartes en main de la joueuse
    int hand_size = get_size_of_hand(p);
    int best_value = 0; // Meilleure carte
    int second_best_value = 0; // Deuxième meilleure carte

    // Trouve les deux meilleures cartes dans la main de la joueuse
    for (int i = 0; i < hand_size; i++) {
        int value = get_value(get_card_in_hand(p, i));
        if (value > best_value) {
            second_best_value = best_value;
            best_value = value;
        } else if (value > second_best_value) {
            second_best_value = value;
        }
    }

    // Décide du pari en fonction de la somme des deux meilleures cartes
    if (best_value + second_best_value > M) {
        set_slate(p, 1); // Pari Victoire
        play_card(p, get_card_in_hand(p, best_value)); // Joue la meilleure carte
        play_card(p, get_card_in_hand(p, second_best_value)); // Joue la deuxième meilleure carte
        return 1;
    } else {
        set_slate(p, 0); // Pari Défaite
        play_card(p, get_card_in_hand(p, 0)); // Joue la plus petite carte
        return 0;
    }
}

/**
 * \brief Implémente une stratégie agressive pour parier et jouer des cartes.
 * \param p La joueuse qui effectue le pari et joue les cartes.
 * \param b Le plateau de jeu contenant les informations sur les équipes et les cartes mises de côté.
 * \return Un entier représentant le pari de la joueuse (0 pour Défaite, 1 pour Victoire).
 */
int agressive(player p, board b) {
    (void)b; // Marque le paramètre comme inutilisé pour éviter l'avertissement
    int hand_size = get_size_of_hand(p);

    if (hand_size == 0) {
        return 0; // Aucun pari possible si la main est vide
    }

    // Trouver la plus petite et la plus grande carte
    int smallest_value = get_value(get_card_in_hand(p, 0));
    int largest_value = smallest_value;

    for (int i = 1; i < hand_size; i++) {
        int value = get_value(get_card_in_hand(p, i));
        if (value < smallest_value) {
            smallest_value = value;
        }
        if (value > largest_value) {
            largest_value = value;
        }
    }

    // Calculer le pari
    if (smallest_value - 1 >= 5 - largest_value) {
        set_slate(p, 1); // Pari Victoire

        // Jouer les deux plus grandes cartes si possible
        if (hand_size >= 2) {
            int first_largest_index = -1;
            int second_largest_index = -1;

            // Trouver les indices des deux plus grandes cartes
            for (int i = 0; i < hand_size; i++) {
                int value = get_value(get_card_in_hand(p, i));
                if (first_largest_index == -1 || value > get_value(get_card_in_hand(p, first_largest_index))) {
                    second_largest_index = first_largest_index;
                    first_largest_index = i;
                } else if (second_largest_index == -1 || value > get_value(get_card_in_hand(p, second_largest_index))) {
                    second_largest_index = i;
                }
            }

            play_card(p, get_card_in_hand(p, first_largest_index));
            play_card(p, get_card_in_hand(p, second_largest_index));
        } else {
            // Jouer la seule carte restante
            play_card(p, get_card_in_hand(p, 0));
        }
    } else {
        set_slate(p, 0); // Pari Défaite

        // Jouer la plus petite carte
        for (int i = 0; i < hand_size; i++) {
            if (get_value(get_card_in_hand(p, i)) == smallest_value) {
                play_card(p, get_card_in_hand(p, i));
                break;
            }
        }
    }

    return get_slate(p);
}