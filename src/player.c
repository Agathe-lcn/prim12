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
    int jetons;  //TACHE E3: ajout des jetons
    int current_bet; //TACHE E3 : ajout de la notion de mise 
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

void free_player(player p){
    free(p->en_main);   //on libère la mémoire de chacunes des caractéristiques de la joueuse
    free(p->table);
    free(p->ardoise);
    free(p);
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

//Tâche E3

void initialise_player_jetons (player p){ //on initialise le nombre de jetons à 20 et leur pari de jetons à 0
    p -> jetons = 20; 
    p -> current_bet = 0;
}

void pari_jetons (player p, int mise){
    if (mise <= p -> jetons || mise > 0){
        p -> current_bet = mise; 
        p -> jetons -= mise ; //on retire la mise du nombre de jetons
    }else {
        printf ("mise invalide\n"); // la mise est invalide si elle depasse le nombre de jetons que le joueur possede ou qu'elle soit negative
        p -> current_bet = 0; 
    }
}

void resolve_bet (player p, int victoire_reelle){
    if (victoire_reelle){
        p -> jetons += p -> current_bet *2; //si elle gagne elle remporte le double de sa mise
    }
    else {
        p -> current_bet = 0; // en cas de defaite, elle perd sa mise
    }
}