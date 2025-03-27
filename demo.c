// SDL2 Demo pour ton jeu
#include <SDL.h>
#include <SDL_image.h>  // pour charger des textures transparentes depuis PNG
#include <SDL_ttf.h>    // pour utiliser des polices TTF
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include "game.h"       // inclusion de l'en-tête de ton jeu
#include "game_tools.h" // pour game_load

/* **************************************************************** */

// Chemins vers les ressources
#define FONT "res/arial.ttf"
#define FONTSIZE 36
#define BACKGROUND "res/background.png"
#define EMPTY_IMG "res/empty.png"
#define ENDPOINT_IMG "res/endpoint.png"
#define SEGMENT_IMG "res/segment.png"
#define CORNER_IMG "res/corner.png"
#define TEE_IMG "res/tee.png"
#define CROSS_IMG "res/cross.png"

/* **************************************************************** */

// Structure pour stocker les données de l'environnement
struct Env_t {
    game g;                    // Le jeu
    SDL_Texture* background;   // Texture de fond
    SDL_Texture* shapes[6]; 
    bool show_solution;
    bool show_help;            // Afficher l’aide ?       // Afficher la solution ?  // Textures pour chaque forme (EMPTY, ENDPOINT, SEGMENT, CORNER, TEE, CROSS)
};
typedef struct Env_t Env;

/* **************************************************************** */

// Initialisation des textures et du jeu
Env* init(SDL_Window* win, SDL_Renderer* ren, int argc, char* argv[]) {
    Env* env = malloc(sizeof(struct Env_t));
    if (!env) {
        fprintf(stderr, "Erreur : allocation mémoire échouée\n");
        exit(EXIT_FAILURE);
    }

    // Charger le jeu
    if (argc > 1) {
        env->g = game_load(argv[1]);
    } else {
        env->g = game_default();
    }
    if (!env->g) {
        fprintf(stderr, "Erreur : impossible de charger le jeu\n");
        free(env);
        exit(EXIT_FAILURE);
    }

    printf("Cliquez sur une case pour tourner la pièce dans le sens horaire.\n");
    printf("Appuyez sur ESC pour quitter.\n");

    // Charger la texture de fond
    env->show_solution = false;
    env->show_help = false;
    
    env->background = IMG_LoadTexture(ren, BACKGROUND);
    if (!env->background) {
        fprintf(stderr, "Erreur : chargement de %s\n", BACKGROUND);
        game_delete(env->g);
        free(env);
        exit(EXIT_FAILURE);
    }

    // Charger les textures pour chaque forme
    env->shapes[EMPTY] = IMG_LoadTexture(ren, EMPTY_IMG);
    env->shapes[ENDPOINT] = IMG_LoadTexture(ren, ENDPOINT_IMG);
    env->shapes[SEGMENT] = IMG_LoadTexture(ren, SEGMENT_IMG);
    env->shapes[CORNER] = IMG_LoadTexture(ren, CORNER_IMG);
    env->shapes[TEE] = IMG_LoadTexture(ren, TEE_IMG);
    env->shapes[CROSS] = IMG_LoadTexture(ren, CROSS_IMG);

    // Vérifier que toutes les textures ont été chargées
    for (int i = 0; i < 6; i++) {
        if (!env->shapes[i]) {
            fprintf(stderr, "Erreur : chargement de la texture %d\n", i);
            for (int j = 0; j < i; j++) SDL_DestroyTexture(env->shapes[j]);
            SDL_DestroyTexture(env->background);
            game_delete(env->g);
            free(env);
            exit(EXIT_FAILURE);
        }
    }

    return env;
}

/* **************************************************************** */

// Affichage de l'interface graphique
void render(SDL_Window* win, SDL_Renderer* ren, Env* env) {
    int w, h;
    SDL_GetWindowSize(win, &w, &h);

    // Afficher le fond et la grille (code existant)
    SDL_RenderCopy(ren, env->background, NULL, NULL);
    // ... (code pour afficher les pièces)

    // Afficher l’aide si activée
    if (env->show_help) {
        SDL_Color color = {255, 255, 255, 255};  // Blanc
        TTF_Font* font = TTF_OpenFont("path/to/font.ttf", 24);  // Remplace par ton chemin de police
        if (font) {
            SDL_Surface* surf = TTF_RenderText_Blended(font, "Aide: Cliquez pour tourner, 'r' pour melanger, 's' pour solution, 'q' pour quitter", color);
            SDL_Texture* help_text = SDL_CreateTextureFromSurface(ren, surf);
            SDL_FreeSurface(surf);
            SDL_Rect rect;
            SDL_QueryTexture(help_text, NULL, NULL, &rect.w, &rect.h);
            rect.x = 10;  // Position en haut à gauche
            rect.y = 10;
            SDL_RenderCopy(ren, help_text, NULL, &rect);
            SDL_DestroyTexture(help_text);
            TTF_CloseFont(font);
        }
    }

    // Afficher un message si la solution est affichée
    if (env->show_solution) {
        SDL_Color color = {0, 255, 0, 255};  // Vert
        TTF_Font* font = TTF_OpenFont("path/to/font.ttf", 24);
        if (font) {
            SDL_Surface* surf = TTF_RenderText_Blended(font, "Solution affichee", color);
            SDL_Texture* sol_text = SDL_CreateTextureFromSurface(ren, surf);
            SDL_FreeSurface(surf);
            SDL_Rect rect;
            SDL_QueryTexture(sol_text, NULL, NULL, &rect.w, &rect.h);
            rect.x = w - rect.w - 10;  // Position en haut à droite
            rect.y = 10;
            SDL_RenderCopy(ren, sol_text, NULL, &rect);
            SDL_DestroyTexture(sol_text);
            TTF_CloseFont(font);
        }
    }

    // Afficher un message de victoire si le jeu est gagné
    if (game_won(env->g)) {
        SDL_Color color = {255, 255, 0, 255};  // Jaune
        TTF_Font* font = TTF_OpenFont("path/to/font.ttf", 24);
        if (font) {
            SDL_Surface* surf = TTF_RenderText_Blended(font, "Victoire !", color);
            SDL_Texture* win_text = SDL_CreateTextureFromSurface(ren, surf);
            SDL_FreeSurface(surf);
            SDL_Rect rect;
            SDL_QueryTexture(win_text, NULL, NULL, &rect.w, &rect.h);
            rect.x = (w - rect.w) / 2;  // Centré
            rect.y = (h - rect.h) / 2;
            SDL_RenderCopy(ren, win_text, NULL, &rect);
            SDL_DestroyTexture(win_text);
            TTF_CloseFont(font);
        }
    }

    SDL_RenderPresent(ren);
}

/* **************************************************************** */

// Gestion des événements
bool process(SDL_Event* e, game g, SDL_Renderer* ren, SDL_Window* win, Env* env) {

    if (e->type == SDL_QUIT) {
        return true;  // Quitter si la fenêtre est fermée
    }
    int w, h;
    SDL_GetWindowSize(win, &w, &h);
    else if (e->type == SDL_KEYDOWN) {
        switch (e->key.keysym.sym) {
            case SDLK_h:  // Afficher ou cacher l’aide
                env->show_help = !env->show_help;
                break;
            case SDLK_r:  // Mélanger les orientations
                game_shuffle_orientation(env->g);
                env->show_solution = false;  // Cacher la solution si affichée
                break;
            case SDLK_s:  // Afficher la solution
                if (!env->show_solution) {
                    game_solve(env->g);  // Résoudre le jeu
                    env->show_solution = true;
                } else {
                    env->show_solution = false;  // Cacher la solution
                }
                break;
            case SDLK_q:  // Quitter
                return true;
                break;
        }
    }
    else if (e->type == SDL_MOUSEBUTTONDOWN) {
        int mouse_x, mouse_y;
        SDL_GetMouseState(&mouse_x, &mouse_y);
        int cell_width = h / game_nb_cols(env->g);
        int cell_height = h / game_nb_rows(env->g);
        uint j = mouse_x / cell_width;
        uint i = mouse_y / cell_height;
        if (i < game_nb_rows(env->g) && j < game_nb_cols(env->g)) {
            game_play_move(env->g, i, j, 1);  // Tourner de 90° horaire
        }
    }
    return false;  // Continuer le jeu
}
/* **************************************************************** */

// Nettoyage de la mémoire
void clean(SDL_Window* win, SDL_Renderer* ren, Env* env) {
    SDL_DestroyTexture(env->background);
    for (int i = 0; i < 6; i++) {
        SDL_DestroyTexture(env->shapes[i]);
    }
    game_delete(env->g);
    free(env);
}

/* **************************************************************** */