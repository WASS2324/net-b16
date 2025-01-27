#include "game.h"

#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "game_aux.h"
#include "game_ext.h"
#include "game_moves.h"
#include "game_struct.h"
#include "queue.h"
#include "game_tools.h"

game game_load(char* filename){
    FILE* file = fopen(filename,"r");
    if(file==NULL){
        fprintf(stderr,"%s does not exist", filename);
        exit(EXIT_FAILURE);
    }
    unsigned int nb_rows;
    unsigned int nb_cols;
    unsigned int wrapping;
    
    int read = fscanf(file," %u %u %u", &nb_rows, &nb_cols, &wrapping);
    assert(read==3);
    


}

void game_save(cgame g, char* filename);