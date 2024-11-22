#include "game.h"
#include "game_aux.h"
#include "game_struct.h"
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>


game game_new_empty(void) {
 
    size_t total_size = sizeof(struct game_s) + 
                       2 * DEFAULT_SIZE * sizeof(direction *) +   // tableaux de pointeurs  
                       2 * DEFAULT_SIZE * DEFAULT_SIZE * sizeof(direction); // données

    game g = (struct game_s *) malloc(total_size);
    
    if (g == NULL) 
    {
        fprintf(stderr, "Error: Cannot allocate game\n");
        exit(EXIT_FAILURE);
    }

 
    g->d = (direction **)(g + 1);
    g->s = (shape **)(g->d + DEFAULT_SIZE);
    
    direction *d_data = (direction *)(g->s + DEFAULT_SIZE);
    shape *s_data = (shape *)(d_data + DEFAULT_SIZE * DEFAULT_SIZE);

    for (uint i = 0; i < DEFAULT_SIZE; i++) 
    {
        g->d[i] = d_data + (i * DEFAULT_SIZE);
        g->s[i] = (shape *)(s_data + (i * DEFAULT_SIZE));
        
        for (uint j = 0; j < DEFAULT_SIZE; j++) 
        {
            g->s[i][j] = EMPTY;
            g->d[i][j] = NORTH;
        }
    }
    
    return g;
}
    
    
    
game game_new(shape* shapes, direction* orientations) {
    return NULL;  // À compléter
}

game game_copy(cgame g) {
    return NULL;  // À compléter
}

bool game_equal(cgame g1, cgame g2, bool ignore_orientation) {

    return true;  
}

void game_delete(game g) {
    
    if (g == NULL) {
        fprintf(stderr, "Error: NULL game pointer\n");
        exit(EXIT_FAILURE);
    }
    free(g);
}

void game_set_piece_shape(game g, uint i, uint j, shape s) {
    if (g == NULL) {
        fprintf(stderr, "Error: NULL game pointer\n");
        exit(EXIT_FAILURE);
    }
    
    if (i >= DEFAULT_SIZE || j >= DEFAULT_SIZE) {
        fprintf(stderr, "Error: Invalid coordinates (i=%u, j=%u)\n", i, j);
        exit(EXIT_FAILURE);
    }

    if (g->s == NULL) {
        g->s = (shape **) malloc(DEFAULT_SIZE * sizeof(shape *));
        if (g->s == NULL) {
            fprintf(stderr, "Error: Memory allocation failed\n");
            exit(EXIT_FAILURE);
        }
        for (uint k = 0; k < DEFAULT_SIZE; k++) {
            g->s[k] = NULL;
        }
    }

    if (g->s[i] == NULL) {
        g->s[i] = (shape *) malloc(DEFAULT_SIZE * sizeof(shape));
        if (g->s[i] == NULL) {
            fprintf(stderr, "Error: Memory allocation failed\n");
            exit(EXIT_FAILURE);
        }
        for (uint k = 0; k < DEFAULT_SIZE; k++) {
            g->s[i][k] = EMPTY;
        }
    }

    g->s[i][j] = s;
}


void game_set_piece_orientation(game g, uint i, uint j, direction o) {
    if (g == NULL) {
        fprintf(stderr, "Error: NULL game pointer\n");
        exit(EXIT_FAILURE);
    }
    
    if (i >= DEFAULT_SIZE || j >= DEFAULT_SIZE) {
        fprintf(stderr, "Error: Invalid coordinates (i=%u, j=%u)\n", i, j);
        exit(EXIT_FAILURE);
    }

    if (o < NORTH || o > WEST) {
        fprintf(stderr, "Error: Invalid direction (%d)\n", o);
        exit(EXIT_FAILURE);
    }

    if (g->d == NULL) {
        g->d = (direction **) malloc(DEFAULT_SIZE * sizeof(direction *));
        if (g->d == NULL) {
            fprintf(stderr, "Error: Memory allocation failed\n");
            exit(EXIT_FAILURE);
        }
        for (uint k = 0; k < DEFAULT_SIZE; k++) {
            g->d[k] = NULL;
        }
    }

    if (g->d[i] == NULL) {
        g->d[i] = (direction *) malloc(DEFAULT_SIZE * sizeof(direction));
        if (g->d[i] == NULL) {
            fprintf(stderr, "Error: Memory allocation failed\n");
            exit(EXIT_FAILURE);
        }
        for (uint k = 0; k < DEFAULT_SIZE; k++) {
            g->d[i][k] = NORTH;
        }
    }

    g->d[i][j] = o;
}

shape game_get_piece_shape(cgame g, uint i, uint j){
   if(g==NULL){
        fprintf(stderr,"game does not exist");
        exit(EXIT_FAILURE);
    }
    if(i>DEFAULT_SIZE || j>DEFAULT_SIZE){
        fprintf(stderr,"i or j is greater than default size");
        exit(EXIT_FAILURE);
    }
    return g-> s[i][j];
} 
direction game_get_piece_orientation(cgame g, uint i, uint j){
    if(g==NULL){
        fprintf(stderr,"game does not exist");
        exit(EXIT_FAILURE);
    }
    if(i>DEFAULT_SIZE || j>DEFAULT_SIZE){
        fprintf(stderr,"i or j is greater than default size");
        exit(EXIT_FAILURE);
    }
    return g-> d[i][j];
}

void game_play_move(game g, uint i, uint j, int nb_quarter_turns) {
    // À compléter
}

bool game_won(cgame g) {
    return false;  // À compléter
}

void game_reset_orientation(game g) {
    // À compléter
}

void game_shuffle_orientation(game g) {
    // À compléter
}

void game_print(cgame g){
    if(g==NULL){
        fprintf(stderr,"game does not exist");
        exit(EXIT_FAILURE);
    }
    for(int i=0;i<DEFAULT_SIZE;i++){
        for(int j=0;j<DEFAULT_SIZE;j++){
            printf("g[i][j]");
    }
    printf("\n");
    
}
}


   