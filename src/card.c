#include <stdlib.h>

#include "../include/card.h"

struct card{
    int id;
    int value;
    char color;// /!\ Tâche E.2 
    //je choisis que la couleur sera représentée par 1 seul caractère : n pour noir, r pour rouge et m pour multicouleur 
    //pour ne pas avoir de problème d'allocation de mémoire pour les différents mots
};

card cartes[45];     //ensemble des cartes présentes dans le jeu
static int indice2 = 0;     //pour stocker une carte dans le tableau cartes
static int id2 = 0;         //pour affecter un indice unique aux cartes

card create_card(){
    card c = malloc(sizeof(struct card));
    c->id = id2; //on associe un indice à la carte
    cartes[indice2] = c; //on ajoute la carte aux tableaux des cartes
    id2++;
    indice2++;
    return c;
}

void free_card(card c){
    free(c);
    indice2 --;
    id2 --;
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

// /!\ Nouvelles fonctions de la tâche E.2 
char get_card_color(card c){
    return (c->color);
}

// /!\ Nouvelles fonctions de la tâche E.2 
void set_color(card c,char col){
    c->color = col;  //on modifie la valeur de la carte
}