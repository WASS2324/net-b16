#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "game_struct.h"
#include "game.h"
#include "game_aux.h"
#include "game_ext.h"

bool test_game_new_ext() {
    uint rows = 4, cols = 3;
    shape shapes[] = {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY};
    direction directions[] = {NORTH, NORTH, NORTH, NORTH, NORTH, NORTH, NORTH, NORTH, NORTH, NORTH, NORTH, NORTH};


    game g = game_new_ext(rows, cols, shapes, directions, false);
    bool ok = true;


    if (game_nb_rows(g) != rows) ok = false;
    if (game_nb_cols(g) != cols) ok = false;
    if (game_is_wrapping(g)) ok = false;


    for (uint i = 0; i < rows; i++) {
        for (uint j = 0; j < cols; j++) {
            if (game_get_piece_shape(g, i, j) != EMPTY) ok = false;
            if (game_get_piece_orientation(g, i, j) != NORTH) ok = false;
        }
    }

    game_delete(g);
    return ok;
}


bool test_game_new_empty_ext() {
    uint rows = 5, cols = 5;

    game g = game_new_empty_ext(rows, cols, true);
    bool ok = true;

    if (game_nb_rows(g) != rows) ok = false;
    if (game_nb_cols(g) != cols) ok = false;
    if (!game_is_wrapping(g)) ok = false;

    for (uint i = 0; i < rows; i++) {
        for (uint j = 0; j < cols; j++) {
            if (game_get_piece_shape(g, i, j) != EMPTY) ok = false;
            if (game_get_piece_orientation(g, i, j) != NORTH) ok = false;
        }
    }

    game_delete(g);
    return ok;
}

int main(int argc, char *argv[]) {
  // start test
  fprintf(stderr, "=> Start test \"%s\"\n", argv[1]);
  bool ok = false;
  if (strcmp("game_new_ext", argv[1]) == 0) {
    return test_game_new_ext();
  } else if (strcmp("game_new_empty_ext", argv[1]) == 0) {
    ok = test_game_new_empty_ext();
  } 
  else {
    fprintf(stderr, "Error: test \"%s\" not found!\n", argv[1]);
    exit(EXIT_FAILURE);
  }

  // print test result
  if (ok) {
    fprintf(stderr, "Test \"%s\" finished: SUCCESS\n", argv[1]);
    return EXIT_SUCCESS;
  } else {
    fprintf(stderr, "Test \"%s\" finished: FAILURE\n", argv[1]);
    return EXIT_FAILURE;
  }
}