#include "game_tools.h"

#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_private.h"
#include "game_struct.h"
#include "queue.h"
#include "string.h"

char shape_to_char(shape s) {
  switch (s) {
    case SEGMENT:
      return 'S';
    case CROSS:
      return 'X';
    case TEE:
      return 'T';
    case ENDPOINT:
      return 'N';
    case EMPTY:
      return 'E';
    case CORNER:
      return 'C';
    default:
      fprintf(stderr, "Erreur : Forme inconnue (%d)\n", s);
      exit(EXIT_FAILURE);
  }
}

char direction_to_char(direction d) {
  switch (d) {
    case SOUTH:
      return 'S';
    case WEST:
      return 'W';
    case NORTH:
      return 'N';
    case EAST:
      return 'E';
    default:
      fprintf(stderr, "Error: Unknown orientation (%d)\n", d);
      exit(EXIT_FAILURE);
  }
}

shape translate_char_to_shape(char a) {
  switch (a) {
    case 'C':
      return CORNER;
    case 'T':
      return TEE;
    case 'E':
      return EMPTY;
    case 'N':
      return ENDPOINT;
    case 'S':
      return SEGMENT;
    case 'X':
      return CROSS;
    default:
      fprintf(stderr, "Erreur : Forme inconnue '%c'\n", a);
      exit(EXIT_FAILURE);
  }
}

direction translate_char_to_direction(char a) {
  switch (a) {
    case 'N':
      return NORTH;
    case 'S':
      return SOUTH;
    case 'E':
      return EAST;
    case 'W':
      return WEST;
    default:
      fprintf(stderr, "Erreur : Orientation inconnue '%c'\n", a);
      exit(EXIT_FAILURE);
  }
}

game game_load(char* filename) {
  FILE* file = fopen(filename, "r");
  if (!file) {
    fprintf(stderr, "Error: Cannot open file %s\n", filename);
    exit(EXIT_FAILURE);
  }

  uint nb_rows, nb_cols, wrapping;
  int ret = fscanf(file, "%u %u %u", &nb_rows, &nb_cols, &wrapping);
  assert(ret == 3);
  bool res_wrapping = (wrapping != 0);

  shape* shapes = malloc(nb_rows * nb_cols * sizeof(shape));
  direction* dirs = malloc(nb_rows * nb_cols * sizeof(direction));

  for (uint i = 0; i < nb_rows; i++) {
    for (uint j = 0; j < nb_cols; j++) {
      char s, d;
      ret = fscanf(file, " %c%c", &s, &d);
      assert(ret == 2);
      shapes[i * nb_cols + j] = translate_char_to_shape(s);
      dirs[i * nb_cols + j] = translate_char_to_direction(d);
    }
  }

  fclose(file);
  game g = game_new_ext(nb_rows, nb_cols, shapes, dirs, res_wrapping);
  free(shapes);
  free(dirs);
  return g;
}
void game_save(cgame g, char* filename) {
  FILE* file = fopen(filename, "w");
  if (!file) {
    fprintf(stderr, "Erreur : Impossible de créer le fichier %s\n", filename);
    exit(EXIT_FAILURE);
  }

  fprintf(file, "%u %u %u\n", game_nb_rows(g), game_nb_cols(g),
          game_is_wrapping(g) ? 1 : 0);

  for (uint i = 0; i < game_nb_rows(g); i++) {
    for (uint j = 0; j < game_nb_cols(g); j++) {
      shape s = game_get_piece_shape(g, i, j);
      direction d = game_get_piece_orientation(g, i, j);

      fprintf(file, "%c%c", shape_to_char(s), direction_to_char(d));

      if (j < game_nb_cols(g) - 1) {
        fprintf(file, " ");
      }
    }
    fprintf(file, "\n");
  }

  fclose(file);
}

game game_random(uint nb_rows, uint nb_cols, bool wrapping, uint nb_empty,
                 uint nb_extra) {
  if (nb_rows * nb_cols < 2 || nb_empty > (nb_rows * nb_cols - 2)) return NULL;

  game g = game_new_empty_ext(nb_rows, nb_cols, wrapping);
  if (!g) return NULL;

  uint i, j, ni, nj;
  direction d;
  bool placed = false;
  for (int attempts = 0; attempts < 100; attempts++) {
    i = rand() % nb_rows;
    j = rand() % nb_cols;
    d = rand() % NB_DIRS;
    if (game_get_ajacent_square(g, i, j, d, &ni, &nj)) {
      game_set_piece_shape(g, i, j, ENDPOINT);
      game_set_piece_orientation(g, i, j, d);
      game_set_piece_shape(g, ni, nj, ENDPOINT);
      game_set_piece_orientation(g, ni, nj, OPPOSITE_DIR(d));
      placed = true;
      break;
    }
  }
  if (!placed) {
    game_delete(g);
    return NULL;
  }

  // Expansion
  int desired = nb_rows * nb_cols - nb_empty;
  int current = 2;
  while (current < desired) {
    // Collecte des candidats
    typedef struct {
      uint i, j;
      direction d;
    } Candidate;
    Candidate* candidates = NULL;
    size_t count = 0;

    for (uint x = 0; x < nb_rows; x++)
      for (uint y = 0; y < nb_cols; y++)
        if (game_get_piece_shape(g, x, y) != EMPTY)
          for (direction dir = 0; dir < NB_DIRS; dir++)
            if (!game_has_half_edge(g, x, y, dir)) {
              uint adj_i, adj_j;
              if (game_get_ajacent_square(g, x, y, dir, &adj_i, &adj_j) &&
                  game_get_piece_shape(g, adj_i, adj_j) == EMPTY) {
                candidates =
                    realloc(candidates, (count + 1) * sizeof(Candidate));
                candidates[count++] = (Candidate){x, y, dir};
              }
            }

    if (count == 0) {
      game_delete(g);
      free(candidates);
      return NULL;
    }
    size_t idx = rand() % count;
    Candidate sel = candidates[idx];
    if (_add_edge(g, sel.i, sel.j, sel.d))
      current++;
    else {
      game_delete(g);
      free(candidates);
      return NULL;
    }
    free(candidates);
  }

  // Ajout de cycles
  for (uint e = 0; e < nb_extra; e++) {
    typedef struct {
      uint i, j;
      direction d;
    } ExtraCandidate;
    ExtraCandidate* extras = NULL;
    size_t count = 0;

    for (uint x = 0; x < nb_rows; x++)
      for (uint y = 0; y < nb_cols; y++)
        if (game_get_piece_shape(g, x, y) != EMPTY)
          for (direction dir = 0; dir < NB_DIRS; dir++)
            if (!game_has_half_edge(g, x, y, dir)) {
              uint adj_i, adj_j;
              if (game_get_ajacent_square(g, x, y, dir, &adj_i, &adj_j) &&
                  game_get_piece_shape(g, adj_i, adj_j) != EMPTY &&
                  !game_has_half_edge(g, adj_i, adj_j, OPPOSITE_DIR(dir))) {
                extras = realloc(extras, (count + 1) * sizeof(ExtraCandidate));
                extras[count++] = (ExtraCandidate){x, y, dir};
              }
            }

    if (count == 0) break;
    size_t idx = rand() % count;
    ExtraCandidate sel = extras[idx];
    _add_edge(g, sel.i, sel.j, sel.d);
    free(extras);
  }

  return g;
}

static void get_possible_directions(shape s, direction* dirs, uint* nb_dirs) {
  *nb_dirs = 0;
  switch (s) {
    case SEGMENT:
      dirs[(*nb_dirs)++] = NORTH;  // Représente NORTH et SOUTH
      dirs[(*nb_dirs)++] = EAST;   // Représente EAST et WEST
      break;
    case CROSS:
      dirs[(*nb_dirs)++] = NORTH;  // Toutes les orientations sont équivalentes
      break;
    default:  // CORNER, TEE, ENDPOINT
      for (direction d = NORTH; d <= WEST; d++) {
        dirs[(*nb_dirs)++] = d;
      }
      break;
  }
}

// Vérification locale des arêtes (inchangée ici, mais pourrait être améliorée)
static bool _check_local_edges(game g, uint i, uint j) {
  if (j > 0) {  // Voisin à gauche
    if (game_check_edge(g, i, j - 1, EAST) == MISMATCH) return false;
  }
  if (i > 0) {  // Voisin au-dessus
    if (game_check_edge(g, i - 1, j, SOUTH) == MISMATCH) return false;
  }
  return true;
}
// Fonction récursive modifiée pour un backtracking correct
static bool _solve_recursive(game g, uint i, uint j) {
  uint nb_rows = game_nb_rows(g);
  uint nb_cols = game_nb_cols(g);

  // Condition de victoire : toutes les pièces ont été placées
  if (i >= nb_rows) {
    return game_won(g);
  }

  uint next_i = (j + 1 < nb_cols) ? i : i + 1;
  uint next_j = (j + 1 < nb_cols) ? j + 1 : 0;

  shape s = game_get_piece_shape(g, i, j);
  direction original_dir = game_get_piece_orientation(
      g, i, j);  // Sauvegarder l'orientation initiale
  direction dirs[4];
  uint nb_dirs;
  get_possible_directions(s, dirs, &nb_dirs);

  for (uint k = 0; k < nb_dirs; k++) {
    game_set_piece_orientation(g, i, j, dirs[k]);
    if (_check_local_edges(g, i, j)) {  // Vérification locale
      if (_solve_recursive(g, next_i, next_j)) {
        return true;  // Solution trouvée
      }
    }
    // Restaurer l'orientation initiale pour le backtracking
    game_set_piece_orientation(g, i, j, original_dir);
  }
  return false;  // Aucune solution trouvée
}


bool game_partial_valid(game g, uint i, uint j) {
  uint nb_rows = game_nb_rows(g);
  uint nb_cols = game_nb_cols(g);

  // Pour toutes les lignes entièrement fixées (avant la ligne i)
  for (uint r = 0; r < i; r++) {
    for (uint c = 0; c < nb_cols; c++) {
      if (!_check_local_edges(g, r, c)) {
        return false;
      }
    }
  }
  // Pour la ligne i, seules les colonnes avant j ont été fixées
  for (uint c = 0; c < j; c++) {
    if (!_check_local_edges(g, i, c)) {
      return false;
    }
  }
  return true;
}






// Compte le nombre total de solutions
static void _count_solutions_recursive(game g, uint i, uint j, uint* nb_solutions) {
  uint nb_rows = game_nb_rows(g);
  uint nb_cols = game_nb_cols(g);

  // Optimisation : Abandonner si la configuration partielle est incohérente
  // On suppose que game_partial_valid vérifie que la configuration construite jusqu'à la case (i,j) peut
  // encore mener à une solution.
  if (!game_partial_valid(g, i, j)) {
    return;
  }

  if (i >= nb_rows) {
    if (game_won(g)) {
      (*nb_solutions)++;  // Solution valide trouvée
    }
    return;
  }

  uint next_i = (j + 1 < nb_cols) ? i : i + 1;
  uint next_j = (j + 1 < nb_cols) ? j + 1 : 0;

  shape s = game_get_piece_shape(g, i, j);
  direction dirs[4];
  uint nb_dirs;
  get_possible_directions(s, dirs, &nb_dirs);

  // Sauvegarde l'orientation courante pour le backtracking
  direction original_orientation = game_get_piece_orientation(g, i, j);

  for (uint k = 0; k < nb_dirs; k++) {
    game_set_piece_orientation(g, i, j, dirs[k]);
    _count_solutions_recursive(g, next_i, next_j, nb_solutions);
  }
  // Restaurer l'orientation initiale avant de sortir de la fonction
  game_set_piece_orientation(g, i, j, original_orientation);
}

uint game_nb_solutions(cgame g) {
  assert(g);
  game g_copy = game_copy(g);  // Travailler sur une copie
  uint nb_solutions = 0;
  _count_solutions_recursive(g_copy, 0, 0, &nb_solutions);
  game_delete(g_copy);
  return nb_solutions;
}


bool game_solve(game g) {
  if (!g) return false;  // Vérification de la validité du jeu

  // Créer une copie du jeu pour ne pas modifier l'original
  game g_copy = game_copy(g);
  if (!g_copy) return false;  // Échec si la copie ne peut pas être créée

  // Tenter de résoudre le jeu sur la copie
  bool solved = _solve_recursive(g_copy, 0, 0);

  // Si une solution est trouvée, appliquer les orientations au jeu original
  if (solved) {
    for (uint i = 0; i < game_nb_rows(g); i++) {
      for (uint j = 0; j < game_nb_cols(g); j++) {
        direction d = game_get_piece_orientation(g_copy, i, j);
        game_set_piece_orientation(g, i, j, d);
      }
    }
  }

  // Libérer la mémoire de la copie
  game_delete(g_copy);

  return solved;  // Retourner true si résolu, false sinon
}