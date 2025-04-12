#include <stdlib.h>
#include <string.h>

#include "../include/player.h"

struct splayer{
    int id; 
    card *en_main;  //les cartes que la joueuse a en main
    card *table;    //les cartes que la joueuse a posé sur la table
    char *ardoise;
    int nb_cartes_main;
    int nb_cartes_table;
};

player joueuses[4];     //pour stocker l'ensemble des joueueses
static int indice = 0;         //pour stocker une joueuse dans le tableau joueuses 
static int id = 0;             //pour afffecter un indice unique aux joueuses


player create_player(){
    player p = malloc(sizeof(struct splayer)); //on crée une nouvelle joueuse
    p->nb_cartes_main = 0;  //on initialise ses caractéristiques
    p->nb_cartes_table = 0;
    p->id = id;
    p->en_main = malloc(1000*sizeof(card));
    p->table = malloc(1000*sizeof(card));
    p->ardoise = malloc(100*sizeof(char));
    joueuses[indice] = p; // on ajoute la joueuse dans le tableau des joueuses
    indice ++;  
    id ++;
    return p;
}

void free_player(player p) {
    if (p == NULL) {
        return;  // on vérifie si le pointeur est NULL
    }

    // on libère les cartes individuelles dans en_main
    if (p->en_main != NULL) {
        for (int i = 0; i < p->nb_cartes_main; i++) {
            if (p->en_main[i] != NULL) {
                free(p->en_main[i]);  // on libère chaque carte
            }
        }
        free(p->en_main);  // on libère le tableau de pointeurs
    }

    // on libère les cartes individuelles dans table
    if (p->table != NULL) {
        for (int i = 0; i < p->nb_cartes_table; i++) {
            if (p->table[i] != NULL) {
                free(p->table[i]);  // on libère chaque carte
            }
        }
        free(p->table);  // on libère le tableau de pointeurs
    }

    if (p->ardoise != NULL) {
        free(p->ardoise);  // on libère l'ardoise
    }

    free(p);  // on libère la structure joueur
}

int get_player_id(player p){
    int id = p->id; //on récupère l'id de la joueuse
    return id;
}

player get_player_by_id(int n){
    player p = malloc(sizeof(struct splayer));
    int i=0;
    while (joueuses[i]->id != n)    //on incrémente i jusqu'à ce que l'id de la joueuse i soit égale à n
        i++;
    p = joueuses[i];
    return p;
}

void add_card_to_hand(player p, card c){
    p -> en_main[p->nb_cartes_main] = c;    //on ajoute la carte dans la main de la joueuse
    p -> nb_cartes_main ++; //on compte le nombre de cartes de la joueuse
}

int get_size_of_hand(player p){
    return p->nb_cartes_main;
}

card get_card_in_hand(player p, int card_index){
    return p->en_main[card_index];
}

void remove_card_from_hand(player p, card c){
    int i = 0;
    while (p->en_main[i] != c)
        i++;
    int n = p->nb_cartes_main;
    for (int k=i; k<n - 1; k++)
        p->en_main[i] = p->en_main[i+1];    //on recomplète les cases du tableau en_main sans prendre en compte la carte c
    p->nb_cartes_main --;   //on décrémente le nombre de cartes en main de la joueuse
}

void play_card(player p, card c){
    int n = p->nb_cartes_table;
    p->table[n] = c;
}

int get_number_of_played_cards(player p){
    return p->nb_cartes_table;
}

card get_played_card(player p, int card_index){
    return p->table[card_index];
}

void remove_played_card(player p, card c){
    int i = 0;
    while (p->table[i] != c)
        i++;
    int n = p->nb_cartes_table;
    for (int k=i; k<n-1; k++)
        p->table[i] = p->table[i+1];    //on recomplète les cases du tableau table sans prendre en compte la carte c
    p->nb_cartes_table --;  //on décrémente le nombre de cartes sur le table
}

int get_slate(player p){
    return (strcmp(p->ardoise,"Victoire"));
}

void set_slate(player p, int n){
    if (n)
        p->ardoise = "Victoire";
    else
        p->ardoise = "Défaite";
}
