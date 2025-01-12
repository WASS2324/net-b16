#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"

bool check_game_ext(game g, uint rows, uint cols, shape *shapes,
                    bool wrapping) {
  if (g == NULL) return false;
  if (game_nb_rows(g) != rows || game_nb_cols(g) != cols) return false;
  if (game_is_wrapping(g) != wrapping) return false;
  if (shapes != NULL) {
    for (uint i = 0; i < rows; i++) {
      for (uint j = 0; j < cols; j++) {
        if (game_get_piece_shape(g, i, j) != shapes[i * cols + j]) return false;
      }
    }
  }
  return true;
}
bool test_game_new_ext() {
  // Cas nominal
  uint rows = 3, cols = 3;
  shape shapes[9] = {CROSS, CROSS, CROSS, CROSS, CROSS,
                     CROSS, CROSS, CROSS, CROSS};
  direction orientations[9] = {NORTH, NORTH, NORTH, NORTH, NORTH,
                               NORTH, NORTH, NORTH, NORTH};
  game g = game_new_ext(rows, cols, shapes, orientations, true);
  if (g == NULL) {
    fprintf(stderr, "Erreur : game_new_ext a retourné NULL.\n");
    return false;
  }

  // Dimensions
  if (game_nb_rows(g) != rows || game_nb_cols(g) != cols) {
    fprintf(stderr, "Erreur : Dimensions incorrectes (%u, %u).\n",
            game_nb_rows(g), game_nb_cols(g));
    game_delete(g);
    return false;
  }

  // Valeurs par défaut
  for (uint i = 0; i < rows; i++) {
    for (uint j = 0; j < cols; j++) {
      if (game_get_piece_shape(g, i, j) != shapes[i * cols + j] ||
          game_get_piece_orientation(g, i, j) != orientations[i * cols + j]) {
        fprintf(stderr, "Erreur : Valeurs par défaut incorrectes à (%u, %u).\n",
                i, j);
        game_delete(g);
        return false;
      }
    }
  }

  game_delete(g);

  // Cas dimensions invalides
  g = game_new_ext(0, 0, shapes, orientations, true);
  if (g != NULL) {
    fprintf(stderr,
            "Erreur : game_new_ext devrait retourner NULL pour dimensions "
            "invalides.\n");
    game_delete(g);
    return false;
  }

  return true;
}

// Test pour la fonction game_new_empty_ext
bool test_game_new_empty_ext() {
  uint rows = 3, cols = 3;
  game g = game_new_empty_ext(rows, cols, true);
  if (g == NULL) {
    fprintf(stderr, "Erreur : game_new_empty_ext a retourné NULL.\n");
    return false;
  }

  // Dimensions
  if (game_nb_rows(g) != rows || game_nb_cols(g) != cols) {
    fprintf(stderr, "Erreur : Dimensions incorrectes (%u, %u).\n",
            game_nb_rows(g), game_nb_cols(g));
    game_delete(g);
    return false;
  }

  // Valeurs par défaut
  for (uint i = 0; i < rows; i++) {
    for (uint j = 0; j < cols; j++) {
      if (g->d[i][j] != NORTH || g->s[i][j] != EMPTY) {
        fprintf(stderr, "Erreur : Valeurs par défaut incorrectes à (%u, %u).\n",
                i, j);
        game_delete(g);
        return false;
      }
    }
  }

  game_delete(g);
  return true;
}

int test_new_empty_ext(void) {
  game g0 = game_new_empty_ext(4, 4, false);
  bool test0 = check_game_ext(g0, 4, 4, NULL, false);
  game_delete(g0);

  if (test0) return EXIT_SUCCESS;
  return EXIT_FAILURE;
}
bool test_game_nb_rows() {
  uint rows = 4, cols = 5;
  game g = game_new_empty_ext(rows, cols, false);
  if (g == NULL) {
    fprintf(stderr, "Erreur : game_new_empty_ext a retourné NULL.\n");
    return false;
  }

  if (game_nb_rows(g) != rows) {
    fprintf(stderr, "Erreur : Nombre de lignes incorrect (%u).\n",
            game_nb_rows(g));
    game_delete(g);
    return false;
  }

  game_delete(g);
  return true;
}
bool test_game_nb_cols() {
  uint rows = 4, cols = 5;
  game g = game_new_empty_ext(rows, cols, false);
  if (g == NULL) {
    fprintf(stderr, "Erreur : game_new_empty_ext a retourné NULL.\n");
    return false;
  }

  if (game_nb_cols(g) != cols) {
    fprintf(stderr, "Erreur : Nombre de colonnes incorrect (%u).\n",
            game_nb_cols(g));
    game_delete(g);
    return false;
  }

  game_delete(g);
  return true;
}
bool test_game_is_wrapping() {
  game g1 = game_new_empty_ext(3, 3, true);
  if (g1 == NULL || !game_is_wrapping(g1)) {
    fprintf(stderr, "Erreur : Wrapping devrait être activé.\n");
    if (g1) game_delete(g1);
    return false;
  }

  game g2 = game_new_empty_ext(3, 3, false);
  if (g2 == NULL || game_is_wrapping(g2)) {
    fprintf(stderr, "Erreur : Wrapping devrait être désactivé.\n");
    if (g2) game_delete(g2);
    return false;
  }

  game_delete(g1);
  game_delete(g2);
  return true;
}

bool test_wrapping() {
  game g = game_new_empty_ext(3, 3, true);
  uint next_i, next_j;

  // Wrapping horizontal
  game_get_ajacent_square(g, 0, 2, EAST, &next_i, &next_j);
  if (next_j != 0) {
    fprintf(stderr, "Erreur : Wrapping horizontal incorrect.\n");
    game_delete(g);
    return false;
  }

  // Wrapping vertical
  game_get_ajacent_square(g, 2, 0, SOUTH, &next_i, &next_j);
  if (next_i != 0) {
    fprintf(stderr, "Erreur : Wrapping vertical incorrect.\n");
    game_delete(g);
    return false;
  }

  game_delete(g);
  return true;
}

bool test_cross_piece() {
  game g = game_new_empty_ext(3, 3, false);
  game_set_piece_shape(g, 1, 1, CROSS);

  // Une pièce CROSS doit avoir des connexions dans toutes les directions
  if (!game_has_half_edge(g, 1, 1, NORTH)) return false;
  if (!game_has_half_edge(g, 1, 1, SOUTH)) return false;
  if (!game_has_half_edge(g, 1, 1, EAST)) return false;
  if (!game_has_half_edge(g, 1, 1, WEST)) return false;

  game_delete(g);
  return true;
}

bool test_undo_redo() {
  game g = game_new_empty_ext(3, 3, false);
  game_set_piece_shape(g, 1, 1, SEGMENT);

  // Coup
  game_play_move(g, 1, 1, 1);
  direction dir1 = game_get_piece_orientation(g, 1, 1);

  // Annuler
  game_undo(g);
  direction dir2 = game_get_piece_orientation(g, 1, 1);
  if (dir1 == dir2) {
    fprintf(stderr, "Erreur : Annulation incorrecte.\n");
    game_delete(g);
    return false;
  }

  // Refaire
  game_redo(g);
  direction dir3 = game_get_piece_orientation(g, 1, 1);
  if (dir3 != dir1) {
    fprintf(stderr, "Erreur : Refaire incorrect.\n");
    game_delete(g);
    return false;
  }

  game_delete(g);
  return true;
}

bool test_rectangular_grid() {
  uint rows = 3;
  uint cols = 4;
  game g = game_new_empty_ext(rows, cols, false);

  if (game_nb_rows(g) != rows || game_nb_cols(g) != cols) {
    game_delete(g);
    return false;
  }

  // Tester les limites de la grille
  for (uint i = 0; i < rows; i++) {
    for (uint j = 0; j < cols; j++) {
      game_set_piece_shape(g, i, j, CROSS);
      if (game_get_piece_shape(g, i, j) != CROSS) {
        game_delete(g);
        return false;
      }
    }
  }

  game_delete(g);
  return true;
}

bool test_history_clear() {
  game g = game_new_empty_ext(3, 3, false);

  // Faire quelques mouvements
  game_play_move(g, 0, 0, 1);
  game_play_move(g, 1, 1, 1);

  // Annuler un mouvement
  game_undo(g);

  // Faire un nouveau mouvement (doit vider l'historique redo)
  game_play_move(g, 2, 2, 1);

  // Tenter un redo (ne devrait rien faire)
  direction before = game_get_piece_orientation(g, 1, 1);
  game_redo(g);
  direction after = game_get_piece_orientation(g, 1, 1);

  if (before != after) {
    game_delete(g);
    return false;
  }

  game_delete(g);
  return true;
}

int main(int argc, char *argv[]) {
  if (argc < 2) {
    fprintf(stderr, "Erreur : Aucun test spécifié.\n");
    return EXIT_FAILURE;
  }

  fprintf(stderr, "=> Start test \"%s\"\n", argv[1]);
  bool ok = false;

  if (strcmp("game_new_ext", argv[1]) == 0) {
    ok = test_game_new_ext();
  } else if (strcmp("game_new_empty_ext", argv[1]) == 0) {
    ok = test_game_new_empty_ext();
  } else if (strcmp("game_nb_rows", argv[1]) == 0) {
    ok = test_game_nb_rows();
  } else if (strcmp("game_nb_cols", argv[1]) == 0) {
    ok = test_game_nb_cols();
  } else if (strcmp("game_is_wrapping", argv[1]) == 0) {
    ok = test_game_is_wrapping();
  } else if (strcmp("wrapping", argv[1]) == 0) {
    ok = test_wrapping();
  } else if (strcmp("cross_piece", argv[1]) == 0) {
    ok = test_cross_piece();
  } else if (strcmp("undo_redo", argv[1]) == 0) {
    ok = test_undo_redo();
  } else if (strcmp("rectangular_grid", argv[1]) == 0) {
    ok = test_rectangular_grid();
  } else if (strcmp("history_clear", argv[1]) == 0) {
    ok = test_history_clear();
  } else {
    fprintf(stderr, "Erreur : Test \"%s\" introuvable.\n", argv[1]);
    return EXIT_FAILURE;
  }

  if (ok) {
    fprintf(stderr, "Test \"%s\" terminé avec SUCCÈS.\n", argv[1]);
    return EXIT_SUCCESS;
  } else {
    fprintf(stderr, "Test \"%s\" a ÉCHOUÉ.\n", argv[1]);
    return EXIT_FAILURE;
  }
}