#ifndef PLAYER_H
#define PLAYER_H

#include "card.h"


typedef struct splayer* player;

/**
 * \brief crée et renvoie une joueuse sans carte en main, sans carte posée et avec une ardoise vide
 * \return une joueuse initalisée */

player create_player();

/**
 * \brief libère toute la mémoire allouée à la joueuse donnée en entrée
 * \param p une joueuse */

void free_player(player p);

/**
 * \brief renvoie l'identifiant de la joueuse
 * \param p une joueuse
 * \return l'identifiant de la joueuse */

int get_player_id(player p);

/**
 * \brief renvoie la joueuse dont l'identifiant a été donné en entrée
 * \param n un entier
 * \return la joueuse dont l'identifiant a été donné en entier */

player get_player_by_id(int n);

/**
 * \brief ajoute la carte à la main de la joueuse
 * \details ne modfie pas les cartes mises de côté ou les cartes posées sur la table
 * chaque fonction se voit attribuer un index
 * \param p une joueuse
 * \param c une carte */

void add_card_to_hand(player p, card c);

/**
 * \brief renvoie le nombre de cartes dans la main de la joueuse
 * \param p une joueuse
 * \return le nombre de cartes dans la main de la joueuse */

int get_size_of_hand(player p);

/**
 * \brief renvoie la carte de la main de la joueuse dont l'indice est card_index
 * \param p une joueuse
 * \param card_index l'indice de la carte
 * \return la carte de la joueuse d'indice card_index */

card get_card_in_hand(player p, int card_index);

/**
 * \brief supprime la carte de la main de la joueuse
 * \param p une joueuse
 * \param c une carte */

void remove_card_from_hand(player p, card c);

/**
 * \brief ajoute la carte aux cartes sur la table par la joueuse
 * \details ne modifie pas les cartes mises de côté ou le carte en main. chaque carte se voit attribuer un index
 * \param p une joueuse
 * \param c une carte */

void play_card(player p, card c);

/**
 * \brief renvoie le nombre de cartes jouées posées sur la table de la joueuse
 * \param p une joueuse
 * \return le nombre de cartes jouées posées sur la table de la joueuse */

int get_number_of_played_cards(player p);

/**
 * \brief renvoie la carte jouée et posée sur la table par la joueuse dont l'indice est card_index
 * \param p une joueuse
 * \param card_index l'indice de la carte
 * \return la carte posée sur la table */

card get_played_card(player p, int card_index);

/**
 * \brief supprime la carte de la table de la joueuse
 * \details les cartes se voient réattribuer un index de sorte que les index soient entre 0 et le nombre de cartes posées moins une
 * \param p une joueuse
 * \param c une carte */

void remove_played_card(player p, card c);

/**
 * \brief renvoie le pari de la joueuse écrit sur son ardoise, codé avec un entier
 * \param p une joueuse
 * \return renvoie le pari de la joueuse */

int get_slate(player p);


// /!\ Tâche E.2
/**
 * \brief renvoie le pari de couleur de la joueuse écrit sur son ardoise, codé avec un caractère
 * \param p une joueuse
 * \return renvoie le pari de la joueuse */
char get_slate_color(player p);

/**
 * \brief remplace le pari de la joueuse par le pari codé avec l'entier donné en entrée
 * \param p une joueuse
 * \n le pari de la joueuse */

void set_slate(player p, int n);


// /!\ Tâche E.2
/**
 * \brief remplace le pari de la joueuse par le pari de coouleur donné en entrée
 * \param p une joueuse
 * \n le pari de la joueuse */

 void set_slate_color(player p, char* c);

 
//Tâche E3

/**
*\brief initialise les jetons d'une joueuse 20 au depart et 0 mise
*\param p une joueuse
*/
void initialise_player_jetons(player p);

/**
*\brief donne le nbr de jetons d'une joueuse
*\param p une joueuse
*/
int num_jetons(player p);

/**
*\brief donne le pari de jetons de la joueuse et en deduit les jetons restants
*\param p une joueuse
*/
void pari_jetons (player p, int mise);

/**
*\brief réactualise les jetons de la joueuse en fonction de si elle a perdu ou gagne
*\param p une joueuse
*/
void resolve_bet (player p, int victoire_reelle);

#endif // PLAYER_H