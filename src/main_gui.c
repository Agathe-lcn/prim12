#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <stdbool.h>
#include <string.h>

#include "../include/board.h"
#include "../include/player.h"
#include "../include/card.h"
#include "../include/interface.h"

#define SCREEN_WIDTH 1200
#define SCREEN_HEIGHT 800
#define CARD_WIDTH 80
#define CARD_HEIGHT 120
#define PLAYERS_PER_TEAM 2
#define NUM_TEAMS 2
#define NUM_TURNS 3
#define INITIAL_CARDS 5

// Variables globales pour l'interface
SDL_Window* window = NULL;
SDL_Renderer* renderer = NULL;
TTF_Font* font = NULL;
TTF_Font* title_font = NULL;

// Couleurs
SDL_Color BACKGROUND_COLOR = {50, 50, 80, 255};
SDL_Color CARD_COLOR = {220, 220, 220, 255};
SDL_Color CARD_HIGHLIGHT = {255, 255, 200, 255};
SDL_Color TEXT_COLOR = {255, 255, 255, 255};
SDL_Color TEAM1_COLOR = {70, 130, 180, 255};
SDL_Color TEAM2_COLOR = {220, 100, 100, 255};
SDL_Color BUTTON_COLOR = {80, 180, 100, 255};
SDL_Color BUTTON_HOVER = {100, 200, 120, 255};
SDL_Color BET_COLOR = {180, 180, 100, 255};

// etat du jeu
board game_board = NULL;
player players[NUM_TEAMS][PLAYERS_PER_TEAM];
int current_player_team = 0;
int current_player_index = 0;
int game_phase = 0; // 0 = premier tour de paris, 1 = deuxieme tour de paris, 2 = jeu des cartes, 3 = resultats
int cards_to_play = 0;
card selected_card = NULL;
int turn = 0;
int bet_round = 0; // 0 = premier tour, 1 = deuxieme tour

// Prototypes de fonctions
void initialize_game();
void initialize_sdl();
void cleanup_sdl();
void render_game();
void handle_events(SDL_Event* e);
void render_card(card c, int x, int y, bool highlight);
void render_text(const char* text, int x, int y, TTF_Font* font, SDL_Color color);
void render_button(const char* text, int x, int y, int width, int height, bool hover);
void next_player();
void calculate_scores();
void reset_for_next_turn();
void play_selected_card();
void make_bet(int bet);
int sum_played_cards(int team);

int main(int argc, char* argv[]) {
    srand(time(NULL));
    initialize_game();
    initialize_sdl();
    
    bool quit = false;
    SDL_Event e;
    
    while (!quit) {
        while (SDL_PollEvent(&e) != 0) {
            if (e.type == SDL_QUIT) {
                quit = true;
            }
            handle_events(&e);
        }
        
        render_game();
        SDL_Delay(16);
    }
    
    cleanup_sdl();
    return 0;
}

void initialize_game() {
    // Creation du plateau de jeu
    game_board = create_board();
    
    // Creation des equipes et joueurs
    for (int t = 0; t < NUM_TEAMS; t++) {
        add_team(game_board);
        
        for (int p = 0; p < PLAYERS_PER_TEAM; p++) {
            players[t][p] = create_player();
            add_player_to_team(game_board, t, players[t][p]);
        }
    }
    
    // Creation et distribution des cartes
    card deck[20];
    for (int i = 0; i < 20; i++) {
        deck[i] = create_card();
        set_value(deck[i], (i / 4) + 1); // 0-3 → 1, 4-7 → 2, 8-11 → 3, 12-15 → 4, 16-19 → 5
    }
    
    // Melanger le deck
    for (int i = 0; i < 20; i++) {
        int j = rand() % 20;
        card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
    
    // Distribuer les cartes
    int card_index = 0;
    for (int t = 0; t < NUM_TEAMS; t++) {
        for (int p = 0; p < PLAYERS_PER_TEAM; p++) {
            for (int i = 0; i < INITIAL_CARDS; i++) {
                add_card_to_hand(players[t][p], deck[card_index++]);
            }
        }
    }
}

void initialize_sdl() {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        printf("SDL could not initialize! SDL_Error: %s\n", SDL_GetError());
        exit(1);
    }
    
    if (TTF_Init() == -1) {
        printf("SDL_ttf could not initialize! TTF_Error: %s\n", TTF_GetError());
        exit(1);
    }
    
    window = SDL_CreateWindow("Jeu de Cartes", 
                              SDL_WINDOWPOS_CENTERED, 
                              SDL_WINDOWPOS_CENTERED, 
                              SCREEN_WIDTH, 
                              SCREEN_HEIGHT, 
                              SDL_WINDOW_SHOWN);
    
    if (window == NULL) {
        printf("Window could not be created! SDL_Error: %s\n", SDL_GetError());
        exit(1);
    }
    
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (renderer == NULL) {
        printf("Renderer could not be created! SDL_Error: %s\n", SDL_GetError());
        exit(1);
    }
    
    font = TTF_OpenFont("src/font/arial.ttf", 24);
    title_font = TTF_OpenFont("src/font/arial.ttf", 32);
    if (!font || !title_font) {
        printf("Failed to load fonts! Using fallback.\n");
        font = TTF_OpenFont(NULL, 24);
        title_font = TTF_OpenFont(NULL, 32);
    }
}

void cleanup_sdl() {
    // Liberer les joueurs
    for (int t = 0; t < NUM_TEAMS; t++) {
        for (int p = 0; p < PLAYERS_PER_TEAM; p++) {
            if (players[t][p] != NULL) {
                free_player(players[t][p]);
            }
        }
    }
    
    // Liberer le plateau
    if (game_board != NULL) {
        free_board(game_board);
    }
    
    TTF_CloseFont(font);
    TTF_CloseFont(title_font);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    TTF_Quit();
    SDL_Quit();
}

void render_game() {
    SDL_SetRenderDrawColor(renderer, 
                           BACKGROUND_COLOR.r, 
                           BACKGROUND_COLOR.g, 
                           BACKGROUND_COLOR.b, 
                           BACKGROUND_COLOR.a);
    SDL_RenderClear(renderer);
    
    // Afficher le titre
    render_text("JEU DE CARTES", SCREEN_WIDTH/2, 30, title_font, TEXT_COLOR);
    
    // Afficher les scores des equipes
    for (int t = 0; t < get_number_of_teams(game_board); t++) {
        char score_text[50];
        sprintf(score_text, "Equipe %d: %d points", t+1, get_score_of_team(game_board, t));
        
        render_text(score_text, 
                   t == 0 ? 100 : SCREEN_WIDTH - 100, 
                   80, 
                   font, 
                   t == 0 ? TEAM1_COLOR : TEAM2_COLOR);
    }
    
    // Afficher le tour actuel
    char turn_text[30];
    sprintf(turn_text, "Tour %d/%d", turn+1, NUM_TURNS);
    render_text(turn_text, SCREEN_WIDTH/2, 80, font, TEXT_COLOR);
    
    // Afficher la phase du jeu
    const char* phase_text = "";
    if (game_phase == 0) phase_text = "Phase: Premier tour de paris";
    else if (game_phase == 1) phase_text = "Phase: Deuxieme tour de paris";
    else if (game_phase == 2) phase_text = "Phase: Jeu des cartes";
    else phase_text = "Phase: Resultats";
    render_text(phase_text, SCREEN_WIDTH/2, 120, font, TEXT_COLOR);
    
    // Afficher le joueur actuel
    player current_player = players[current_player_team][current_player_index];
    char player_text[50];
    sprintf(player_text, "Joueur: Equipe %d - Joueur %d", 
            current_player_team+1, current_player_index+1);
    render_text(player_text, SCREEN_WIDTH/2, 160, font, TEXT_COLOR);
    
    // Afficher les cartes du joueur actuel
    render_text("Votre main:", 100, 220, font, TEXT_COLOR);
    for (int i = 0; i < get_size_of_hand(current_player); i++) {
        card c = get_card_in_hand(current_player, i);
        bool highlight = (selected_card == c);
        render_card(c, 100 + i * (CARD_WIDTH + 10), 260, highlight);
    }
    
    // Afficher les cartes jouees par le joueur actuel
    render_text("Cartes jouees:", 100, 420, font, TEXT_COLOR);
    for (int i = 0; i < get_number_of_played_cards(current_player); i++) {
        card c = get_played_card(current_player, i);
        render_card(c, 100 + i * (CARD_WIDTH + 10), 460, false);
    }
    
    // Afficher les paris des joueurs
    for (int t = 0; t < get_number_of_teams(game_board); t++) {
        for (int p = 0; p < get_number_of_players_in_team(game_board, t); p++) {
            int x = t == 0 ? 100 : SCREEN_WIDTH - 200;
            int y = 120 + p * 30;
            
            player pl = get_player(game_board, t, p);
            char bet_text[50];
            const char* bet1 = get_slate(pl) == -1 ? "-" : 
                              (get_slate(pl) == 1 ? "Victoire" : "Defaite");
            const char* bet2 = "Non defini"; // Pourrait être etendu pour deux paris
            
            sprintf(bet_text, "Joueur %d: Pari=%s", p+1, bet1);
            render_text(bet_text, x, y, font, BET_COLOR);
        }
    }
    
    // Afficher les boutons selon la phase du jeu
    int mouse_x, mouse_y;
    SDL_GetMouseState(&mouse_x, &mouse_y);
    
    if (game_phase == 0 || game_phase == 1) { // Phase de paris
        render_text("Faites votre pari:", SCREEN_WIDTH/2, 550, font, TEXT_COLOR);
        
        bool hover_victory = (mouse_x > SCREEN_WIDTH/2 - 150 && mouse_x < SCREEN_WIDTH/2 - 50 &&
                             mouse_y > 600 && mouse_y < 650);
        render_button("Victoire", SCREEN_WIDTH/2 - 150, 600, 100, 50, hover_victory);
        
        bool hover_defeat = (mouse_x > SCREEN_WIDTH/2 + 50 && mouse_x < SCREEN_WIDTH/2 + 150 &&
                            mouse_y > 600 && mouse_y < 650);
        render_button("Defaite", SCREEN_WIDTH/2 + 50, 600, 100, 50, hover_defeat);
    } 
    else if (game_phase == 2) { // Phase de jeu des cartes
        if (cards_to_play == 0) {
            render_text("Combien de cartes voulez-vous jouer ?", SCREEN_WIDTH/2, 550, font, TEXT_COLOR);
            
            // Boutons pour choisir le nombre de cartes
            for (int i = 0; i <= 2; i++) {
                int btn_x = SCREEN_WIDTH/2 - 100 + i * 70;
                bool hover = (mouse_x > btn_x && mouse_x < btn_x + 60 &&
                             mouse_y > 600 && mouse_y < 650);
                char num_str[10];
                sprintf(num_str, "%d", i);
                render_button(num_str, btn_x, 600, 60, 50, hover);
            }
        } else {
            char cards_text[50];
            sprintf(cards_text, "Cartes a jouer: %d", cards_to_play);
            render_text(cards_text, SCREEN_WIDTH/2, 550, font, TEXT_COLOR);
            
            render_text("Selectionnez une carte", SCREEN_WIDTH/2, 600, font, TEXT_COLOR);
            
            bool hover_confirm = (mouse_x > SCREEN_WIDTH/2 - 100 && mouse_x < SCREEN_WIDTH/2 + 100 &&
                                 mouse_y > 650 && mouse_y < 700);
            render_button("Confirmer", SCREEN_WIDTH/2 - 100, 650, 200, 50, hover_confirm);
        }
    }
    else { // Phase de resultats
        // Afficher les scores du tour
        int score0 = sum_played_cards(0);
        int score1 = sum_played_cards(1);
        
        char score_text[100];
        sprintf(score_text, "Equipe 0: %d points, Equipe 1: %d points", score0, score1);
        render_text(score_text, SCREEN_WIDTH/2, 550, font, TEXT_COLOR);
        
        bool hover_next = (mouse_x > SCREEN_WIDTH/2 - 100 && mouse_x < SCREEN_WIDTH/2 + 100 &&
                          mouse_y > 650 && mouse_y < 700);
        render_button("Tour Suivant", SCREEN_WIDTH/2 - 100, 650, 200, 50, hover_next);
    }
    
    SDL_RenderPresent(renderer);
}

void handle_events(SDL_Event* e) {
    int mouse_x, mouse_y;
    SDL_GetMouseState(&mouse_x, &mouse_y);
    
    player current_player = players[current_player_team][current_player_index];
    
    if (e->type == SDL_MOUSEBUTTONDOWN) {
        if (game_phase == 0 || game_phase == 1) { // Phase de paris
            // Bouton Victoire
            if (mouse_x > SCREEN_WIDTH/2 - 150 && mouse_x < SCREEN_WIDTH/2 - 50 &&
                mouse_y > 600 && mouse_y < 650) {
                make_bet(1);
            }
            // Bouton Defaite
            else if (mouse_x > SCREEN_WIDTH/2 + 50 && mouse_x < SCREEN_WIDTH/2 + 150 &&
                     mouse_y > 600 && mouse_y < 650) {
                make_bet(0);
            }
        }
        else if (game_phase == 2) { // Phase de jeu des cartes
            if (cards_to_play == 0) {
                // Choix du nombre de cartes a jouer
                for (int i = 0; i <= 2; i++) {
                    int btn_x = SCREEN_WIDTH/2 - 100 + i * 70;
                    if (mouse_x > btn_x && mouse_x < btn_x + 60 &&
                        mouse_y > 600 && mouse_y < 650) {
                        cards_to_play = i;
                        if (cards_to_play == 0) {
                            next_player();
                        }
                        break;
                    }
                }
            } else {
                // Selection de carte
                for (int i = 0; i < get_size_of_hand(current_player); i++) {
                    int card_x = 100 + i * (CARD_WIDTH + 10);
                    int card_y = 260;
                    
                    if (mouse_x > card_x && mouse_x < card_x + CARD_WIDTH &&
                        mouse_y > card_y && mouse_y < card_y + CARD_HEIGHT) {
                        selected_card = get_card_in_hand(current_player, i);
                        break;
                    }
                }
                
                // Bouton Confirmer
                if (mouse_x > SCREEN_WIDTH/2 - 100 && mouse_x < SCREEN_WIDTH/2 + 100 &&
                    mouse_y > 650 && mouse_y < 700) {
                    if (selected_card && cards_to_play > 0) {
                        play_selected_card();
                        cards_to_play--;
                    }
                    
                    // Passer au joueur suivant si toutes les cartes ont ete jouees
                    if (cards_to_play == 0) {
                        next_player();
                    }
                }
            }
        }
        else if (game_phase == 3) { // Phase de resultats
            // Bouton Tour Suivant
            if (mouse_x > SCREEN_WIDTH/2 - 100 && mouse_x < SCREEN_WIDTH/2 + 100 &&
                mouse_y > 650 && mouse_y < 700) {
                reset_for_next_turn();
            }
        }
    }
}

void render_card(card c, int x, int y, bool highlight) {
    // Dessiner le rectangle de la carte
    SDL_Rect card_rect = {x, y, CARD_WIDTH, CARD_HEIGHT};
    
    if (highlight) {
        SDL_SetRenderDrawColor(renderer, 
                              CARD_HIGHLIGHT.r, 
                              CARD_HIGHLIGHT.g, 
                              CARD_HIGHLIGHT.b, 
                              CARD_HIGHLIGHT.a);
    } else {
        SDL_SetRenderDrawColor(renderer, 
                              CARD_COLOR.r, 
                              CARD_COLOR.g, 
                              CARD_COLOR.b, 
                              CARD_COLOR.a);
    }
    
    SDL_RenderFillRect(renderer, &card_rect);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderDrawRect(renderer, &card_rect);
    
    // Afficher la valeur de la carte
    char value_str[20];
    sprintf(value_str, "%d", get_card_id(c), get_value(c));
    render_text(value_str, x + CARD_WIDTH/2, y + CARD_HEIGHT/2, font, (SDL_Color){0, 0, 0, 255});
}

void render_text(const char* text, int x, int y, TTF_Font* font, SDL_Color color) {
    SDL_Surface* surface = TTF_RenderText_Solid(font, text, color);
    if (!surface) return;
    
    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    if (!texture) {
        SDL_FreeSurface(surface);
        return;
    }
    
    SDL_Rect dest_rect;
    dest_rect.x = x - surface->w/2;
    dest_rect.y = y - surface->h/2;
    dest_rect.w = surface->w;
    dest_rect.h = surface->h;
    
    SDL_RenderCopy(renderer, texture, NULL, &dest_rect);
    
    SDL_DestroyTexture(texture);
    SDL_FreeSurface(surface);
}

void render_button(const char* text, int x, int y, int width, int height, bool hover) {
    SDL_Rect button_rect = {x, y, width, height};
    
    if (hover) {
        SDL_SetRenderDrawColor(renderer, 
                              BUTTON_HOVER.r, 
                              BUTTON_HOVER.g, 
                              BUTTON_HOVER.b, 
                              BUTTON_HOVER.a);
    } else {
        SDL_SetRenderDrawColor(renderer, 
                              BUTTON_COLOR.r, 
                              BUTTON_COLOR.g, 
                              BUTTON_COLOR.b, 
                              BUTTON_COLOR.a);
    }
    
    SDL_RenderFillRect(renderer, &button_rect);
    SDL_SetRenderDrawColor(renderer, 200, 200, 200, 255);
    SDL_RenderDrawRect(renderer, &button_rect);
    
    render_text(text, x + width/2, y + height/2, font, TEXT_COLOR);
}

void next_player() {
    current_player_index++;
    
    if (current_player_index >= PLAYERS_PER_TEAM) {
        current_player_index = 0;
        current_player_team++;
        
        if (current_player_team >= NUM_TEAMS) {
            current_player_team = 0;
            
            if (game_phase == 0) {
                game_phase = 1; // Passer au deuxieme tour de paris
            }
            else if (game_phase == 1) {
                game_phase = 2; // Passer a la phase de jeu des cartes
                
                // Reinitialiser les cartes jouees pour tous les joueurs
                for (int t = 0; t < NUM_TEAMS; t++) {
                    for (int p = 0; p < PLAYERS_PER_TEAM; p++) {
                        // Simuler la suppression des cartes jouees
                        while (get_number_of_played_cards(players[t][p]) > 0) {
                            card c = get_played_card(players[t][p], 0);
                            remove_played_card(players[t][p], c);
                        }
                    }
                }
            }
            else if (game_phase == 2) {
                game_phase = 3; // Passer a la phase de resultats
                calculate_scores();
            }
        }
    }
}

void make_bet(int bet) {
    player current_player = players[current_player_team][current_player_index];
    set_slate(current_player, bet);
    next_player();
}

void play_selected_card() {
    if (!selected_card) return;
    
    player current_player = players[current_player_team][current_player_index];
    
    // Jouer la carte selectionnee
    play_card(current_player, selected_card);
    
    // Retirer la carte de la main
    remove_card_from_hand(current_player, selected_card);
    
    selected_card = NULL;
}

int sum_played_cards(int team) {
    int sum = 0;
    for (int p = 0; p < get_number_of_players_in_team(game_board, team); p++) {
        player pl = get_player(game_board, team, p);
        for (int c = 0; c < get_number_of_played_cards(pl); c++) {
            card c_card = get_played_card(pl, c);
            sum += get_value(c_card);
        }
    }
    return sum;
}

void calculate_scores() {
    int scores[NUM_TEAMS] = {0};
    
    // Calculer les scores bruts
    for (int t = 0; t < NUM_TEAMS; t++) {
        scores[t] = sum_played_cards(t);
    }
    
    // Appliquer les paris
    for (int t = 0; t < NUM_TEAMS; t++) {
        for (int p = 0; p < get_number_of_players_in_team(game_board, t); p++) {
            player pl = get_player(game_board, t, p);
            int bet = get_slate(pl);
            
            if (bet == 1) { // Pari victoire
                if (scores[t] > scores[(t+1)%2]) {
                    int current_score = get_score_of_team(game_board, t);
                    set_score_of_team(game_board, t, current_score + 1);
                }
            }
            else if (bet == 0) { // Pari defaite
                if (scores[t] < scores[(t+1)%2]) {
                    int current_score = get_score_of_team(game_board, t);
                    set_score_of_team(game_board, t, current_score + 1);
                }
            }
        }
    }
}

void reset_for_next_turn() {
    turn++;
    
    if (turn >= NUM_TURNS) {
        // Fin du jeu
        char final_scores[100];
        sprintf(final_scores, "Scores finaux:\nEquipe 0: %d points\nEquipe 1: %d points", 
                get_score_of_team(game_board, 0), get_score_of_team(game_board, 1));
        
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, 
                                "Fin du jeu", 
                                final_scores,
                                window);
        exit(0);
    }
    
    // Reinitialiser pour le prochain tour
    game_phase = 0;
    current_player_team = 0;
    current_player_index = 0;
    cards_to_play = 0;
    selected_card = NULL;
    bet_round = 0;
    
    // Reinitialiser les joueurs
    for (int t = 0; t < NUM_TEAMS; t++) {
        for (int p = 0; p < PLAYERS_PER_TEAM; p++) {
            player pl = players[t][p];
            set_slate(pl, -1); // Reinitialiser le pari
            
            // Supprimer les cartes jouees
            while (get_number_of_played_cards(pl) > 0) {
                card c = get_played_card(pl, 0);
                remove_played_card(pl, c);
            }
            
            // Reapprovisionner la main si necessaire
            if (get_size_of_hand(pl) < INITIAL_CARDS) {
            }
        }
    }
}