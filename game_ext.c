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
    int i=0;
        while(i){
            if (game_get_piece_shape(g,i,0)==EMPTY){
                return i+1;
            }
            i++;
        }
    }

uint game_nb_cols(cgame g)
{
    int j=0;
        while(j){
            if (game_get_piece_shape(g,0,j)==EMPTY){
                return j+1;
            }
            j++;
        }
    }

bool game_is_wrapping(cgame g)
{
        // a completer ;
        return true; 
    }

void game_undo(game g){
    game * Tab_of_game=(game *)malloc(sizeof(game)*100);
    
}

void game_redo(game g);

