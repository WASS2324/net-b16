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
    SDL_Texture* shapes[6];    // Textures pour chaque forme (EMPTY, ENDPOINT, SEGMENT, CORNER, TEE, CROSS)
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
    SDL_Rect rect;

    // Obtenir la taille de la fenêtre
    int w, h;
    SDL_GetWindowSize(win, &w, &h);

    // Afficher le fond
    SDL_RenderCopy(ren, env->background, NULL, NULL);

    // Calculer la taille des cases
    int cell_width = w / game_nb_cols(env->g);
    int cell_height = h / game_nb_rows(env->g);

    // Afficher chaque case de la grille
    for (uint i = 0; i < game_nb_rows(env->g); i++) {
        for (uint j = 0; j < game_nb_cols(env->g); j++) {
            shape s = game_get_piece_shape(env->g, i, j);
            direction d = game_get_piece_orientation(env->g, i, j);

            // Position de la case
            rect.x = j * cell_width;
            rect.y = i * cell_height;
            rect.w = cell_width;
            rect.h = cell_height;

            // Afficher la texture avec rotation (NORTH=0°, EAST=90°, SOUTH=180°, WEST=270°)
            SDL_RenderCopyEx(ren, env->shapes[s], NULL, &rect, d * 90, NULL, SDL_FLIP_NONE);
        }
    }

    // Si le jeu est gagné, afficher un message
    if (game_won(env->g)) {
        SDL_Color color = {0, 255, 0, 255}; // Vert
        TTF_Font* font = TTF_OpenFont(FONT, FONTSIZE);
        if (!font) {
            fprintf(stderr, "TTF_OpenFont: %s\n", FONT);
            return;
        }
        SDL_Surface* surf = TTF_RenderText_Blended(font, "Vous avez gagne!", color);
        SDL_Texture* win_text = SDL_CreateTextureFromSurface(ren, surf);
        SDL_FreeSurface(surf);
        TTF_CloseFont(font);

        SDL_QueryTexture(win_text, NULL, NULL, &rect.w, &rect.h);
        rect.x = w / 2 - rect.w / 2;
        rect.y = h / 2 - rect.h / 2;
        SDL_RenderCopy(ren, win_text, NULL, &rect);
        SDL_DestroyTexture(win_text);
    }
}

/* **************************************************************** */

// Gestion des événements
bool process(SDL_Window* win, SDL_Renderer* ren, Env* env, SDL_Event* e) {
    int w, h;
    SDL_GetWindowSize(win, &w, &h);

    // Événements génériques
    if (e->type == SDL_QUIT) {
        return true; // Quitter
    } else if (e->type == SDL_KEYDOWN && e->key.keysym.sym == SDLK_ESCAPE) {
        return true; // Quitter avec la touche Échap
    } else if (e->type == SDL_MOUSEBUTTONDOWN) {
        int mouse_x, mouse_y;
        SDL_GetMouseState(&mouse_x, &mouse_y);

        // Calculer la taille des cases
        int cell_width = w / game_nb_cols(env->g);
        int cell_height = h / game_nb_rows(env->g);

        // Identifier la case cliquée
        uint j = mouse_x / cell_width;
        uint i = mouse_y / cell_height;

        // Vérifier que la case est dans la grille
        if (i < game_nb_rows(env->g) && j < game_nb_cols(env->g)) {
            // Tourner la pièce de 90° dans le sens horaire
            game_play_move(env->g, i, j, 1);
        }
    }

    return false; // Ne pas quitter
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