#include <stdlib.h>
#include <string.h>

#include "../include/card.h"

struct card{
    int id;
    int value;
    char color;// /!\ Tâche E.2 
    //je choisis que la couleur sera représentée par 1 seul caractère : n pour noir, r pour rouge et m pour multicouleur 
    //pour ne pas avoir de problème d'allocation de mémoire pour les différents mots
    int is_special; // /!\ Tâche E.4
    char *n; // /!\ Tâche E.4 : nom de la carte spéciale
    char *d; // /!\ Tâche E.4 : description de la carte spéciale
};

card cartes[45];     //ensemble des cartes présentes dans le jeu
static int indice2 = 0;     //pour stocker une carte dans le tableau cartes
static int id2 = 0;         //pour affecter un indice unique aux cartes

card create_card(){
    card c = malloc(sizeof(struct card));
    c->id = id2; //on associe un indice à la carte
    c->is_special = 0;  // /!\ Tâche E.4
    c->n = NULL;    // /!\ Tâche E.4
    c->d = NULL;    // /!\ Tâche E.4
    cartes[indice2] = c; //on ajoute la carte aux tableaux des cartes
    id2++;
    indice2++;
    return c;
}

// /!\ Nouvelles fonctions de la tâche E.4

card create_special_card(char* n, char* d){
    card c = create_card();
    c->is_special = 1;

    c->n = malloc(strlen(n) + 1);
    strcpy(c->n,n);

    c->d = malloc(strlen(d) + 1);
    strcpy(c->d,d);

    return c;
}

void free_card(card c){
    free(c->n); // /!\ Tâche E.4
    free(c->d); // /!\ Tâche E.4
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

// /!\ tâche E.2 
char* get_card_color(card c){
    char co = c->color;
    if(strcmp('n',co) == 0){
        return 'noir';
    }
    if(strcmp('r',co) == 0){
        return 'rouge';
    }
    if(strcmp('m',co) == 0){
        return 'multicouleur';
    }
}

// /!\ tâche E.2 
void set_color(card c,char col){
    c->color = col;  //on modifie la valeur de la carte
}

// /!\ Nouvelles fonctions de la tâche E.4

int is_special_card(card c) {
    return c->is_special;
}

// /!\ Nouvelles fonctions de la tâche E.4

char *get_special_card_name(card c) {
    if (c->is_special) {
        return c->n;
    }
    return NULL;
}

// /!\ Nouvelles fonctions de la tâche E.4


char *get_special_card_description(card c) {
    if (c->is_special) {
        return c->d;
    }
    return NULL;
}