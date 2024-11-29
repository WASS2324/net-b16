#include "game_aux.h"
#include "game.h"
#include "game_struct.h"
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>


void game_print(cgame g) {
    printf("  0 1 2 3 4\n");
    printf("  -----------\n");


    for (int i = 0; i < DEFAULT_SIZE; i++) {
        printf("%d|", i); // Afficher l'index de la ligne
        for (int j = 0; j < DEFAULT_SIZE; j++) {
            shape s = game_get_piece_shape(g, i, j);
            direction d = game_get_piece_orientation(g, i, j);

            char symbol = ' ';
            if (s == 1) symbol = 'T'; 
            else if (s == 2) symbol = '>'; 
            else if (s == 3) symbol = 'v';
            else if (s == 4) symbol = '<';
            

            
            printf("%c ", symbol);
        }
        printf("|\n"); 
    }
    printf("  -----------\n");
}

game game_default(void) {
    // Créer un jeu vide
    game g = game_new_empty();
    if (g == NULL) {
        fprintf(stderr, "Erreur lors de la création du jeu vide.\n");
        exit(EXIT_FAILURE);
    }

    // Définir les formes et orientations pour chaque pièce en suivant la grille donnée
    shape default_shapes[DEFAULT_SIZE][DEFAULT_SIZE] = {
        {3, 1, 1, 3, 1},
        {4, 4, 4, 4, 4},
        {1, 1, 4, 1, 2},
        {1, 4, 4, 3, 2},
        {1, 4, 1, 1, 1}
    };

    direction default_orientations[DEFAULT_SIZE][DEFAULT_SIZE] = {
        {WEST, NORTH, WEST, NORTH, SOUTH},
        {SOUTH, WEST, NORTH, EAST, EAST},
        {EAST, NORTH, WEST, WEST, EAST},
        {SOUTH, SOUTH, NORTH, WEST, NORTH},
        {EAST, WEST, SOUTH, EAST, SOUTH}
    };

    // Remplir le jeu avec ces valeurs
    for (int i = 0; i < DEFAULT_SIZE; i++) {
        for (int j = 0; j < DEFAULT_SIZE; j++) {
            game_set_piece_shape(g, i, j, default_shapes[i][j]);
            game_set_piece_orientation(g, i, j, default_orientations[i][j]);
        }
    }

    return g;
}


game game_default_solution(void) {
 game g = game_new_empty();
    game_set_piece_shape(g, 0, 0, CORNER);
    game_set_piece_orientation(g, 0, 0, EAST);
    game_set_piece_shape(g, 0, 1, ENDPOINT);
    game_set_piece_orientation(g, 0, 1, WEST);
    game_set_piece_shape(g, 0, 2, ENDPOINT);
    game_set_piece_orientation(g, 0, 2, EAST);
    game_set_piece_shape(g, 0, 3, CORNER);
    game_set_piece_orientation(g, 0, 3, SOUTH);
    game_set_piece_shape(g, 0, 4, ENDPOINT);
    game_set_piece_orientation(g, 0, 4, SOUTH);
    game_set_piece_shape(g, 1, 0, TEE);
    game_set_piece_orientation(g, 1, 0, EAST);
    game_set_piece_shape(g, 1, 1, TEE);
    game_set_piece_orientation(g, 1, 1, SOUTH);
    game_set_piece_shape(g, 1, 2, TEE);
    game_set_piece_orientation(g, 1, 2, SOUTH);
    game_set_piece_shape(g, 1, 3, TEE);
    game_set_piece_orientation(g, 1, 3, NORTH);
    game_set_piece_shape(g, 1, 4, TEE);
    game_set_piece_orientation(g, 1, 4, WEST);
    game_set_piece_shape(g, 2, 0, ENDPOINT);
    game_set_piece_orientation(g, 2, 0, NORTH);
    game_set_piece_shape(g, 2, 1, ENDPOINT);
    game_set_piece_orientation(g, 2, 1, NORTH);
    game_set_piece_shape(g, 2, 2, TEE);
    game_set_piece_orientation(g, 2, 2, EAST);
    game_set_piece_shape(g, 2, 3, ENDPOINT);
    game_set_piece_orientation(g, 2, 3, WEST);
    game_set_piece_shape(g, 2, 4, SEGMENT);
    game_set_piece_orientation(g, 2, 4, NORTH);
    game_set_piece_shape(g, 3, 0, ENDPOINT);
    game_set_piece_orientation(g, 3, 0, EAST);
    game_set_piece_shape(g, 3, 1, TEE);
    game_set_piece_orientation(g, 3, 1, SOUTH);
    game_set_piece_shape(g, 3, 2, TEE);
    game_set_piece_orientation(g, 3, 2, NORTH);
    game_set_piece_shape(g, 3, 3, CORNER);
    game_set_piece_orientation(g, 3, 3, SOUTH);
    game_set_piece_shape(g, 3, 4, SEGMENT);
    game_set_piece_orientation(g, 3, 4, NORTH);
    game_set_piece_shape(g, 4, 0, ENDPOINT);
    game_set_piece_orientation(g, 4, 0, EAST);
    game_set_piece_shape(g, 4, 1, TEE);
    game_set_piece_orientation(g, 4, 1, NORTH);
    game_set_piece_shape(g, 4, 2, ENDPOINT);
    game_set_piece_orientation(g, 4, 2, WEST);
    game_set_piece_shape(g, 4, 3, ENDPOINT);
    game_set_piece_orientation(g, 4, 3, NORTH);
    game_set_piece_shape(g, 4, 4, ENDPOINT);
    game_set_piece_orientation(g, 4, 4, NORTH);

    return g;
}

bool game_get_ajacent_square(cgame g, uint i, uint j, direction d, uint* pi_next, uint* pj_next) {
    return true;
}

bool game_has_half_edge(cgame g, uint i, uint j, direction d) {
    return true;
}

edge_status game_check_edge(cgame g, uint i, uint j, direction d) {
    return 0;
}

bool game_is_well_paired(cgame g) {
    return true;
}

bool game_is_connected(cgame g) {
    return true;
}
