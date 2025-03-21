#include <stdlib.h>

#include "../include/card.h"

struct card{
    int id;
    int value;
};

card cartes[45];     //ensemble des cartes présentes dans le jeu
int indice = 0;     //pour stocker une carte dans le tableau cartes
int id = 0;         //pour affecter un indice unique aux cartes

card create_card(){
    card c = malloc(sizeof(struct card));
    c->id = id;
    cartes[indice] = c; 
    id++;
    indice++;
    return c;
}

void free_card(card c){
    free(c);
}

int get_card_id(card c){
    return (c->id);
}

card get_card_by_id(int id){
    card d  = malloc(sizeof(struct card));
    int i=0;
    while (cartes[i]->id != id)
        i++;
    d = cartes[i];
    return d;
}

int get_value(card c){
    return c->value;
}

void set_value(card c,int value){
    c-> value = value;
}