#include <stdlib.h>
#include <string.h>

#include "../include/player.h"

struct splayer{
    int id; 
    card *en_main;  //les cartes que la joueuse a en main
    card *table;    //les cartes que la joueuse a posé sur la table
    char *ardoise;
    char *ardoise_color; //TACHE E.2: ajout du pari de couleur 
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
    p->ardoise = ""; // Initialiser avec une chaîne vide
    p->ardoise_color = ""; //TACHE E.2: initialise avec une chaine vide
    joueuses[indice] = p; // on ajoute la joueuse dans le tableau des joueuses
    indice ++;  
    id ++;
    return p;
}

void free_player(player p) {
    if (p == NULL) return;

    // Libérer uniquement le tableau de pointeurs, pas les cartes individuelles
    if (p->en_main != NULL) {
        // NE PAS libérer les cartes individuelles, car elles sont gérées ailleurs
        free(p->en_main);
    }

    // Même chose pour les cartes sur la table
    if (p->table != NULL) {
        // NE PAS libérer les cartes individuelles
        free(p->table);
    }

    // Ne pas libérer l'ardoise si c'est une chaîne littérale
    if (p->ardoise != NULL && p->ardoise[0] != 'V' && p->ardoise[0] != 'D') {
        free(p->ardoise);
    }

    //TACHE E.2
    // Ne pas libérer l'ardoise si c'est une chaîne littérale
    if (p->ardoise_color != NULL && p->ardoise_color[0] != 'n' && p->ardoise_color[0] != 'r' && p->ardoise_color[0] != 'm') {
        free(p->ardoise_color);
    }

    for (int i = 0; i < indice; i++) {
        if (joueuses[i] == p) {
            // Décaler les suivantes
            for (int j = i; j < indice - 1; j++) {
                joueuses[j] = joueuses[j + 1];
            }
            joueuses[indice - 1] = NULL;
            indice--;
            break;
        }
    }

    free(p);

    indice --;
    id --;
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

// Correction pour remove_card_from_hand()
void remove_card_from_hand(player p, card c){
    int i = 0;
    while (i < p->nb_cartes_main && p->en_main[i] != c)
        i++;
    if (i < p->nb_cartes_main) {
        for (int k = i; k < p->nb_cartes_main - 1; k++)
            p->en_main[k] = p->en_main[k+1];
        p->nb_cartes_main--;
    }
}

void play_card(player p, card c){
    int n = p->nb_cartes_table;
    p->table[n] = c;
    p->nb_cartes_table++; // Incrémenter le nombre de cartes jouées
}

int get_number_of_played_cards(player p){
    return p->nb_cartes_table;
}

card get_played_card(player p, int card_index){
    return p->table[card_index];
}

void remove_played_card(player p, card c){
    if (p == NULL || c == NULL) return;
    
    int i = 0;
    while (i < p->nb_cartes_table && p->table[i] != c)
        i++;
    
    if (i < p->nb_cartes_table) {
        for (int k = i; k < p->nb_cartes_table - 1; k++)
            p->table[k] = p->table[k+1];
        p->nb_cartes_table--;
    }
}

int get_slate(player p){
    if (p->ardoise == NULL) return 0;
    return (strcmp(p->ardoise, "Victoire") == 0) ? 1 : 0;
}

//Tâche E.2 
char get_slate_color(player p){
    if (p->ardoise_color == NULL) return 0;
    return p->ardoise_color;
}

void set_slate(player p, int n){
    if (n)
        p->ardoise = "Victoire";
    else
        p->ardoise = "Défaite";
}

//Tâche E.2 
void set_slate_color(player p, char* c){
    if (strcmp(c, "noir"))
        p->ardoise = "n";
    if (strcmp(c, "rouge"))
        p->ardoise = "r";
    if (strcmp(c, "multicouleur"))
        p->ardoise = "m";
}

//Tâche E3
void initialise_player_jetons (player p){ //on initialise le nombre de jetons à 20 et leur pari de jetons à 0
    p -> jetons = 20; 
    p -> current_bet = 0;
}

//Tâche E3
int num_jetons(player p){
    return p->jetons;
}

//Tâche E3
void pari_jetons (player p, int mise){
    if (mise <= p -> jetons || mise > 0){
        p -> current_bet = mise; 
        p -> jetons -= mise ; //on retire la mise du nombre de jetons
    }else {
        printf ("mise invalide\n"); // la mise est invalide si elle depasse le nombre de jetons que le joueur possede ou qu'elle soit negative
        p -> current_bet = 0; 
    }
}

//Tâche E3
void resolve_bet (player p, int victoire_reelle){
    if (victoire_reelle){
        p -> jetons += p -> current_bet *2; //si elle gagne elle remporte le double de sa mise
    }
    else {
        p -> current_bet = 0; // en cas de defaite, elle perd sa mise
    }
}
