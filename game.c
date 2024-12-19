#include "game.h"

#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "game_aux.h"
#include "game_struct.h"

void check_game_exists(cgame g) {
  if (g == NULL) {
    fprintf(stderr, "Error: game does not exist\n");
    exit(EXIT_FAILURE);
  }
}
void check_indices(uint i, uint j) {
  game g;
  if (i >= g->nb_rows || j >= g->nb_cols) {
    fprintf(stderr,
            "Error: i (%u) or j (%u) is out of bounds (i = %u) (j=%u)\n", i,
            j, g->nb_rows , g->nb_cols);
    exit(EXIT_FAILURE);
  }
}

game game_new(shape *shapes, direction *orientations) {
    // Allouer la structure du jeu
    game g = (game)malloc(sizeof(struct game_s));
    if (g == NULL) {
        fprintf(stderr, "Error: Cannot allocate memory for game structure\n");
        exit(EXIT_FAILURE);
    }

    // Initialiser les dimensions du jeu
    uint nb_rows = 5;
    uint nb_cols = 5;
    g->nb_rows = nb_rows;
    g->nb_cols = nb_cols;

    // Allouer les matrices
    g->d = (direction **)malloc(g ->nb_rows * sizeof(direction *));
    g->s = (shape **)malloc(g->nb_rows * sizeof(shape *));
    if (g->d == NULL || g->s == NULL) {
        fprintf(stderr, "Error: Cannot allocate memory for board matrices\n");
        free(g); // Libérer la structure principale
        exit(EXIT_FAILURE);
    }

    for (uint i = 0; i < nb_rows; i++) {
        g->d[i] = (direction *)malloc(g->nb_cols * sizeof(direction));
        g->s[i] = (shape *)malloc(g->nb_cols * sizeof(shape));
        if (g->d[i] == NULL || g->s[i] == NULL) {
            fprintf(stderr, "Error: Cannot allocate memory for row %u of the matrices\n", i);

            // Libérer les ressources déjà allouées
            for (uint k = 0; k < i; k++) {
                free(g->d[k]);
                free(g->s[k]);
            }
            free(g->d);
            free(g->s);
            free(g);
            exit(EXIT_FAILURE);
        }
    }

    // Initialiser les matrices avec les données fournies ou des valeurs par défaut
    for (uint i = 0; i < nb_rows; i++) {
        for (uint j = 0; j < g-> nb_cols; j++) {
            uint index = i * g-> nb_cols + j;

            g->s[i][j] = (shapes != NULL) ? shapes[index] : EMPTY;
            g->d[i][j] = (orientations != NULL) ? orientations[index] : NORTH;
        }
    }

    return g;
}

game game_new_empty(void) { game_new(NULL, NULL); }

game game_copy(cgame g) {
  game new_game = game_new(NULL, NULL);
  uint nb_rows = g->nb_rows;
  uint nb_cols =g->nb_cols ;
  nb_rows =5 ;
  nb_cols =5;
  for (int i = 0; i < nb_rows; i++) {
    for (int j = 0; j < nb_cols; j++) {
      new_game->s[i][j] = g->s[i][j];
      new_game->d[i][j] = g->d[i][j];
    }
  }

  return new_game;
}

void game_delete(game g) {
  if (g == NULL) {
    fprintf(stderr, "Error: NULL game pointer\n");
    return;
  }

  for (int i = 0; i < g->nb_rows; i++) {
    free(g->s[i]);
    free(g->d[i]);
  }
  free(g->s);
  free(g->d);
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
  if (i >= g->nb_rows|| j >= g->nb_cols) {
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
  check_indices(i, j);
  return g->s[i][j];
}
direction game_get_piece_orientation(cgame g, uint i, uint j) {
  check_game_exists(g);
  check_indices(i, j);
  return g->d[i][j];
}

// anis

void game_play_move(game g, uint i, uint j, int nb_quarter_turns) {
  if (g == NULL) {
    fprintf(stderr, "Le jeu n'existe pas\n");
    exit(EXIT_FAILURE);
  }
  if (i >= g->nb_rows || j >= g->nb_cols) {
    fprintf(stderr, "i ou j est supérieur à la taille par défaut\n");
    exit(EXIT_FAILURE);
  }

  direction current = g->d[i][j];
  int new_orientation = (current + nb_quarter_turns) % 4;

  if (new_orientation < 0) {
    new_orientation += 4;
  }

  g->d[i][j] = (direction)new_orientation;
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
  // Vérification des pointeurs
  if (game1 == NULL || game2 == NULL) {
    fprintf(stderr, "ERROR: INVALID POINTER\n");
    return false;
  }

  // Comparaison des tailles (toujours DEFAULT_SIZE dans ce cas)
  if (game1->nb_rows != game2->nb_rows || game1->nb_cols != game2->nb_cols ) { 
     // Les deux jeux doivent être de même taille
    return false;
  }

  // Comparaison des pièces dans chaque case
  for (uint row = 0; row < game1->nb_rows; row++) {
    for (uint col = 0; col < game1->nb_cols; col++) {
      shape shape_game1 = game_get_piece_shape(game1, row, col);
      shape shape_game2 = game_get_piece_shape(game2, row, col);

      // Comparer les formes
      if (shape_game1 != shape_game2) {
        return false;
      }

      // Comparer les orientations si elles ne sont pas ignorées
      if (!ignore_orientation) {
        direction orientation_game1 =
            game_get_piece_orientation(game1, row, col);
        direction orientation_game2 =
            game_get_piece_orientation(game2, row, col);

        if (orientation_game1 != orientation_game2) {
          return false;
        }
      }
    }
  }

  // Tous les éléments sont égaux
  return true;
}

