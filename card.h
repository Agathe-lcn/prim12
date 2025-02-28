#ifndef CARD_H
#define CARD_H

// card : type abstrait représentant une carte
typedef struct card *card;

// create_card : crée une nouvelle carte
card create_card();

// free_card : libère la mémoire allouée à une carte
void free_card(card c);

// get_card_id : renvoie l'identifiant de la carte
int get_card_id(card c);

// get_card_by_id : renvoie la carte correspondant à un identifiant donné
card get_card_by_id(int id);

// get_value : renvoie la valeur inscrite sur la carte
int get_value(card c);

// set_value : remplace la valeur inscrite sur la carte
void set_value(card c, int value);

#endif