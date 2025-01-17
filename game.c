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

void check_game_exists(cgame g) {
  if (g == NULL) {
    fprintf(stderr, "Error: game does not exist\n");
    exit(EXIT_FAILURE);
  }
}
void check_indices(cgame g, uint i, uint j) {
  if (!g) {
    fprintf(stderr, "Error: game object is NULL\n");
    exit(EXIT_FAILURE);
  }

  if (i >= g->nb_rows || j >= g->nb_cols) {
    fprintf(stderr,
            "Error: i (%u) or j (%u) is out of bounds (nb_rows = %u, nb_cols = "
            "%u)\n",
            i, j, g->nb_rows, g->nb_cols);
    exit(EXIT_FAILURE);
  }
}

game game_new(shape *shapes, direction *orientations) {
  // Allouer la structure du jeu
  game g = (game)malloc(sizeof(struct game_s));
  if (g == NULL) {
    fprintf(stderr, "Error: Cannot allocate memory for game structure\n");
    return NULL;
  }

  // Initialiser les dimensions du jeu
  g->nb_rows = 5;
  g->nb_cols = 5;

  // Allouer les matrices
  g->d = (direction **)calloc(g->nb_rows, sizeof(direction *));
  g->s = (shape **)calloc(g->nb_rows, sizeof(shape *));
  if (g->d == NULL || g->s == NULL) {
    fprintf(stderr, "Error: Cannot allocate memory for board matrices\n");
    game_delete(g);  // Libérer toute la mémoire
    return NULL;
  }

  for (uint i = 0; i < g->nb_rows; i++) {
    g->d[i] = (direction *)calloc(g->nb_cols, sizeof(direction));
    g->s[i] = (shape *)calloc(g->nb_cols, sizeof(shape));
    if (g->d[i] == NULL || g->s[i] == NULL) {
      fprintf(stderr, "Error: Memory allocation failed at row %u\n", i);
      game_delete(g);  // Libérer toute la mémoire
      return NULL;
    }
  }

  // Initialiser les matrices avec les données fournies ou des valeurs par
  // défaut
  for (uint i = 0; i < g->nb_rows; i++) {
    for (uint j = 0; j < g->nb_cols; j++) {
      uint index = i * g->nb_cols + j;
      g->s[i][j] = (shapes != NULL) ? shapes[index] : EMPTY;
      g->d[i][j] = (orientations != NULL) ? orientations[index] : NORTH;
    }
  }

  return g;
}

game game_new_empty(void) {
  // Créer un nouveau jeu avec des valeurs par défaut (vide)
  game g = game_new(NULL, NULL);
  if (!g) return NULL;

  // Allouer des files pour l'historique et l'historique des redos
  g->history = queue_new();
  g->redo_history = queue_new();

  // Vérifier si l'allocation des files a échoué
  if (!g->history || !g->redo_history) {
    if (g->history) queue_free(g->history);
    if (g->redo_history) queue_free(g->redo_history);
    game_delete(g);
    return NULL;
  }

  return g;
}

game game_copy(cgame g) {
  if (!g) {
    fprintf(stderr, "Erreur : le jeu source est NULL.\n");
    exit(EXIT_FAILURE);
  }

  // Allocation de la structure game
  game copie = malloc(sizeof(struct game_s));
  if (!copie) {
    fprintf(stderr, "Erreur : allocation mémoire échouée pour la copie.\n");
    exit(EXIT_FAILURE);
  }

  // Copie des attributs simples
  copie->nb_rows = g->nb_rows;
  copie->nb_cols = g->nb_cols;
  copie->wrapping = g->wrapping;

  // Allocation des tableaux direction et shape
  copie->d = malloc(copie->nb_rows * sizeof(direction *));
  copie->s = malloc(copie->nb_rows * sizeof(shape *));
  if (!copie->d || !copie->s) {
    fprintf(stderr, "Erreur : allocation mémoire échouée pour les tableaux.\n");
    free(copie->d);
    free(copie->s);
    free(copie);
    exit(EXIT_FAILURE);
  }

  // Allocation et copie des données dans les tableaux
  for (uint i = 0; i < copie->nb_rows; i++) {
    copie->d[i] = malloc(copie->nb_cols * sizeof(direction));
    copie->s[i] = malloc(copie->nb_cols * sizeof(shape));
    if (!copie->d[i] || !copie->s[i]) {
      fprintf(stderr, "Erreur : allocation mémoire échouée pour une ligne.\n");

      // Libération des ressources allouées en cas d'erreur
      for (uint j = 0; j <= i; j++) {
        free(copie->d[j]);
        free(copie->s[j]);
      }
      free(copie->d);
      free(copie->s);
      free(copie);
      exit(EXIT_FAILURE);
    }

    for (uint j = 0; j < copie->nb_cols; j++) {
      copie->d[i][j] = g->d[i][j];
      copie->s[i][j] = g->s[i][j];
    }
  }

  // Initialisation des piles d'historique à des piles vides
  copie->history = queue_new();
  copie->redo_history = queue_new();

  if (!copie->history || !copie->redo_history) {
    fprintf(stderr,
            "Erreur : échec de l'initialisation des piles d'historique.\n");

    // Libération des ressources allouées en cas d'erreur
    for (uint i = 0; i < copie->nb_rows; i++) {
      free(copie->d[i]);
      free(copie->s[i]);
    }
    free(copie->d);
    free(copie->s);
    free(copie);
    exit(EXIT_FAILURE);
  }

  return copie;
}

void game_delete(game g) {
  if (!g) {
    return;
  }
  if (g->d) {
    for (uint i = 0; i < g->nb_rows; i++) {
      if (g->d[i]) {
        free(g->d[i]);
      }
    }
    free(g->d);
  }

  if (g->s) {
    for (uint i = 0; i < g->nb_rows; i++) {
      if (g->s[i]) {
        free(g->s[i]);
      }
    }
    free(g->s);
  }
  if (g->history) {
    queue_free(g->history);
  }

  if (g->redo_history) {
    queue_free(g->redo_history);
  }

  free(g);
}

void game_set_piece_shape(game g, uint i, uint j, shape s) {
  if (g == NULL) {
    fprintf(stderr, "Error: NULL game pointer\n");
    return;
  }
  if (i >= g->nb_rows || j >= g->nb_cols) {
    fprintf(stderr, "Error: Invalid coordinates (i=%u, j=%u)\n", i, j);
    return;
  }

  g->s[i][j] = s;
}

void game_set_piece_orientation(game g, uint i, uint j, direction o) {
  if (g == NULL) {
    fprintf(stderr, "Error: NULL game pointer\n");
    return;
  }
  if (i >= g->nb_rows || j >= g->nb_cols) {
    fprintf(stderr, "Error: Invalid coordinates (i=%u, j=%u)\n", i, j);
    return;
  }
  if (o < NORTH || o > WEST) {
    fprintf(stderr, "Error: Invalid direction (%d)\n", o);
    return;
  }

  g->d[i][j] = o;
}

shape game_get_piece_shape(cgame g, uint i, uint j) {
  check_game_exists(g);
  check_indices(g, i, j);
  return g->s[i][j];
}
direction game_get_piece_orientation(cgame g, uint i, uint j) {
  check_game_exists(g);
  check_indices(g, i, j);
  return g->d[i][j];
}

// anis

void game_play_move(game g, uint i, uint j, int nb_turns) {
  if (!g || i >= g->nb_rows || j >= g->nb_cols) return;

  // Sauvegarder l'état actuel dans l'historique
  move_t *move = malloc(sizeof(move_t));
  if (!move) return;

  move->row = i;
  move->col = j;
  move->old_dir = g->d[i][j];
  move->nb_turns = nb_turns;

  // Vider l'historique redo car on ne peut plus l'utiliser
  if (g->redo_history) {
    queue_clear_full(g->redo_history, free);
  }

  // Appliquer le mouvement
  int new_orientation = (g->d[i][j] + nb_turns) % 4;
  if (new_orientation < 0) new_orientation += 4;
  g->d[i][j] = new_orientation;

  // Ajouter le mouvement à l'historique
  if (g->history) {
    queue_push_head(g->history, move);
  } else {
    free(move);
  }
}
// function made by anis
bool game_won(cgame g) {
  if (g == NULL) {
    fprintf(stderr, "game does not exist");
    exit(EXIT_FAILURE);
  }

  // Vérifie si toutes les pièces sont bien connectées
  if (!game_is_connected(g)) {
    return false;
  }

  // Vérifie si toutes les pièces sont bien appariées
  if (!game_is_well_paired(g)) {
    return false;
  }

  return true;
}

void game_reset_orientation(game g) {
  check_game_exists(g);

  for (int i = 0; i < g->nb_rows; i++) {
    for (int j = 0; j < g->nb_cols; j++) {
      g->d[i][j] = NORTH;
    }
  }
}
void game_shuffle_orientation(game g) {
  check_game_exists(g);
  for (int i = 0; i < g->nb_rows; i++) {
    for (int j = 0; j < g->nb_cols; j++) {
      int random = rand() % 4;
      switch (random) {
        case 0:
          g->d[i][j] = NORTH;
          break;
        case 1:
          g->d[i][j] = EAST;
          break;
        case 2:
          g->d[i][j] = SOUTH;
          break;
        case 3:
          g->d[i][j] = WEST;
          break;
      }
    }
  }
}

bool game_equal(cgame game1, cgame game2, bool ignore_orientation) {
  if (!game1 || !game2) return false;

  // Vérifier les dimensions
  if (game1->nb_rows != game2->nb_rows || game1->nb_cols != game2->nb_cols) {
    return false;
  }
  if (game1->wrapping != game2->wrapping) {
    return false;
  }
  // Comparer chaque case
  for (uint i = 0; i < game1->nb_rows; i++) {
    for (uint j = 0; j < game1->nb_cols; j++) {
      // Vérifier les formes
      if (game1->s[i][j] != game2->s[i][j]) {
        return false;
      }

      // Vérifier les orientations si nécessaire
      if (!ignore_orientation && game1->d[i][j] != game2->d[i][j]) {
        return false;
      }
    }
  }

  return true;
}
