#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
game game_new_ext(uint nb_rows, uint nb_cols, shape *shapes, direction *orientations, bool wrapping) {
    if (nb_rows == 0 || nb_cols == 0) {
        fprintf(stderr, "Erreur : Les dimensions de la grille doivent être supérieures à 0.\n");
        return NULL;
    }

    game g = (game)malloc(sizeof(struct game_s));
    if (g == NULL) {
        fprintf(stderr, "Erreur : Allocation mémoire échouée pour la structure du jeu.\n");
        return NULL;
    }

    g->nb_rows = nb_rows;
    g->nb_cols = nb_cols;
    g->wrapping = wrapping;

    // Allocation des matrices
    g->d = (direction **)malloc(nb_rows * sizeof(direction *));
    g->s = (shape **)malloc(nb_rows * sizeof(shape *));
    if (g->d == NULL || g->s == NULL) {
        fprintf(stderr, "Erreur : Allocation mémoire échouée pour les matrices.\n");
        free(g);
        return NULL;
    }

    for (uint i = 0; i < nb_rows; i++) {
        g->d[i] = (direction *)malloc(nb_cols * sizeof(direction));
        g->s[i] = (shape *)malloc(nb_cols * sizeof(shape));
        if (g->d[i] == NULL || g->s[i] == NULL) {
            fprintf(stderr, "Erreur : Allocation mémoire échouée pour la ligne %u.\n", i);
            for (uint k = 0; k < i; k++) {
                free(g->d[k]);
                free(g->s[k]);
            }
            free(g->d);
            free(g->s);
            free(g);
            return NULL;
        }
    }

    // Initialisation
    for (uint i = 0; i < nb_rows; i++) {
        for (uint j = 0; j < nb_cols; j++) {
            uint index = i * nb_cols + j;
            g->s[i][j] = (shapes != NULL) ? shapes[index] : EMPTY;
            g->d[i][j] = (orientations != NULL) ? orientations[index] : NORTH;
        }
    }

    return g;
}

game game_new_empty_ext(uint nb_rows, uint nb_cols, bool wrapping) {
    return game_new_ext(nb_rows, nb_cols, NULL, NULL, wrapping);
}


uint game_nb_rows(cgame g) {
    return g -> nb_rows ;
}

uint game_nb_cols(cgame g) {
    
    return g -> nb_cols; 
}


bool game_is_wrapping(cgame g)
{
    if (g == NULL) {
        fprintf(stderr, "Error: NULL pointer passed to game.\n");
        return false; 
    }
    return g->wrapping;
}


void game_undo(game g){
    game * Tab_of_game=(game *)malloc(sizeof(game)*100);
    
}

void game_redo(game g);

