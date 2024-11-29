#include "game.h"
#include "game_aux.h"
#include "game_struct.h"
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>

void check_game_exists(cgame g) {
    if (g == NULL) {
        fprintf(stderr, "Error: game does not exist\n");
        exit(EXIT_FAILURE);
    }
}
void check_indices(uint i, uint j) {
    if (i >= DEFAULT_SIZE || j >= DEFAULT_SIZE) {
        fprintf(stderr, "Error: i (%u) or j (%u) is out of bounds (DEFAULT_SIZE = %u)\n", i, j, DEFAULT_SIZE);
        exit(EXIT_FAILURE);
    }
}

game game_new(shape* shapes, direction* orientations) {
    
    game g = (game)malloc(sizeof(struct game_s));
    
    if (g == NULL) {
        fprintf(stderr, "Error: Cannot allocate memory for game structure\n");
        exit(EXIT_FAILURE);
    }

    g->d = (direction **)malloc(DEFAULT_SIZE * sizeof(direction *));
    g->s = (shape **)malloc(DEFAULT_SIZE * sizeof(shape *));
    
    if (g->d == NULL || g->s == NULL) {
        fprintf(stderr, "Error: Cannot allocate memory for board matrices\n");
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < DEFAULT_SIZE; i++) {
        g->d[i] = (direction *)malloc(DEFAULT_SIZE * sizeof(direction));
        g->s[i] = (shape *)malloc(DEFAULT_SIZE * sizeof(shape));

        if (g->d[i] == NULL || g->s[i] == NULL) {
            fprintf(stderr, "Error: Cannot allocate memory for row %d of the matrices\n", i);
            exit(EXIT_FAILURE);
        }
    }
       // Calcul de l'index pour accéder à un élément spécifique dans les tableaux 1D
        // L'index correspond à la position de l'élément dans un tableau 1D qui représente
        // une matrice de taille DEFAULT_SIZE x DEFAULT_SIZE, en utilisant un parcours ligne-major.
        // index = i * m + j  , m est le nombre de colonne de la matrice qu'on veux parcourir 
    for (int i = 0; i < DEFAULT_SIZE; i++) {
        for (int j = 0; j < DEFAULT_SIZE; j++) {
            int index = i * DEFAULT_SIZE + j;

            if (shapes != NULL) {
                g->s[i][j] = shapes[index];
            } else {
                g->s[i][j] = EMPTY; 
            }

            if (orientations != NULL) {
                g->d[i][j] = orientations[index];
            } else {
                g->d[i][j] = NORTH;  
            }
        }
    }

    return g;
}
game game_new_empty(void)
{
game_new (NULL, NULL );
}

game game_copy(cgame g) {
    game new_game = game_new(NULL, NULL);  
    for (int i = 0; i < DEFAULT_SIZE; i++) {
        for (int j = 0; j < DEFAULT_SIZE; j++) {
            new_game->s[i][j] = g->s[i][j];  // Copier la forme
            new_game->d[i][j] = g->d[i][j];  // Copier l'orientation
        }
    }

    return new_game;
}
bool game_equal(cgame g1, cgame g2, bool ignore_orientation) {
    
    for (int i = 0; i < DEFAULT_SIZE; i++) {
        for (int j = 0; j < DEFAULT_SIZE; j++) 
        {
            if ((g1->s[i][j] != g2->s[i][j]) && (g1->d[i][j] != g2->d[i][j]) )
                return false; 
        }
    }
    return true;
}

void game_delete(game g) {
    if (g == NULL) {
        fprintf(stderr, "Error: NULL game pointer\n");
        return;  
    }

    for (int i = 0; i < DEFAULT_SIZE; i++) {
        free(g->s[i]);
        free(g->d[i]);
    }
    free(g->s);
    free(g->d);
    free(g);
}

void game_set_piece_shape(game g, uint i, uint j, shape s) {
    if (g == NULL) {
        fprintf(stderr, "Error: NULL game pointer\n");
        return;  
    }
    if (i >= DEFAULT_SIZE || j >= DEFAULT_SIZE) {
        fprintf(stderr, "Error: Invalid coordinates (i=%u, j=%u)\n", i, j);
        return;  
    }

    g->s[i][j] = s;
}

void game_set_piece_orientation(game g, uint i, uint j, direction o) {
    if (g == NULL) {
        fprintf(stderr, "Error: NULL game pointer\n");
        return;  
    }
    if (i >= DEFAULT_SIZE || j >= DEFAULT_SIZE) {
        fprintf(stderr, "Error: Invalid coordinates (i=%u, j=%u)\n", i, j);
        return;  
    }
    if (o < NORTH || o > WEST) {
        fprintf(stderr, "Error: Invalid direction (%d)\n", o);
        return;  
    }

    g->d[i][j] = o;
}


shape game_get_piece_shape(cgame g, uint i, uint j){
    check_game_exists(g);
    check_indices(i,j);
    return g-> s[i][j];
} 
direction game_get_piece_orientation(cgame g, uint i, uint j){
    check_game_exists(g);
    check_indices(i,j);
    return g-> d[i][j];
}

// anis 

void game_play_move(game g, uint i, uint j, int nb_quarter_turns) {
    if (g == NULL) {
        fprintf(stderr, "Le jeu n'existe pas\n");
        exit(EXIT_FAILURE);
    }
    if (i >= DEFAULT_SIZE || j >= DEFAULT_SIZE) {
        fprintf(stderr, "i ou j est supérieur à la taille par défaut\n");
        exit(EXIT_FAILURE);
    }

    direction current = g->d[i][j];
    int new_orientation = (current + nb_quarter_turns) % 4;
    
    
    if (new_orientation < 0) {
        new_orientation += 4; 
    }
    
    g->d[i][j] = (direction)new_orientation;
}
// function made by anis
bool game_won(cgame g) {
    if (g == NULL) {
        fprintf(stderr, "game does not exist");
        exit(EXIT_FAILURE);
    }

    // Vérifie si toutes les pièces sont bien connectées
    if (!game_is_connected(g)) {
        return false;
    }

    // Vérifie si toutes les pièces sont bien appariées
    if (!game_is_well_paired(g)) {
        return false;
}
    game gg=game_default_solution();

    if (gg != g){
           return false;
      }
    return true;
}

void game_reset_orientation(game g){
    check_game_exists(g);

    for(int i=0;i<DEFAULT_SIZE;i++){
        for(int j=0;j<DEFAULT_SIZE;j++){
            g->d[i][j]=NORTH;
        }
    }

}
void game_shuffle_orientation(game g){
    check_game_exists(g);
    for(int i=0;i<DEFAULT_SIZE;i++){
        for(int j=0;j<DEFAULT_SIZE;j++){
            int random=rand()%4;
            switch (random) {
                case 0:
                    g->d[i][j] = NORTH;
                    break;
                case 1:
                    g->d[i][j] = EAST;
                    break;
                case 2:
                    g->d[i][j] = SOUTH;
                    break;
                case 3:
                    g->d[i][j] = WEST;
                    break;
            }
        }
    }
}



