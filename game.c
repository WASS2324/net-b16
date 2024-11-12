#include "game.h"
#include "game_struct.h"
#include <stdbool.h>
#include <stdlib.h>

game game_new_empty(void) {
    return NULL;  // À compléter
}

game game_new(shape* shapes, direction* orientations) {
    return NULL;  // À compléter
}

game game_copy(cgame g) {
    return NULL;  // À compléter
}

bool game_equal(cgame g1, cgame g2, bool ignore_orientation) {
    return true;  // À compléter
}

void game_delete(game g) {
    // À compléter
}

void game_set_piece_shape(game g, uint i, uint j, shape s) {
    // À compléter
}

void game_set_piece_orientation(game g, uint i, uint j, direction o) {
    // À compléter
}

shape game_get_piece_shape(cgame g, uint i, uint j) {
    return 0;  // Exemple, à modifier
}

direction game_get_piece_orientation(cgame g, uint i, uint j) {
    return 0;  // Exemple, à modifier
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



   