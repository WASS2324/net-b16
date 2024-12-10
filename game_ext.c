#include "game.h"
#include "game_aux.h"
#include "game_ext.h"

game game_new_ext(uint nb_rows, uint nb_cols, shape* shapes,
                  direction* orientations, bool wrapping)
    {
        // a completer ;
        return NULL; 
    }

game game_new_empty_ext(uint nb_rows, uint nb_cols, bool wrapping)
    {
        // a completer ;
        return NULL; 
    }


uint game_nb_rows(cgame g)
{
        // a completer ;
        return 1;
    }

uint game_nb_cols(cgame g)
{
        // a completer ;
        return 1; 
    }

bool game_is_wrapping(cgame g)
{
        // a completer ;
        return true; 
    }

void game_undo(game g);

void game_redo(game g);

