#include "game.h"
#include "game_aux.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int test_dummy() { return EXIT_SUCCESS; }
bool test_game_print() {
  game g = game_default();
  game_print(g);
  return true;
}
bool test_game_shuffle_orientation() {
  game g1 = game_default();
  game g2 = game_copy(g1);

  if (g1 == NULL || g2 == NULL) {
    fprintf(stderr, "error, either game_default() or game_copy() failed to "
                    "create a game ! \n");
    return false;
  }
  game_shuffle_orientation(g1);

  if (game_equal(g1, g2, false)) {
    fprintf(stderr, "game_orientation not set !!\n");
    game_delete(g1);
    game_delete(g2);
    return false;
  }
  printf("the function is correct !! \n");
  game_delete(g1);
  game_delete(g2);
  return true;
}
bool test_game_won() {
    // Test 1 : Grille vide
    game g1 = game_new_empty();
    if (game_won(g1) != false) {
        fprintf(stderr, "Test 1 failed: Empty game should not be won\n");
        game_delete(g1);
        return false;
    }
    game_delete(g1);

    // Test 2 : Grille avec une seule pièce non connectée
    game g2 = game_new_empty();
    game_set_piece_shape(g2, 0, 0, ENDPOINT);
    if (game_won(g2) != false) {
        fprintf(stderr, "Test 2 failed: Single endpoint piece should not be a winning configuration\n");
        game_delete(g2);
        return false;
    }
    game_delete(g2);

    // Test 3 : Grille 2x2 avec deux segments connectés horizontalement
    shape shapes3[4] = { SEGMENT, SEGMENT, EMPTY, EMPTY };
    direction orientations3[4] = { EAST, WEST, NORTH, NORTH };
    game g3 = game_new(shapes3, orientations3);
    if (game_won(g3) != false) {
        fprintf(stderr, "Test 3 failed: Two connected segments should not form a winning path\n");
        game_delete(g3);
        return false;
    }
    game_delete(g3);

    // Test 4 : Grille 2x2 avec un chemin fermé de coins
    shape shapes4[4] = { CORNER, CORNER, CORNER, CORNER };
    direction orientations4[4] = { SOUTH, WEST, NORTH, EAST };
    game g4 = game_new(shapes4, orientations4);
    if (game_won(g4) != true) {
        fprintf(stderr, "Test 4 failed: Closed loop of corners should be a winning configuration\n");
        game_delete(g4);
        return false;
    }
    game_delete(g4);

    // Test 5 : Test de la configuration par défaut non résolue
    game g5 = game_default();
    if (game_won(g5) != false) {
        fprintf(stderr, "Test 5 failed: Default game configuration should not be won initially\n");
        game_delete(g5);
        return false;
    }
    game_delete(g5);

    // Test 6 : Test de la solution par défaut (gagnée)
    game g6 = game_default_solution();
    if (game_won(g6) != true) {
        fprintf(stderr, "Test 6 failed: Default solution configuration should be won\n");
        game_delete(g6);
        return false;
    }
    game_delete(g6);

    // Tous les tests ont réussi
    printf("All game_won tests passed successfully.\n");
    return true;
}


bool test_game_reset_orientation() {

  game g = game_default();
  if (g == NULL) {
    fprintf(stderr, "function game_default does not set a game default!!");
    return false;
  }
  game_reset_orientation(g);
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      if (game_get_piece_orientation(g, i, j) != NORTH) {
        fprintf(stderr,
                "function does not reset all orientations to the north");
        return false;
      }
    }
  }
  game g_solution = game_default_solution();
  game_reset_orientation(g_solution);
  if (game_won(g_solution)) {
    fprintf(
        stderr,
        "game g should not be a winning game if we reset his orientation !!\n");
    return false;
  }
  return true;
}

bool test_game_get_piece_orientation() {

  game g = game_default();

  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      game_set_piece_orientation(g, i, j, NORTH);
      if (game_get_piece_orientation(g, i, j) != NORTH) {
        fprintf(stderr, "this piece orientation is supposed to be oriented to "
                        "the NORTH \n");
        return false;
      }
    }
  }
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      game_set_piece_orientation(g, i, j, EAST);
      if (game_get_piece_orientation(g, i, j) != EAST) {
        fprintf(
            stderr,
            "this piece orientation is supposed to be oriented to the EAST \n");
        return false;
      }
    }
  }
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      game_set_piece_orientation(g, i, j, SOUTH);
      if (game_get_piece_orientation(g, i, j) != SOUTH) {
        fprintf(stderr, "this piece orientation is supposed to be oriented to "
                        "the SOUTH \n");
        return false;
      }
    }
  }
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      game_set_piece_orientation(g, i, j, WEST);
      if (game_get_piece_orientation(g, i, j) != WEST) {
        fprintf(
            stderr,
            "this piece orientation is supposed to be oriented to the WEST \n");
        return false;
      }
    }
  }
  return true;
}
bool test_game_get_piece_shape() {
  game g = game_default();

  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      game_set_piece_shape(g, i, j, TEE);
      if (game_get_piece_shape(g, i, j) != TEE) {
        fprintf(stderr, "the piece (%d,%d) is supposed to  BE A TEE  \n", i, j);
        return false;
      }
    }
  }
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      game_set_piece_shape(g, i, j, CORNER);
      if (game_get_piece_shape(g, i, j) != CORNER) {
        fprintf(stderr, "the piece (%d,%d) is supposed to  BE A CORNER  \n", i,
                j);
        return false;
      }
    }
  }
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      game_set_piece_shape(g, i, j, SEGMENT);
      if (game_get_piece_shape(g, i, j) != SEGMENT) {
        fprintf(stderr, "the piece (%d,%d) is supposed to  BE A SEGMENT  \n", i,
                j);
        return false;
      }
    }
  }
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      game_set_piece_shape(g, i, j, ENDPOINT);
      if (game_get_piece_shape(g, i, j) != ENDPOINT) {
        fprintf(stderr, "the piece (%d,%d) is supposed to  BE A ENDPOINT  \n",
                i, j);
        return false;
      }
    }
  }
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      game_set_piece_shape(g, i, j, EMPTY);
      if (game_get_piece_shape(g, i, j) != EMPTY) {
        fprintf(stderr,
                "the piece (%d,%d) is supposed to  BE AN EMPTY SHAPE   \n", i,
                j);
        return false;
      }
    }
  }
  return true;
}
bool test_game_play_move() {

  game g = game_default();
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      game_set_piece_shape(g, i, j, SEGMENT);
      game_set_piece_orientation(g, i, j, NORTH);
      game_play_move(g, i, j, 1);
      if (game_get_piece_orientation(g, i, j) != EAST) {
        fprintf(stderr,
                "game orientation sould be EAST because we played a with 1 \n");
        return false;
      }
      game_play_move(g, i, j, 1);
      if (game_get_piece_orientation(g, i, j) != SOUTH) {
        fprintf(
            stderr,
            "game orientation sould be south because we played a with 1 \n");
        return false;
      }
      game_play_move(g, i, j, 1);
      if (game_get_piece_orientation(g, i, j) != WEST) {
        fprintf(stderr,
                "game orientation sould be WEST because we played a with 1 \n");
        return false;
      }
      game_play_move(g, i, j, 1);
      if (game_get_piece_orientation(g, i, j) != NORTH) {
        fprintf(
            stderr,
            "game orientation sould be north because we played a with 1 \n");
        return false;
      }
      game_play_move(g, i, j, -1);
      if (game_get_piece_orientation(g, i, j) != WEST) {
        fprintf(
            stderr,
            "game orientation sould be WEST because we played a with -1 \n");
        return false;
      }
    }
  }
  return true;
}
int main(int argc, char *argv[]) {
  // start test
  fprintf(stderr, "=> Start test \"%s\"\n", argv[1]);
  bool ok = false;
  if (strcmp("dummy", argv[1]) == 0) {
    return test_dummy();
  } else if (strcmp("game_print", argv[1]) == 0) {
    ok = test_game_print();
  } else if (strcmp("game_shuffle_orientation", argv[1]) == 0) {
    ok = test_game_shuffle_orientation();
  } else if (strcmp("game_won", argv[1]) == 0) {
    ok = test_game_won();
  } else if (strcmp("game_reset_orientation", argv[1]) == 0) {
    ok = test_game_reset_orientation();
  } else if (strcmp("game_get_piece_orientation", argv[1]) == 0) {
    ok = test_game_get_piece_orientation();
  } else if (strcmp("game_get_piece_shape", argv[1]) == 0) {
    ok = test_game_get_piece_shape();
  } else if (strcmp("game_play_move", argv[1]) == 0) {
    ok = test_game_play_move();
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
