#include <SDL.h>
#include <SDL_image.h>
#include <SDL_ttf.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "game.h"
#include "game_tools.h"

#define FONT "res/arial.ttf"
#define FONTSIZE 24
#define BACKGROUND "res/background.png"
#define EMPTY_IMG "res/empty.png"
#define ENDPOINT_IMG "res/endpoint.png"
#define SEGMENT_IMG "res/segment.png"
#define CORNER_IMG "res/corner.png"
#define TEE_IMG "res/tee.png"
#define CROSS_IMG "res/cross.png"

typedef enum { STATE_MENU, STATE_GAME, STATE_OPTIONS, STATE_WIN, STATE_HELP } GameState;

typedef struct {
    SDL_Rect rect;
    char text[32];
    bool hovered;
    bool clicked;
} Button;

typedef struct {
    uint i, j;
    int dir; // 1 pour clockwise, -1 pour anti-clockwise
} Move;

struct Env_t {
    game g;
    SDL_Texture* background;
    SDL_Texture* shapes[6];
    GameState state;
    Button menu_buttons[3];    // Jouer, Options, Quitter
    Button game_buttons[7];    // Mélanger, Solution, Nouveau, Compter, Undo, Redo, Retour
    Button options_buttons[3]; // Appliquer, Réinitialiser, Retour
    Button win_buttons[2];     // Boutons pour la victoire : [0] Rejouer, [1] Menu
    Button help_button;        // Bouton OK pour quitter l'aide
    char status_message[256];
    Move* move_history;        // Pile pour Undo
    int move_count, move_capacity;
    int redo_count;            // Nombre de redo possibles
    SDL_Window* win_popup;
    SDL_Renderer* ren_popup;
    bool solution_shown;       // Flag indiquant que la solution est affichée
};
typedef struct Env_t Env;

Env* init(SDL_Window* win, SDL_Renderer* ren, int argc, char* argv[]) {
    Env* env = malloc(sizeof(Env));
    if (!env) { fprintf(stderr, "Erreur : allocation mémoire\n"); exit(EXIT_FAILURE); }
    
    env->g = (argc > 1) ? game_load(argv[1]) : game_default();
    if (!env->g) { fprintf(stderr, "Erreur : chargement jeu\n"); free(env); exit(EXIT_FAILURE); }
    
    env->state = STATE_MENU;
    strcpy(env->status_message, "");
    env->solution_shown = false;
    
    env->background = IMG_LoadTexture(ren, BACKGROUND);
    env->shapes[EMPTY] = IMG_LoadTexture(ren, EMPTY_IMG);
    env->shapes[ENDPOINT] = IMG_LoadTexture(ren, ENDPOINT_IMG);
    env->shapes[SEGMENT] = IMG_LoadTexture(ren, SEGMENT_IMG);
    env->shapes[CORNER] = IMG_LoadTexture(ren, CORNER_IMG);
    env->shapes[TEE] = IMG_LoadTexture(ren, TEE_IMG);
    env->shapes[CROSS] = IMG_LoadTexture(ren, CROSS_IMG);
    
    for (int i = 0; i < 6; i++) {
        if (!env->shapes[i]) {
            fprintf(stderr, "Erreur : texture %d\n", i);
            for (int j = 0; j < i; j++) SDL_DestroyTexture(env->shapes[j]);
            if (env->background) SDL_DestroyTexture(env->background);
            game_delete(env->g);
            free(env);
            exit(EXIT_FAILURE);
        }
    }
    
    env->move_capacity = 100;
    env->move_history = malloc(env->move_capacity * sizeof(Move));
    env->move_count = env->redo_count = 0;
    
    int w, h;
    SDL_GetWindowSize(win, &w, &h);
    const char* menu_texts[] = {"Jouer", "Options", "Quitter"};
    for (int i = 0; i < 3; i++) {
        env->menu_buttons[i].rect = (SDL_Rect){w / 2 - 120, h / 2 - 90 + i * 100, 240, 80};
        strcpy(env->menu_buttons[i].text, menu_texts[i]);
        env->menu_buttons[i].hovered = env->menu_buttons[i].clicked = false;
    }
    
    const char* game_texts[] = {"Melanger", "Solution", "Nouveau", "Compter", "Undo", "Redo", "Retour"};
    for (int i = 0; i < 7; i++) {
        strcpy(env->game_buttons[i].text, game_texts[i]);
        env->game_buttons[i].hovered = env->game_buttons[i].clicked = false;
    }
    
    env->win_popup = NULL;
    env->ren_popup = NULL;
    
    return env;
}

void render_button(SDL_Renderer* ren, Button* btn, TTF_Font* font) {
    SDL_Color color = btn->hovered ? (SDL_Color){0, 255, 255, 255} : (SDL_Color){255, 255, 255, 255};
    SDL_SetRenderDrawColor(ren, 20, 20, 30, 255);
    SDL_Rect bg_rect = {btn->rect.x - 5, btn->rect.y - 5, btn->rect.w + 10, btn->rect.h + 10};
    SDL_RenderFillRect(ren, &bg_rect);
    SDL_SetRenderDrawColor(ren, btn->hovered ? 0 : 50, btn->hovered ? 255 : 150, 255, 255);
    SDL_RenderDrawRect(ren, &btn->rect);
    if (btn->clicked) {
        SDL_SetRenderDrawColor(ren, 0, 200, 200, 100);
        SDL_RenderFillRect(ren, &btn->rect);
    }
    SDL_Surface* surf = TTF_RenderUTF8_Blended(font, btn->text, color);
    SDL_Texture* tex = SDL_CreateTextureFromSurface(ren, surf);
    SDL_Rect text_rect = {btn->rect.x + (btn->rect.w - surf->w) / 2,
                         btn->rect.y + (btn->rect.h - surf->h) / 2,
                         surf->w, surf->h};
    SDL_RenderCopy(ren, tex, NULL, &text_rect);
    SDL_FreeSurface(surf);
    SDL_DestroyTexture(tex);
}

void render_win_popup(SDL_Renderer* ren, Env* env) {
    SDL_SetRenderDrawColor(ren, 10, 10, 20, 240);
    SDL_Rect bg = {0, 0, 400, 300};
    SDL_RenderFillRect(ren, &bg);
    
    TTF_Font* font = TTF_OpenFont(FONT, FONTSIZE + 10);
    if (font) {
        SDL_Color neon_color = {0, 255, 255, 255};
        SDL_Surface* win_surf = TTF_RenderUTF8_Blended(font, "Bien joué ! \xF0\x9F\x8E\x89", neon_color);
        SDL_Texture* win_tex = SDL_CreateTextureFromSurface(ren, win_surf);
        SDL_Rect win_rect = {200 - win_surf->w / 2, 50, win_surf->w, win_surf->h};
        SDL_RenderCopy(ren, win_tex, NULL, &win_rect);
        SDL_FreeSurface(win_surf);
        SDL_DestroyTexture(win_tex);
        
        env->win_buttons[0].rect = (SDL_Rect){50, 200, 120, 60};
        strcpy(env->win_buttons[0].text, "Rejouer");
        render_button(ren, &env->win_buttons[0], font);
        
        env->win_buttons[1].rect = (SDL_Rect){230, 200, 120, 60};
        strcpy(env->win_buttons[1].text, "Menu");
        render_button(ren, &env->win_buttons[1], font);
        
        TTF_CloseFont(font);
    }
    SDL_RenderPresent(ren);
}

void render_help_popup(SDL_Renderer* ren, Env* env) {
    SDL_SetRenderDrawColor(ren, 10, 10, 20, 240);
    SDL_Rect bg = {0, 0, 400, 400};
    SDL_RenderFillRect(ren, &bg);
    
    TTF_Font* font = TTF_OpenFont(FONT, FONTSIZE);
    if (font) {
        SDL_Color neon_color = {0, 255, 255, 255};
        const char* help_text[] = {
            "Commandes :",
            "Clic gauche : Tourner piece",
            "Ctrl+Z : Undo",
            "Ctrl+Y : Redo",
            "H : Afficher aide",
            "M : Melanger",
            "S : Solution",
            "N : Nouveau",
            "C : Compter solutions",
            "R : Retour au menu"
        };
        for (int i = 0; i < 10; i++) {
            SDL_Surface* surf = TTF_RenderUTF8_Blended(font, help_text[i], neon_color);
            SDL_Texture* tex = SDL_CreateTextureFromSurface(ren, surf);
            SDL_Rect rect = {20, 20 + i * 35, surf->w, surf->h};
            SDL_RenderCopy(ren, tex, NULL, &rect);
            SDL_FreeSurface(surf);
            SDL_DestroyTexture(tex);
        }
        
        env->help_button.rect = (SDL_Rect){150, 350, 100, 40};
        strcpy(env->help_button.text, "OK");
        render_button(ren, &env->help_button, font);
        
        TTF_CloseFont(font);
    }
    SDL_RenderPresent(ren);
}

void render(SDL_Window* win, SDL_Renderer* ren, Env* env) {
    int w, h;
    SDL_GetWindowSize(win, &w, &h);
    SDL_SetRenderDrawColor(ren, 10, 10, 20, 255);
    SDL_RenderClear(ren);
    SDL_RenderCopy(ren, env->background, NULL, NULL);
    
    TTF_Font* font = TTF_OpenFont(FONT, FONTSIZE);
    if (!font) { fprintf(stderr, "Erreur : police\n"); return; }
    
    if (env->state == STATE_MENU) {
        SDL_Color title_color = {0, 255, 255, 255};
        SDL_Surface* title_surf = TTF_RenderUTF8_Blended(font, "Puzzle Néon", title_color);
        SDL_Texture* title_tex = SDL_CreateTextureFromSurface(ren, title_surf);
        SDL_Rect title_rect = {w / 2 - title_surf->w / 2, 50, title_surf->w, title_surf->h};
        SDL_RenderCopy(ren, title_tex, NULL, &title_rect);
        SDL_FreeSurface(title_surf);
        SDL_DestroyTexture(title_tex);
        
        for (int i = 0; i < 3; i++) {
            render_button(ren, &env->menu_buttons[i], font);
        }
    } else if (env->state == STATE_GAME) {
        int grid_size = (w < h - 200) ? w : h - 200;
        int cell_size = grid_size / (game_nb_rows(env->g) > game_nb_cols(env->g) ? game_nb_rows(env->g) : game_nb_cols(env->g));
        int grid_w = cell_size * game_nb_cols(env->g);
        int grid_h = cell_size * game_nb_rows(env->g);
        int offset_x = (w - grid_w) / 2;
        int offset_y = (h - grid_h) / 2 - 100;
        
        SDL_SetRenderDrawColor(ren, 50, 50, 60, 255);
        for (int i = 0; i <= game_nb_rows(env->g); i++) {
            SDL_RenderDrawLine(ren, offset_x, offset_y + i * cell_size, offset_x + grid_w, offset_y + i * cell_size);
        }
        for (int j = 0; j <= game_nb_cols(env->g); j++) {
            SDL_RenderDrawLine(ren, offset_x + j * cell_size, offset_y, offset_x + j * cell_size, offset_y + grid_h);
        }
        
        for (uint i = 0; i < game_nb_rows(env->g); i++) {
            for (uint j = 0; j < game_nb_cols(env->g); j++) {
                shape s = game_get_piece_shape(env->g, i, j);
                if (s != EMPTY) { // Ne pas afficher les pièces vides
                    direction d = game_get_piece_orientation(env->g, i, j);
                    SDL_Rect rect = {offset_x + j * cell_size, offset_y + i * cell_size, cell_size, cell_size};
                    SDL_RenderCopyEx(ren, env->shapes[s], NULL, &rect, d * 90, NULL, SDL_FLIP_NONE);
                }
            }
        }
        
        int button_width = w / 10;
        int button_height = h / 15;
        int margin = w / 20;
        int total_button_width = button_width * 4 + margin * 3;
        
        for (int i = 0; i < 7; i++) {
            if (i < 4) {
                env->game_buttons[i].rect = (SDL_Rect){
                    offset_x + (grid_w - total_button_width) / 2 + i * (button_width + margin), 
                    h - button_height * 2 - margin, 
                    button_width, 
                    button_height
                };
            } else {
                env->game_buttons[i].rect = (SDL_Rect){
                    offset_x + (grid_w - total_button_width) / 2 + (i - 4) * (button_width + margin), 
                    h - button_height - margin / 2, 
                    button_width, 
                    button_height
                };
            }
            render_button(ren, &env->game_buttons[i], font);
        }
        
        if (strlen(env->status_message) > 0) {
            SDL_Color status_color = {0, 255, 255, 255};
            SDL_Surface* status_surf = TTF_RenderUTF8_Blended(font, env->status_message, status_color);
            SDL_Texture* status_tex = SDL_CreateTextureFromSurface(ren, status_surf);
            SDL_Rect status_rect = {10, 10, status_surf->w, status_surf->h};
            SDL_RenderCopy(ren, status_tex, NULL, &status_rect);
            SDL_FreeSurface(status_surf);
            SDL_DestroyTexture(status_tex);
        }
        
        if (game_won(env->g) && !env->solution_shown && !env->win_popup) {
            env->state = STATE_WIN;
            strcpy(env->status_message, "Bien joué !");
            env->win_popup = SDL_CreateWindow("Victoire", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 400, 300, SDL_WINDOW_BORDERLESS);
            env->ren_popup = SDL_CreateRenderer(env->win_popup, -1, SDL_RENDERER_ACCELERATED);
        }
    } else if (env->state == STATE_WIN && env->win_popup) {
        render_win_popup(env->ren_popup, env);
    } else if (env->state == STATE_HELP && env->win_popup) {
        render_help_popup(env->ren_popup, env);
    }
    
    TTF_CloseFont(font);
    SDL_RenderPresent(ren);
}

bool point_in_rect(int x, int y, SDL_Rect* rect) {
    return (x >= rect->x && x < rect->x + rect->w && y >= rect->y && y < rect->y + rect->h);
}

void add_move(Env* env, uint i, uint j, int dir) {
    if (env->move_count >= env->move_capacity) {
        env->move_capacity *= 2;
        env->move_history = realloc(env->move_history, env->move_capacity * sizeof(Move));
    }
    env->move_history[env->move_count++] = (Move){i, j, dir};
    env->redo_count = 0;
}

bool process(SDL_Window* win, SDL_Renderer* ren, Env* env, SDL_Event* e) {
    int w, h;
    SDL_GetWindowSize(win, &w, &h);
    int mouse_x, mouse_y;
    SDL_GetMouseState(&mouse_x, &mouse_y);
    
    if (e->type == SDL_QUIT) return true;
    
    if (e->type == SDL_KEYDOWN) {
        bool ctrl = (SDL_GetModState() & KMOD_CTRL) != 0;
        switch (e->key.keysym.sym) {
            case SDLK_z:
                if (ctrl && env->state == STATE_GAME) {
                    if (env->move_count > 0) {
                        Move m = env->move_history[--env->move_count];
                        game_play_move(env->g, m.i, m.j, -m.dir);
                        env->redo_count++;
                        strcpy(env->status_message, "Undo effectué");
                    } else {
                        strcpy(env->status_message, "Rien à annuler");
                    }
                }
                break;
            case SDLK_y:
                if (ctrl && env->state == STATE_GAME) {
                    if (env->redo_count > 0) {
                        Move m = env->move_history[env->move_count++];
                        game_play_move(env->g, m.i, m.j, m.dir);
                        env->redo_count--;
                        strcpy(env->status_message, "Redo effectué");
                    } else {
                        strcpy(env->status_message, "Rien à refaire");
                    }
                }
                break;
            case SDLK_h:
                if (env->state == STATE_GAME && !env->win_popup) {
                    env->state = STATE_HELP;
                    env->win_popup = SDL_CreateWindow("Aide", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 400, 400, SDL_WINDOW_BORDERLESS);
                    env->ren_popup = SDL_CreateRenderer(env->win_popup, -1, SDL_RENDERER_ACCELERATED);
                }
                break;
            case SDLK_m: 
                if (env->state == STATE_GAME) {
                    game_shuffle_orientation(env->g);
                    strcpy(env->status_message, "Grille mélangée !");
                    env->move_count = env->redo_count = 0;
                }
                break;
            case SDLK_s: 
                if (env->state == STATE_GAME) {
                    if (game_solve(env->g)) {
                        strcpy(env->status_message, "Solution affichée !");
                        env->solution_shown = true;
                        render(win, ren, env); // Mise à jour immédiate
                    } else {
                        strcpy(env->status_message, "Pas de solution");
                    }
                    env->move_count = env->redo_count = 0;
                }
                break;
            case SDLK_n: 
                if (env->state == STATE_GAME) { 
                    game_delete(env->g);
                    uint nb_rows = 3 + rand() % 8;
                    uint nb_cols = 3 + rand() % 8;
                    bool wrapping = rand() % 2;
                    uint nb_empty = rand() % (nb_rows * nb_cols / 2);
                    uint nb_extra = rand() % 5;
                    env->g = game_random(nb_rows, nb_cols, wrapping, nb_empty, nb_extra);
                    if (!env->g) {
                        fprintf(stderr, "Erreur : Impossible de générer un nouveau jeu.\n");
                        env->g = game_default();
                    }
                    strcpy(env->status_message, "Nouveau jeu généré !");
                    env->move_count = env->redo_count = 0;
                    env->solution_shown = false;
                }
                break;
            case SDLK_c: 
                if (env->state == STATE_GAME) {
                    char msg[50];
                    sprintf(msg, "Solutions : %u", game_nb_solutions(env->g));
                    strcpy(env->status_message, msg);
                }
                break;
            case SDLK_r: 
                if (env->state == STATE_GAME) {
                    env->state = STATE_MENU;
                    strcpy(env->status_message, "Retour au menu");
                }
                break;
        }
    }
    
    if (env->state == STATE_MENU) {
        for (int i = 0; i < 3; i++) {
            env->menu_buttons[i].hovered = point_in_rect(mouse_x, mouse_y, &env->menu_buttons[i].rect);
            if (e->type == SDL_MOUSEBUTTONDOWN && env->menu_buttons[i].hovered) {
                env->menu_buttons[i].clicked = true;
                switch (i) {
                    case 0:
                        env->state = STATE_GAME;
                        strcpy(env->status_message, "Jeu démarré !");
                        break;
                    case 1: /* Options à implémenter */ break;
                    case 2: return true;
                }
            } else if (e->type == SDL_MOUSEBUTTONUP) {
                env->menu_buttons[i].clicked = false;
            }
        }
    } else if (env->state == STATE_GAME) {
        for (int i = 0; i < 7; i++) {
            env->game_buttons[i].hovered = point_in_rect(mouse_x, mouse_y, &env->game_buttons[i].rect);
            if (e->type == SDL_MOUSEBUTTONDOWN && env->game_buttons[i].hovered) {
                env->game_buttons[i].clicked = true;
                switch (i) {
                    case 0: 
                        game_shuffle_orientation(env->g);
                        strcpy(env->status_message, "Grille mélangée !");
                        env->move_count = env->redo_count = 0;
                        break;
                    case 1: 
                        if (game_solve(env->g)) {
                            strcpy(env->status_message, "Solution affichée !");
                            env->solution_shown = true;
                            render(win, ren, env); // Mise à jour immédiate
                        } else {
                            strcpy(env->status_message, "Pas de solution");
                        }
                        env->move_count = env->redo_count = 0;
                        break;
                    case 2: 
                        game_delete(env->g);
                        uint nb_rows = 3 + rand() % 8;
                        uint nb_cols = 3 + rand() % 8;
                        bool wrapping = rand() % 2;
                        uint nb_empty = rand() % (nb_rows * nb_cols / 2);
                        uint nb_extra = rand() % 5;
                        env->g = game_random(nb_rows, nb_cols, wrapping, nb_empty, nb_extra);
                        if (!env->g) {
                            fprintf(stderr, "Erreur : Impossible de générer un nouveau jeu.\n");
                            env->g = game_default();
                        }
                        strcpy(env->status_message, "Nouveau jeu généré !");
                        env->move_count = env->redo_count = 0;
                        env->solution_shown = false;
                        break;
                    case 3: 
                        char msg[50];
                        sprintf(msg, "Solutions : %u", game_nb_solutions(env->g));
                        strcpy(env->status_message, msg);
                        break;
                    case 4: // Undo
                        if (env->move_count > 0) {
                            Move m = env->move_history[--env->move_count];
                            game_play_move(env->g, m.i, m.j, -m.dir);
                            env->redo_count++;
                            strcpy(env->status_message, "Undo effectué");
                        } else {
                            strcpy(env->status_message, "Rien à annuler");
                        }
                        break;
                    case 5: // Redo
                        if (env->redo_count > 0) {
                            Move m = env->move_history[env->move_count++];
                            game_play_move(env->g, m.i, m.j, m.dir);
                            env->redo_count--;
                            strcpy(env->status_message, "Redo effectué");
                        } else {
                            strcpy(env->status_message, "Rien à refaire");
                        }
                        break;
                    case 6: 
                        env->state = STATE_MENU;
                        strcpy(env->status_message, "Retour au menu");
                        break;
                }
            } else if (e->type == SDL_MOUSEBUTTONUP) {
                env->game_buttons[i].clicked = false;
            }
        }
        
        if (e->type == SDL_MOUSEBUTTONDOWN && !game_won(env->g)) {
            int grid_size = (w < h - 200) ? w : h - 200;
            int cell_size = grid_size / (game_nb_rows(env->g) > game_nb_cols(env->g) ? game_nb_rows(env->g) : game_nb_cols(env->g));
            int grid_w = cell_size * game_nb_cols(env->g);
            int grid_h = cell_size * game_nb_rows(env->g);
            int offset_x = (w - grid_w) / 2;
            int offset_y = (h - grid_h) / 2 - 100;
            
            if (mouse_x >= offset_x && mouse_x < offset_x + grid_w &&
                mouse_y >= offset_y && mouse_y < offset_y + grid_h) {
                uint j = (mouse_x - offset_x) / cell_size;
                uint i = (mouse_y - offset_y) / cell_size;
                if (i < game_nb_rows(env->g) && j < game_nb_cols(env->g)) {
                    env->solution_shown = false;
                    game_play_move(env->g, i, j, 1);
                    add_move(env, i, j, 1);
                    // Pas de message ici
                }
            }
        }
    } else if (env->state == STATE_WIN && env->win_popup) {
        int wx, wy;
        SDL_GetWindowPosition(env->win_popup, &wx, &wy);
        int global_x, global_y;
        SDL_GetGlobalMouseState(&global_x, &global_y);
        int rel_x = global_x - wx;
        int rel_y = global_y - wy;
        
        env->win_buttons[0].hovered = point_in_rect(rel_x, rel_y, &env->win_buttons[0].rect);
        env->win_buttons[1].hovered = point_in_rect(rel_x, rel_y, &env->win_buttons[1].rect);
        
        if (e->type == SDL_MOUSEBUTTONDOWN) {
            if (env->win_buttons[0].hovered) env->win_buttons[0].clicked = true;
            if (env->win_buttons[1].hovered) env->win_buttons[1].clicked = true;
        } else if (e->type == SDL_MOUSEBUTTONUP) {
            if (env->win_buttons[0].hovered && env->win_buttons[0].clicked) {
                SDL_DestroyRenderer(env->ren_popup);
                SDL_DestroyWindow(env->win_popup);
                env->win_popup = NULL;
                game_delete(env->g);
                env->g = game_default();
                env->state = STATE_GAME;
                env->move_count = env->redo_count = 0;
                env->solution_shown = false;
                strcpy(env->status_message, "Nouveau jeu démarré !");
                env->win_buttons[0].clicked = false;
            } else if (env->win_buttons[1].hovered && env->win_buttons[1].clicked) {
                SDL_DestroyRenderer(env->ren_popup);
                SDL_DestroyWindow(env->win_popup);
                env->win_popup = NULL;
                env->state = STATE_MENU;
                env->move_count = env->redo_count = 0;
                env->solution_shown = false;
                strcpy(env->status_message, "Retour au menu");
                env->win_buttons[1].clicked = false;
            }
        }
    } else if (env->state == STATE_HELP && env->win_popup) {
        int wx, wy;
        SDL_GetWindowPosition(env->win_popup, &wx, &wy);
        int global_x, global_y;
        SDL_GetGlobalMouseState(&global_x, &global_y);
        int rel_x = global_x - wx;
        int rel_y = global_y - wy;
        
        env->help_button.hovered = point_in_rect(rel_x, rel_y, &env->help_button.rect);
        if (e->type == SDL_MOUSEBUTTONDOWN && env->help_button.hovered) {
            env->help_button.clicked = true;
        } else if (e->type == SDL_MOUSEBUTTONUP && env->help_button.hovered && env->help_button.clicked) {
            SDL_DestroyRenderer(env->ren_popup);
            SDL_DestroyWindow(env->win_popup);
            env->win_popup = NULL;
            env->state = STATE_GAME;
            env->help_button.clicked = false;
        }
    }
    
    return false;
}

void clean(SDL_Window* win, SDL_Renderer* ren, Env* env) {
    if (env->win_popup) {
        SDL_DestroyRenderer(env->ren_popup);
        SDL_DestroyWindow(env->win_popup);
    }
    SDL_DestroyTexture(env->background);
    for (int i = 0; i < 6; i++) SDL_DestroyTexture(env->shapes[i]);
    game_delete(env->g);
    free(env->move_history);
    free(env);
}