#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <stdbool.h>
#include <string.h>

#define SCREEN_WIDTH 1200
#define SCREEN_HEIGHT 800
#define CARD_WIDTH 80
#define CARD_HEIGHT 120
#define PLAYERS_PER_TEAM 2
#define NUM_TEAMS 2
#define NUM_TURNS 3
#define INITIAL_CARDS 5

// Structures de données pour le jeu
typedef struct {
    int id;
    int value;
} Card;

typedef struct {
    int id;
    Card* hand;
    int hand_size;
    Card* played_cards;
    int played_size;
    int bet;
} Player;

typedef struct {
    int nb_teams;
    Player*** teams;
    int* players_per_team;
    Card* discarded_cards;
    int discarded_count;
    int* scores;
} Board;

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

// État du jeu
Board* game_board = NULL;
Player* players[NUM_TEAMS][PLAYERS_PER_TEAM];
int current_player_team = 0;
int current_player_index = 0;
int game_phase = 0; // 0 = placement des paris, 1 = jeu des cartes, 2 = résultats
int cards_to_play = 0;
Card* selected_card = NULL;
int turn = 0;

// Prototypes de fonctions
void initialize_game();
void initialize_sdl();
void cleanup_sdl();
void render_game();
void handle_events();
void render_card(Card* card, int x, int y, bool highlight);
void render_text(const char* text, int x, int y, TTF_Font* font, SDL_Color color);
void render_button(const char* text, int x, int y, int width, int height, bool hover);
void next_player();
void calculate_scores();
void reset_for_next_turn();
void play_card(Card* card);
void make_bet(int bet);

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
    // Création du plateau de jeu
    game_board = malloc(sizeof(Board));
    game_board->nb_teams = NUM_TEAMS;
    game_board->players_per_team = malloc(NUM_TEAMS * sizeof(int));
    game_board->scores = malloc(NUM_TEAMS * sizeof(int));
    game_board->teams = malloc(NUM_TEAMS * sizeof(Player**));
    
    for (int t = 0; t < NUM_TEAMS; t++) {
        game_board->players_per_team[t] = PLAYERS_PER_TEAM;
        game_board->scores[t] = 0;
        game_board->teams[t] = malloc(PLAYERS_PER_TEAM * sizeof(Player*));
        
        for (int p = 0; p < PLAYERS_PER_TEAM; p++) {
            Player* player = malloc(sizeof(Player));
            player->id = t * PLAYERS_PER_TEAM + p;
            player->hand = malloc(10 * sizeof(Card));
            player->hand_size = INITIAL_CARDS;
            player->played_cards = malloc(5 * sizeof(Card));
            player->played_size = 0;
            player->bet = -1; // Pas encore parié
            
            // Initialiser les cartes du joueur
            for (int i = 0; i < INITIAL_CARDS; i++) {
                player->hand[i].id = i;
                player->hand[i].value = rand() % 5 + 1; // Valeurs de 1 à 5
            }
            
            players[t][p] = player;
            game_board->teams[t][p] = player;
        }
    }
    
    // Initialiser les cartes mises de côté
    game_board->discarded_cards = malloc(50 * sizeof(Card));
    game_board->discarded_count = 0;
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
    
    font = TTF_OpenFont("arial.ttf", 24);
    title_font = TTF_OpenFont("arial.ttf", 32);
    if (!font || !title_font) {
        printf("Failed to load fonts! Using fallback.\n");
        font = TTF_OpenFont(NULL, 24);
        title_font = TTF_OpenFont(NULL, 32);
    }
}

void cleanup_sdl() {
    for (int t = 0; t < NUM_TEAMS; t++) {
        for (int p = 0; p < PLAYERS_PER_TEAM; p++) {
            free(players[t][p]->hand);
            free(players[t][p]->played_cards);
            free(players[t][p]);
        }
        free(game_board->teams[t]);
    }
    
    free(game_board->players_per_team);
    free(game_board->scores);
    free(game_board->teams);
    free(game_board->discarded_cards);
    free(game_board);
    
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
    
    // Afficher les scores des équipes
    for (int t = 0; t < NUM_TEAMS; t++) {
        char score_text[50];
        sprintf(score_text, "Equipe %d: %d points", t+1, game_board->scores[t]);
        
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
    if (game_phase == 0) phase_text = "Phase: Paris";
    else if (game_phase == 1) phase_text = "Phase: Jeu des cartes";
    else phase_text = "Phase: Résultats";
    render_text(phase_text, SCREEN_WIDTH/2, 120, font, TEXT_COLOR);
    
    // Afficher le joueur actuel
    Player* current_player = players[current_player_team][current_player_index];
    char player_text[50];
    sprintf(player_text, "Joueur: Equipe %d - Joueur %d", 
            current_player_team+1, current_player_index+1);
    render_text(player_text, SCREEN_WIDTH/2, 160, font, TEXT_COLOR);
    
    // Afficher les cartes du joueur actuel
    render_text("Votre main:", 100, 220, font, TEXT_COLOR);
    for (int i = 0; i < current_player->hand_size; i++) {
        bool highlight = (selected_card == &current_player->hand[i]);
        render_card(&current_player->hand[i], 100 + i * (CARD_WIDTH + 10), 260, highlight);
    }
    
    // Afficher les cartes jouées par le joueur actuel
    render_text("Cartes jouées:", 100, 420, font, TEXT_COLOR);
    for (int i = 0; i < current_player->played_size; i++) {
        render_card(&current_player->played_cards[i], 100 + i * (CARD_WIDTH + 10), 460, false);
    }
    
    // Afficher les boutons selon la phase du jeu
    int mouse_x, mouse_y;
    SDL_GetMouseState(&mouse_x, &mouse_y);
    
    if (game_phase == 0) { // Phase de paris
        render_text("Faites votre pari:", SCREEN_WIDTH/2, 550, font, TEXT_COLOR);
        
        bool hover_victory = (mouse_x > SCREEN_WIDTH/2 - 150 && mouse_x < SCREEN_WIDTH/2 - 50 &&
                             mouse_y > 600 && mouse_y < 650);
        render_button("Victoire", SCREEN_WIDTH/2 - 150, 600, 100, 50, hover_victory);
        
        bool hover_defeat = (mouse_x > SCREEN_WIDTH/2 + 50 && mouse_x < SCREEN_WIDTH/2 + 150 &&
                            mouse_y > 600 && mouse_y < 650);
        render_button("Défaite", SCREEN_WIDTH/2 + 50, 600, 100, 50, hover_defeat);
    } 
    else if (game_phase == 1) { // Phase de jeu des cartes
        char cards_text[50];
        sprintf(cards_text, "Cartes à jouer: %d", cards_to_play);
        render_text(cards_text, SCREEN_WIDTH/2, 550, font, TEXT_COLOR);
        
        if (cards_to_play > 0) {
            render_text("Sélectionnez une carte", SCREEN_WIDTH/2, 600, font, TEXT_COLOR);
        }
        
        bool hover_confirm = (mouse_x > SCREEN_WIDTH/2 - 100 && mouse_x < SCREEN_WIDTH/2 + 100 &&
                             mouse_y > 650 && mouse_y < 700);
        render_button("Confirmer", SCREEN_WIDTH/2 - 100, 650, 200, 50, hover_confirm);
    }
    else { // Phase de résultats
        render_text("Tour terminé!", SCREEN_WIDTH/2, 550, font, TEXT_COLOR);
        
        bool hover_next = (mouse_x > SCREEN_WIDTH/2 - 100 && mouse_x < SCREEN_WIDTH/2 + 100 &&
                          mouse_y > 650 && mouse_y < 700);
        render_button("Tour Suivant", SCREEN_WIDTH/2 - 100, 650, 200, 50, hover_next);
    }
    
    SDL_RenderPresent(renderer);
}

void handle_events(SDL_Event* e) {
    int mouse_x, mouse_y;
    SDL_GetMouseState(&mouse_x, &mouse_y);
    
    Player* current_player = players[current_player_team][current_player_index];
    
    if (e->type == SDL_MOUSEBUTTONDOWN) {
        if (game_phase == 0) { // Phase de paris
            // Bouton Victoire
            if (mouse_x > SCREEN_WIDTH/2 - 150 && mouse_x < SCREEN_WIDTH/2 - 50 &&
                mouse_y > 600 && mouse_y < 650) {
                make_bet(1);
            }
            // Bouton Défaite
            else if (mouse_x > SCREEN_WIDTH/2 + 50 && mouse_x < SCREEN_WIDTH/2 + 150 &&
                     mouse_y > 600 && mouse_y < 650) {
                make_bet(0);
            }
        }
        else if (game_phase == 1) { // Phase de jeu des cartes
            // Sélection de carte
            for (int i = 0; i < current_player->hand_size; i++) {
                int card_x = 100 + i * (CARD_WIDTH + 10);
                int card_y = 260;
                
                if (mouse_x > card_x && mouse_x < card_x + CARD_WIDTH &&
                    mouse_y > card_y && mouse_y < card_y + CARD_HEIGHT) {
                    selected_card = &current_player->hand[i];
                    break;
                }
            }
            
            // Bouton Confirmer
            if (mouse_x > SCREEN_WIDTH/2 - 100 && mouse_x < SCREEN_WIDTH/2 + 100 &&
                mouse_y > 650 && mouse_y < 700) {
                if (selected_card && cards_to_play > 0) {
                    play_card(selected_card);
                    selected_card = NULL;
                }
                
                // Passer au joueur suivant si toutes les cartes ont été jouées
                if (cards_to_play == 0) {
                    next_player();
                }
            }
        }
        else if (game_phase == 2) { // Phase de résultats
            // Bouton Tour Suivant
            if (mouse_x > SCREEN_WIDTH/2 - 100 && mouse_x < SCREEN_WIDTH/2 + 100 &&
                mouse_y > 650 && mouse_y < 700) {
                reset_for_next_turn();
            }
        }
    }
}

void render_card(Card* card, int x, int y, bool highlight) {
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
    char value_str[3];
    sprintf(value_str, "%d", card->value);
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
            
            // Tous les joueurs ont joué, passer à la phase suivante
            if (game_phase == 0) {
                game_phase = 1; // Passer à la phase de jeu des cartes
                
                // Déterminer combien de cartes chaque joueur doit jouer
                for (int t = 0; t < NUM_TEAMS; t++) {
                    for (int p = 0; p < PLAYERS_PER_TEAM; p++) {
                        players[t][p]->played_size = 0;
                    }
                }
                
                cards_to_play = 2; // Chaque joueur joue 2 cartes par défaut
            }
            else if (game_phase == 1) {
                game_phase = 2; // Passer à la phase de résultats
                calculate_scores();
            }
        }
    }
}

void make_bet(int bet) {
    Player* current_player = players[current_player_team][current_player_index];
    current_player->bet = bet;
    next_player();
}

void play_card(Card* card) {
    Player* current_player = players[current_player_team][current_player_index];
    
    // Déplacer la carte de la main vers les cartes jouées
    current_player->played_cards[current_player->played_size] = *card;
    current_player->played_size++;
    
    // Supprimer la carte de la main
    for (int i = 0; i < current_player->hand_size; i++) {
        if (&current_player->hand[i] == card) {
            for (int j = i; j < current_player->hand_size - 1; j++) {
                current_player->hand[j] = current_player->hand[j+1];
            }
            current_player->hand_size--;
            break;
        }
    }
    
    cards_to_play--;
}

void calculate_scores() {
    int scores[NUM_TEAMS] = {0};
    
    // Calculer les scores bruts
    for (int t = 0; t < NUM_TEAMS; t++) {
        for (int p = 0; p < PLAYERS_PER_TEAM; p++) {
            Player* player = players[t][p];
            for (int c = 0; c < player->played_size; c++) {
                scores[t] += player->played_cards[c].value;
            }
        }
    }
    
    // Appliquer les paris
    for (int t = 0; t < NUM_TEAMS; t++) {
        for (int p = 0; p < PLAYERS_PER_TEAM; p++) {
            Player* player = players[t][p];
            
            if (player->bet == 1) { // Pari victoire
                if (scores[t] > scores[(t+1)%2]) {
                    game_board->scores[t]++;
                }
            }
            else if (player->bet == 0) { // Pari défaite
                if (scores[t] < scores[(t+1)%2]) {
                    game_board->scores[t]++;
                }
            }
        }
    }
}

void reset_for_next_turn() {
    turn++;
    
    if (turn >= NUM_TURNS) {
        // Fin du jeu
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, 
                                "Fin du jeu", 
                                "La partie est terminée!",
                                window);
        exit(0);
    }
    
    // Réinitialiser pour le prochain tour
    game_phase = 0;
    current_player_team = 0;
    current_player_index = 0;
    cards_to_play = 0;
    selected_card = NULL;
    
    // Réinitialiser les joueurs
    for (int t = 0; t < NUM_TEAMS; t++) {
        for (int p = 0; p < PLAYERS_PER_TEAM; p++) {
            Player* player = players[t][p];
            player->bet = -1;
            player->played_size = 0;
            
            // Réapprovisionner la main si nécessaire
            if (player->hand_size < 5) {
                for (int i = player->hand_size; i < 5; i++) {
                    player->hand[i].id = i;
                    player->hand[i].value = rand() % 5 + 1;
                }
                player->hand_size = 5;
            }
        }
    }
}