#include <stdlib.h>

#include "../include/card.h"

struct card{
    int id;
    int value;
};

card cartes[45];     //ensemble des cartes présentes dans le jeu
static int indice2 = 0;     //pour stocker une carte dans le tableau cartes
static int id2 = 0;         //pour affecter un indice unique aux cartes

card create_card(){
    card c = malloc(sizeof(struct card));
    if (c == NULL) {
        return NULL;  // on vérifie si l'allocation a réussi
    }
    c->id = id2; //on associe un indice à la carte
    c->value= 0; //valeur par défaut
    cartes[indice2] = c; //on ajoute la carte aux tableaux des cartes
    id2++;
    indice2++;
    return c;
}

void free_card(card c){
    free(c);
    indice --;
    id --;
=========
    if (c != NULL){
        free(c); //on libère la carte
    }
>>>>>>>>> Temporary merge branch 2
}

int get_card_id(card c){
    return (c->id);
}

card get_card_by_id(int id){
    card d  = malloc(sizeof(struct card));
    int i=0;
    while (cartes[i]->id != id) //on parcourt le tableau des cartes jusqu'à obtenir une carte qui son id égal à id
        i++;
    d = cartes[i];
    return d;
}

int get_value(card c){
    return c->value;
}

void set_value(card c,int value){
    c-> value = value;  //on modifie la valeur de la carte
}