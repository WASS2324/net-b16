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
  // Créer le jeu par défaut
  game g = game_default();
  if (g == NULL) {
    fprintf(stderr, "Erreur : impossible de créer le jeu par défaut.\n");
    return false;
  }

  // Copier le jeu original pour comparaison
  game original = game_copy(g);
  if (original == NULL) {
    fprintf(stderr, "Erreur : impossible de copier le jeu.\n");
    game_delete(g);
    return false;
  }

  // Appeler la version déterministe de game_shuffle_orientation()
  game_shuffle_orientation(g);

  // Vérifier que chaque pièce a été tournée d'un quart de tour
  bool test_failed = false;
  for (uint i = 0; i < DEFAULT_SIZE; i++) {
    for (uint j = 0; j < DEFAULT_SIZE; j++) {
      shape s = game_get_piece_shape(original, i, j);
      direction original_dir = game_get_piece_orientation(original, i, j);
      direction expected_dir = (original_dir + 1) % NB_DIRS;
      direction new_dir = game_get_piece_orientation(g, i, j);

      if (s != game_get_piece_shape(g, i, j)) {
        fprintf(stderr, "Erreur : la forme de la pièce (%u, %u) a changé.\n", i,
                j);
        test_failed = true;
        break;
      }

      if (s != EMPTY && new_dir != expected_dir) {
        fprintf(stderr,
                "Erreur : l'orientation de la pièce (%u, %u) est incorrecte. "
                "Attendu: %d, Obtenu: %d\n",
                i, j, expected_dir, new_dir);
        test_failed = true;
        break;
      }
    }
    if (test_failed)
      break;
  }

  game_delete(g);
  game_delete(original);

  if (test_failed) {
    fprintf(stderr, "Bug détecté dans game_shuffle_orientation().\n");
    return false;
  } else {
    printf("Test réussi : game_shuffle_orientation() fonctionne correctement "
           "en version déterministe.\n");
    return true;
  }
}

bool test_game_won_bug() {
  // Créer un jeu vide
  game g = game_new_empty();
  if (g == NULL) {
    fprintf(stderr, "Erreur lors de la création du jeu.\n");
    return false;
  }

  // Placer des pièces pour former deux sous-graphes bien appariés mais non
  // connectés

  // Premier sous-graphe (coin supérieur gauche)
  game_set_piece_shape(g, 0, 0, SEGMENT);
  game_set_piece_orientation(g, 0, 0, EAST);

  game_set_piece_shape(g, 0, 1, SEGMENT);
  game_set_piece_orientation(g, 0, 1, WEST);

  // Deuxième sous-graphe (coin inférieur droit)
  uint last = DEFAULT_SIZE - 1;
  game_set_piece_shape(g, last, last, SEGMENT);
  game_set_piece_orientation(g, last, last, WEST);

  game_set_piece_shape(g, last, last - 1, SEGMENT);
  game_set_piece_orientation(g, last, last - 1, EAST);

  // Vérifier que le jeu est bien apparié
  if (!game_is_well_paired(g)) {
    fprintf(stderr, "Erreur : le jeu devrait être bien apparié.\n");
    game_delete(g);
    return false;
  }

  // Vérifier que le jeu n'est pas connecté
  if (game_is_connected(g)) {
    fprintf(stderr, "Erreur : le jeu ne devrait pas être connecté.\n");
    game_delete(g);
    return false;
  }

  // Vérifier si game_won retourne incorrectement true
  if (game_won(g)) {
    fprintf(stderr, "Bug détecté : game_won retourne true alors que le jeu "
                    "n'est pas gagné.\n");
    game_delete(g);
    return false;
  } else {
    printf("Test réussi : game_won retourne false comme attendu.\n");
  }

  game_delete(g);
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
    ok = test_game_won_bug();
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