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
  bool result = true;

  // Test 1: Vérifier que game_won() retourne false pour le jeu par défaut (non
  // résolu)
  game g_default = game_default();
  if (g_default == NULL) {
    fprintf(stderr, "Erreur : Impossible de créer le jeu par défaut.\n");
    return false;
  }

  if (game_won(g_default)) {
    fprintf(stderr, "Erreur : game_won() retourne true pour le jeu par défaut "
                    "non résolu.\n");
    result = false;
  }

  game_delete(g_default);

  // Test 2: Vérifier que game_won() retourne true pour le jeu solution (résolu)
  game g_solution = game_default_solution();
  if (g_solution == NULL) {
    fprintf(stderr, "Erreur : Impossible de créer le jeu solution.\n");
    return false;
  }

  if (!game_won(g_solution)) {
    fprintf(stderr,
            "Erreur : game_won() retourne false pour le jeu solution.\n");
    result = false;
  }

  // Vérifier que game_is_well_paired() et game_is_connected() retournent true
  // pour le jeu solution
  if (!game_is_well_paired(g_solution)) {
    fprintf(stderr, "Erreur : game_is_well_paired() retourne false pour le jeu "
                    "solution.\n");
    result = false;
  }

  if (!game_is_connected(g_solution)) {
    fprintf(
        stderr,
        "Erreur : game_is_connected() retourne false pour le jeu solution.\n");
    result = false;
  }

  // Test 3: Tourner une pièce du jeu solution et vérifier que game_won()
  // retourne false
  game_play_move(g_solution, 0, 0,
                 1); // Tourne la pièce en (0, 0) d'un quart de tour

  if (game_won(g_solution)) {
    fprintf(
        stderr,
        "Erreur : game_won() retourne true alors que le jeu a été modifié.\n");
    result = false;
  }

  // Vérifier si le jeu est encore bien apparié et connecté
  if (game_is_well_paired(g_solution)) {
    fprintf(stderr, "Erreur : game_is_well_paired() retourne true alors qu'il "
                    "y a un mismatch.\n");
    result = false;
  }

  if (!game_is_connected(g_solution)) {
    fprintf(stderr, "Erreur : game_is_connected() retourne false alors que le "
                    "jeu est toujours connecté.\n");
    result = false;
  }

  // Restaurer le jeu solution
  game_delete(g_solution);
  g_solution = game_default_solution();

  // Test 4: Retirer une pièce pour déconnecter le jeu et vérifier que
  // game_won() retourne false
  game_set_piece_shape(g_solution, 0, 0, EMPTY);

  if (game_won(g_solution)) {
    fprintf(stderr, "Erreur : game_won() retourne true alors que le jeu n'est "
                    "pas connecté.\n");
    result = false;
  }

  // Vérifier que le jeu n'est plus connecté
  if (game_is_connected(g_solution)) {
    fprintf(stderr, "Erreur : game_is_connected() retourne true alors que le "
                    "jeu n'est pas connecté.\n");
    result = false;
  }

  // Vérifier si le jeu est bien apparié
  if (!game_is_well_paired(g_solution)) {
    fprintf(stderr, "Erreur : game_is_well_paired() retourne false alors que "
                    "le jeu est bien apparié.\n");
    result = false;
  }

  game_delete(g_solution);

  // Test 5: Créer un jeu incorrect et vérifier que game_won() retourne false
  game g_incorrect = game_new_empty();
  if (g_incorrect == NULL) {
    fprintf(stderr, "Erreur : Impossible de créer le jeu incorrect.\n");
    return false;
  }

  // Placer des pièces de manière incorrecte
  game_set_piece_shape(g_incorrect, 0, 0, SEGMENT);
  game_set_piece_orientation(g_incorrect, 0, 0, NORTH);

  game_set_piece_shape(g_incorrect, 0, 1, SEGMENT);
  game_set_piece_orientation(g_incorrect, 0, 1, EAST);

  // Vérifier que game_won() retourne false
  if (game_won(g_incorrect)) {
    fprintf(stderr,
            "Erreur : game_won() retourne true pour un jeu incorrect.\n");
    result = false;
  }

  // Vérifier que le jeu n'est pas bien apparié
  if (game_is_well_paired(g_incorrect)) {
    fprintf(stderr, "Erreur : game_is_well_paired() retourne true pour un jeu "
                    "incorrect.\n");
    result = false;
  }

  // Vérifier que le jeu est connecté
  if (!game_is_connected(g_incorrect)) {
    fprintf(stderr, "Erreur : game_is_connected() retourne false alors que le "
                    "jeu est connecté.\n");
    result = false;
  }

  game_delete(g_incorrect);

  // Finalement, vérifier le résultat
  if (result) {
    printf("La fonction test_game_won() a passé tous les tests avec succès.\n");
  } else {
    printf("La fonction test_game_won() a détecté des erreurs.\n");
  }

  return result;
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