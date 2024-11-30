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
  if (i >= DEFAULT_SIZE || j >= DEFAULT_SIZE) {
    fprintf(stderr,
            "Error: i (%u) or j (%u) is out of bounds (DEFAULT_SIZE = %u)\n", i,
            j, DEFAULT_SIZE);
    exit(EXIT_FAILURE);
  }
}

game game_new(shape *shapes, direction *orientations) {
  game g = (game)malloc(sizeof(struct game_s));

  if (g == NULL) {
    fprintf(stderr, "Error: Cannot allocate memory for game structure\n");
    exit(EXIT_FAILURE);
  }

  g->d = (direction **)malloc(DEFAULT_SIZE * sizeof(direction *));
  g->s = (shape **)malloc(DEFAULT_SIZE * sizeof(shape *));

  if (g->d == NULL || g->s == NULL) {
    fprintf(stderr, "Error: Cannot allocate memory for board matrices\n");
    exit(EXIT_FAILURE);
  }
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    g->d[i] = (direction *)malloc(DEFAULT_SIZE * sizeof(direction));
    g->s[i] = (shape *)malloc(DEFAULT_SIZE * sizeof(shape));

    if (g->d[i] == NULL || g->s[i] == NULL) {
      fprintf(stderr,
              "Error: Cannot allocate memory for row %d of the matrices\n", i);
      exit(EXIT_FAILURE);
    }
  }
  // Calcul de l'index pour accéder à un élément spécifique dans les tableaux 1D
  // L'index correspond à la position de l'élément dans un tableau 1D qui
  // représente une matrice de taille DEFAULT_SIZE x DEFAULT_SIZE, en utilisant
  // un parcours ligne-major. index = i * m + j  , m est le nombre de colonne de
  // la matrice qu'on veux parcourir
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      int index = i * DEFAULT_SIZE + j;

      if (shapes != NULL) {
        g->s[i][j] = shapes[index];
      } else {
        g->s[i][j] = EMPTY;
      }

      if (orientations != NULL) {
        g->d[i][j] = orientations[index];
      } else {
        g->d[i][j] = NORTH;
      }
    }
  }

  return g;
}
game game_new_empty(void) { game_new(NULL, NULL); }

game game_copy(cgame g) {
  game new_game = game_new(NULL, NULL);
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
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

  for (int i = 0; i < DEFAULT_SIZE; i++) {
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
  if (i >= DEFAULT_SIZE || j >= DEFAULT_SIZE) {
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
  if (i >= DEFAULT_SIZE || j >= DEFAULT_SIZE) {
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
  if (i >= DEFAULT_SIZE || j >= DEFAULT_SIZE) {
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
  game gg = game_default_solution();

  if (gg != g) {
    return false;
  }
  return true;
}

void game_reset_orientation(game g) {
  check_game_exists(g);

  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      g->d[i][j] = NORTH;
    }
  }
}
void game_shuffle_orientation(game g) {
  check_game_exists(g);
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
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
    if (DEFAULT_SIZE != DEFAULT_SIZE) {  // Les deux jeux doivent être de même taille
        return false;
    }

    // Comparaison des pièces dans chaque case
    for (uint row = 0; row < DEFAULT_SIZE; row++) {
        for (uint col = 0; col < DEFAULT_SIZE; col++) {
            shape shape_game1 = game_get_piece_shape(game1, row, col);
            shape shape_game2 = game_get_piece_shape(game2, row, col);

            // Comparer les formes
            if (shape_game1 != shape_game2) {
                return false;
            }

            // Comparer les orientations si elles ne sont pas ignorées
            if (!ignore_orientation) {
                direction orientation_game1 = game_get_piece_orientation(game1, row, col);
                direction orientation_game2 = game_get_piece_orientation(game2, row, col);

                if (orientation_game1 != orientation_game2) {
                    return false;
                }
            }
        }
    }

    // Tous les éléments sont égaux
    return true;
}



static void dfs(cgame g, bool visited[DEFAULT_SIZE][DEFAULT_SIZE], uint i, uint j) {
    // Marque la case actuelle comme visitée
    visited[i][j] = true;

    // Parcourt toutes les directions
    for (direction d = 0; d < NB_DIRS; d++) {
        // Vérifie si une demi-arête existe dans cette direction
        if (game_has_half_edge(g, i, j, d)) {
            // Calcul des coordonnées de la case adjacente
            uint i_next = i, j_next = j;
            switch (d) {
                case NORTH: i_next = i - 1; break;
                case EAST:  j_next = j + 1; break;
                case SOUTH: i_next = i + 1; break;
                case WEST:  j_next = j - 1; break;
                default:
                    fprintf(stderr, "ERROR: INVALID DIRECTION\n");
                    exit(EXIT_FAILURE);
            }

            // Vérifie si la case adjacente est valide et non encore visitée
            if (i_next < DEFAULT_SIZE && j_next < DEFAULT_SIZE &&
                !visited[i_next][j_next] &&
                game_has_half_edge(g, i_next, j_next, (d + 2) % NB_DIRS)) {
                dfs(g, visited, i_next, j_next);
            }
        }
    }
}

