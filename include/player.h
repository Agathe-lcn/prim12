#ifndef PLAYER_H
#define PLAYER_H

#include "card.h"

struct player;
typedef struct player player;

player create_player();

void free_player(player p);

int get_player_id(player p);

player get_player_by_id(int n);

void add_card_to_hand(player p, card c);

int get_size_of_hand(player p);

card get_card_in_hand(player p, int card_index);

void remove_card_from_hand(player p, card c);

void play_card(player p, card c);

int get_numbers_of_played_cards(player p);

card get_played_card(player p, int card_index);

void remove_player_card(player p, card c);

int get_slate(player p);

void set_slate(player p, int n);

#endif