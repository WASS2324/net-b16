#include "game.h"
#include "queue.h"



#include "game_aux.h"

#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"
#include "game_struct.h"
#include "queue.h"

void _stack_push_move(queue* q, move m)
{
  assert(q);
  move* pm = malloc(sizeof(move));
  assert(pm);
  *pm = m;
  queue_push_head(q, pm);
}

/* ************************************************************************** */

game game_new_empty_ext(uint nb_rows, uint nb_cols, bool wrapping);
void game_update_flags(game g);
move _stack_pop_move(queue* q)
{
  assert(q);
  move* pm = queue_pop_head(q);
  assert(pm);
  move m = *pm;
  free(pm);
  return m;
}

/* ************************************************************************** */

bool _stack_is_empty(queue* q)
{
  assert(q);
  return queue_is_empty(q);
}

/* ************************************************************************** */

void _stack_clear(queue* q)
{
  assert(q);
  queue_clear_full(q, free);
  assert(queue_is_empty(q));
}
/* ************************************************************************** */

game game_new_ext(uint nb_rows, uint nb_cols, direction* direction, bool wrapping) {
  game g = game_new_empty_ext(nb_rows, nb_cols, wrapping);
  assert(g);
  // set squares
  for (uint i = 0; i < g->nb_rows; i++)
    for (uint j = 0; j < g->nb_cols; j++) {
      shape s = direction[i * nb_cols + j];
      g->s[i][j] = s;
    }
  return g;
}

/* ************************************************************************** */

game game_new_empty_ext(uint nb_rows, uint nb_cols, bool wrapping) {
  game g = (game)malloc(sizeof(struct game_s));
  assert(g);
  g->nb_rows = nb_rows;
  g->nb_cols = nb_cols;
  g->wrapping = wrapping;
  g->s = (shape**)malloc(g->nb_rows * sizeof(shape*));
  assert(g->s);
  for (uint i = 0; i < g->nb_rows; i++) {
    g->s[i] = (shape*)calloc(g->nb_cols, sizeof(shape));
    assert(g->s[i]);
  }

  // initialize history
  g->history = queue_new();
  assert(g->history);
  g->redo_history = queue_new();
  assert(g->redo_history);
  return g;
}

/* ************************************************************************** */

uint game_nb_rows(cgame g) { return g->nb_rows; }

/* ************************************************************************** */

uint game_nb_cols(cgame g) { return g->nb_cols; }

/* ************************************************************************** */

bool game_is_wrapping(cgame g) { return g->wrapping; }

/* ************************************************************************** */

void game_undo(game g) {
  assert(g);
  if (_stack_is_empty(g->history)) return;
  move m = _stack_pop_move(g->history);
  g->s[m.i][m.j] = m.old;
  _stack_push_move(g->redo_history, m);
}

/* ************************************************************************** */

void game_redo(game g) {
  assert(g);
  if (_stack_is_empty(g->redo_history)) return;
  move m = _stack_pop_move(g->redo_history);
  g->s[m.i][m.j] = m.new;
  _stack_push_move(g->history, m);
}

/* ************************************************************************** */

void game_print(cgame g) {
  int max_size = 10;

  printf("  ");
  for (int j = 0; j < max_size; j++) {
    printf("%d ", j);
  }
  printf("\n  ");
  for (int j = 0; j < max_size; j++) {
    printf("-");
  }
  printf("\n");

  for (int i = 0; i < max_size; i++) {
    printf("%d|", i);
    for (int j = 0; j < max_size; j++) {
      if (i >= g->nb_rows || j >= g->nb_cols) {
        printf("  ");
      } else {
        shape s = game_get_piece_shape(g, i, j);
        direction d = game_get_piece_orientation(g, i, j);

        char symbol = ' ';
        if (s == 1)
          symbol = 'T';
        else if (s == 2)
          symbol = '>';
        else if (s == 3)
          symbol = 'v';
        else if (s == 4)
          symbol = '<';
        else if (s == 5)  // Cross
          symbol = '+';

        printf("%c ", symbol);
      }
    }
    printf("|\n");
  }

  printf("  ");
  for (int j = 0; j < max_size; j++) {
    printf("-");
  }
  printf("\n");
}

game game_default(void) {
  // Créer un jeu vide
  game g = game_new_empty();
  uint nb_rows = g->nb_rows;
  uint nb_cols = g->nb_cols;
  nb_rows = 5;
  nb_cols = 5;

  if (g == NULL) {
    fprintf(stderr, "Erreur lors de la création du jeu vide.\n");
    exit(EXIT_FAILURE);
  }

  // Définir les formes et orientations pour chaque pièce en suivant la grille
  // donnée
  shape default_shapes[5][5] = {{3, 1, 1, 3, 1},
                                {4, 4, 4, 4, 4},
                                {1, 1, 4, 1, 2},
                                {1, 4, 4, 3, 2},
                                {1, 4, 1, 1, 1}};

  direction default_orientations[5][5] = {{WEST, NORTH, WEST, NORTH, SOUTH},
                                          {SOUTH, WEST, NORTH, EAST, EAST},
                                          {EAST, NORTH, WEST, WEST, EAST},
                                          {SOUTH, SOUTH, NORTH, WEST, NORTH},
                                          {EAST, WEST, SOUTH, EAST, SOUTH}};

  // Remplir le jeu avec ces valeurs
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      game_set_piece_shape(g, i, j, default_shapes[i][j]);
      game_set_piece_orientation(g, i, j, default_orientations[i][j]);
    }
  }

  return g;
}

game game_default_solution(void) {
  game g = game_new_empty();
  game_set_piece_shape(g, 0, 0, CORNER);
  game_set_piece_orientation(g, 0, 0, EAST);
  game_set_piece_shape(g, 0, 1, ENDPOINT);
  game_set_piece_orientation(g, 0, 1, WEST);
  game_set_piece_shape(g, 0, 2, ENDPOINT);
  game_set_piece_orientation(g, 0, 2, EAST);
  game_set_piece_shape(g, 0, 3, CORNER);
  game_set_piece_orientation(g, 0, 3, SOUTH);
  game_set_piece_shape(g, 0, 4, ENDPOINT);
  game_set_piece_orientation(g, 0, 4, SOUTH);
  game_set_piece_shape(g, 1, 0, TEE);
  game_set_piece_orientation(g, 1, 0, EAST);
  game_set_piece_shape(g, 1, 1, TEE);
  game_set_piece_orientation(g, 1, 1, SOUTH);
  game_set_piece_shape(g, 1, 2, TEE);
  game_set_piece_orientation(g, 1, 2, SOUTH);
  game_set_piece_shape(g, 1, 3, TEE);
  game_set_piece_orientation(g, 1, 3, NORTH);
  game_set_piece_shape(g, 1, 4, TEE);
  game_set_piece_orientation(g, 1, 4, WEST);
  game_set_piece_shape(g, 2, 0, ENDPOINT);
  game_set_piece_orientation(g, 2, 0, NORTH);
  game_set_piece_shape(g, 2, 1, ENDPOINT);
  game_set_piece_orientation(g, 2, 1, NORTH);
  game_set_piece_shape(g, 2, 2, TEE);
  game_set_piece_orientation(g, 2, 2, EAST);
  game_set_piece_shape(g, 2, 3, ENDPOINT);
  game_set_piece_orientation(g, 2, 3, WEST);
  game_set_piece_shape(g, 2, 4, SEGMENT);
  game_set_piece_orientation(g, 2, 4, NORTH);
  game_set_piece_shape(g, 3, 0, ENDPOINT);
  game_set_piece_orientation(g, 3, 0, EAST);
  game_set_piece_shape(g, 3, 1, TEE);
  game_set_piece_orientation(g, 3, 1, SOUTH);
  game_set_piece_shape(g, 3, 2, TEE);
  game_set_piece_orientation(g, 3, 2, NORTH);
  game_set_piece_shape(g, 3, 3, CORNER);
  game_set_piece_orientation(g, 3, 3, SOUTH);
  game_set_piece_shape(g, 3, 4, SEGMENT);
  game_set_piece_orientation(g, 3, 4, NORTH);
  game_set_piece_shape(g, 4, 0, ENDPOINT);
  game_set_piece_orientation(g, 4, 0, EAST);
  game_set_piece_shape(g, 4, 1, TEE);
  game_set_piece_orientation(g, 4, 1, NORTH);
  game_set_piece_shape(g, 4, 2, ENDPOINT);
  game_set_piece_orientation(g, 4, 2, WEST);
  game_set_piece_shape(g, 4, 3, ENDPOINT);
  game_set_piece_orientation(g, 4, 3, NORTH);
  game_set_piece_shape(g, 4, 4, ENDPOINT);
  game_set_piece_orientation(g, 4, 4, NORTH);

  return g;
}

bool game_get_ajacent_square(cgame g, uint i, uint j, direction d,
                             uint* pi_next, uint* pj_next) {
  // Vérification des préconditions
  if (!g || i >= g->nb_rows || j >= g->nb_cols || !pi_next || !pj_next) {
    return false;  // Paramètres invalides
  }

  // Initialiser les coordonnées adjacentes avec les valeurs actuelles
  *pi_next = i;
  *pj_next = j;

  // Calcul des nouvelles coordonnées selon la direction
  switch (d) {
    case NORTH:
      if (i > 0) {  // Si on peut monter
        *pi_next = i - 1;
        return true;
      } else if (g->wrapping) {  // Mode torique : aller en bas
        *pi_next = g->nb_rows - 1;
        return true;
      }
      break;

    case EAST:
      if (j < g->nb_cols - 1) {  // Si on peut aller à droite
        *pj_next = j + 1;
        return true;
      } else if (g->wrapping) {  // Mode torique : aller à gauche
        *pj_next = 0;
        return true;
      }
      break;

    case SOUTH:
      if (i < g->nb_rows - 1) {  // Si on peut descendre
        *pi_next = i + 1;
        return true;
      } else if (g->wrapping) {  // Mode torique : aller en haut
        *pi_next = 0;
        return true;
      }
      break;

    case WEST:
      if (j > 0) {  // Si on peut aller à gauche
        *pj_next = j - 1;
        return true;
      } else if (g->wrapping) {  // Mode torique : aller à droite
        *pj_next = g->nb_cols - 1;
        return true;
      }
      break;

    default:
      return false;  // Direction invalide
  }

  // Si aucune case adjacente valide n'a été trouvée
  return false;
}

bool game_has_half_edge(cgame game, uint row, uint col, direction dir) {
  // Vérification des pointeurs
  if (game == NULL) {
    fprintf(stderr, "ERREUR : POINTEUR INVALIDE\n");
    return false;  // Retourne false au lieu de terminer brutalement
  }

  // Gestion du wrapping
  if (game->wrapping) {
    row = (row + game->nb_rows) % game->nb_rows;
    col = (col + game->nb_cols) % game->nb_cols;
  }

  // Vérification des limites si wrapping est désactivé
  if (!game->wrapping && (row >= game->nb_rows || col >= game->nb_cols)) {
    fprintf(stderr, "ERREUR : INDICE HORS LIMITE\n");
    return false;
  }

  // Récupération des informations sur la pièce
  shape piece_shape = game_get_piece_shape(game, row, col);
  direction piece_orientation = game_get_piece_orientation(game, row, col);

  // Vérification des formes et des orientations
  switch (piece_shape) {
    case EMPTY:
      return false;
    case ENDPOINT:
      return (dir == piece_orientation);
    case SEGMENT:
      return (dir == piece_orientation ||
              dir == (piece_orientation + 2) % NB_DIRS);
    case CORNER:
      return (dir == piece_orientation ||
              dir == (piece_orientation + 1) % NB_DIRS);
    case TEE:
      return (dir == piece_orientation ||
              dir == (piece_orientation + 1) % NB_DIRS ||
              dir == (piece_orientation + 3) % NB_DIRS);
    default:
      fprintf(stderr, "ERREUR : FORME INVALIDE\n");
      return false;  // Retourne false au lieu de terminer le programme
  }
}

edge_status game_check_edge(cgame game, uint row, uint col, direction dir) {
  if (game == NULL) {
    fprintf(stderr, "ERROR: INVALID POINTER\n");
    exit(EXIT_FAILURE);
  }

  // Appliquer le wrapping si activé
  if (game->wrapping) {
    row = (row + game->nb_rows) % game->nb_rows;
    col = (col + game->nb_cols) % game->nb_cols;
  } else if (row >= game->nb_rows || col >= game->nb_cols) {
    fprintf(stderr, "ERROR: INDEX OUT OF RANGE\n");
    exit(EXIT_FAILURE);
  }

  // Gestion des bords sans wrapping
  if (!game->wrapping) {
    if (row == 0 && dir == NORTH) {
      return game_has_half_edge(game, row, col, dir) ? MISMATCH : NOEDGE;
    }
    if (row == game->nb_rows - 1 && dir == SOUTH) {
      return game_has_half_edge(game, row, col, dir) ? MISMATCH : NOEDGE;
    }
    if (col == 0 && dir == WEST) {
      return game_has_half_edge(game, row, col, dir) ? MISMATCH : NOEDGE;
    }
    if (col == game->nb_cols - 1 && dir == EAST) {
      return game_has_half_edge(game, row, col, dir) ? MISMATCH : NOEDGE;
    }
  }

  uint adjacent_row = row;
  uint adjacent_col = col;

  switch (dir) {
    case NORTH:
      adjacent_row = (row == 0 && game->wrapping) ? game->nb_rows - 1 : row - 1;
      break;
    case EAST:
      adjacent_col = (col == game->nb_cols - 1 && game->wrapping) ? 0 : col + 1;
      break;
    case SOUTH:
      adjacent_row = (row == game->nb_rows - 1 && game->wrapping) ? 0 : row + 1;
      break;
    case WEST:
      adjacent_col = (col == 0 && game->wrapping) ? game->nb_cols - 1 : col - 1;
      break;
    default:
      fprintf(stderr, "ERROR: INVALID DIRECTION\n");
      exit(EXIT_FAILURE);
  }

  if (!game->wrapping &&
      (adjacent_row >= game->nb_rows || adjacent_col >= game->nb_cols)) {
    return NOEDGE;
  }

  direction opposite_dir = (dir + 2) % NB_DIRS;
  bool has_edge_current = game_has_half_edge(game, row, col, dir);
  bool has_edge_adjacent =
      game_has_half_edge(game, adjacent_row, adjacent_col, opposite_dir);

  if (has_edge_current && has_edge_adjacent) {
    return MATCH;
  } else if (has_edge_current || has_edge_adjacent) {
    return MISMATCH;
  } else {
    return NOEDGE;
  }
}
static void dfs(cgame g, bool visited[g->nb_rows][g->nb_cols], uint i, uint j) {
  // Marquer la case actuelle comme visitée
  visited[i][j] = true;

  // Parcourir toutes les directions
  for (direction d = 0; d < NB_DIRS; d++) {
    // Vérifier si une demi-arête existe dans cette direction
    if (game_has_half_edge(g, i, j, d)) {
      // Calculer les coordonnées de la case adjacente
      uint i_next = i, j_next = j;
      switch (d) {
        case NORTH:
          if (i > 0) i_next = i - 1;  // Vérifier si on ne sort pas des limites
          break;
        case EAST:
          if (j < g->nb_cols - 1) j_next = j + 1;
          break;
        case SOUTH:
          if (i < g->nb_rows - 1) i_next = i + 1;
          break;
        case WEST:
          if (j > 0) j_next = j - 1;
          break;
        default:
          fprintf(stderr, "ERREUR : DIRECTION INVALIDE dans dfs\n");
          exit(EXIT_FAILURE);
      }

      // Vérifier si la case adjacente est valide, non visitée et connectée
      if (!visited[i_next][j_next] &&
          game_has_half_edge(g, i_next, j_next, (d + 2) % NB_DIRS)) {
        dfs(g, visited, i_next, j_next);
      }
    }
  }
}

bool game_is_connected(cgame g) {
  if (g == NULL) {
    fprintf(stderr, "ERROR: INVALID POINTER\n");
    exit(EXIT_FAILURE);
  }
  g->wrapping;
  bool visited[g->nb_rows][g->nb_cols];
  memset(visited, false, sizeof(visited));  // Initialise tout à false

  // Trouve une première pièce non vide pour commencer la recherche
  uint start_i = 0, start_j = 0;
  bool found_start = false;
  for (uint i = 0; i < g->nb_rows && !found_start; i++) {
    for (uint j = 0; j < g->nb_cols && !found_start; j++) {
      if (game_get_piece_shape(g, i, j) != EMPTY) {
        start_i = i;
        start_j = j;
        found_start = true;
      }
    }
  }

  // Si aucune pièce non vide n'est trouvée, le jeu est connecté (vide)
  if (!found_start) {
    return true;
  }

  // Lance la recherche en profondeur depuis la pièce de départ
  dfs(g, visited, start_i, start_j);

  // Vérifie que toutes les pièces non vides ont été visitées
  for (uint i = 0; i < g->nb_rows; i++) {
    for (uint j = 0; j < g->nb_cols; j++) {
      if (game_get_piece_shape(g, i, j) != EMPTY && !visited[i][j]) {
        return false;  // Une pièce non vide n'est pas connectée
      }
    }
  }
  return true;  // Toutes les pièces sont connectées
}

bool game_is_well_paired(cgame g) {
  if (g == NULL) {
    fprintf(stderr, "ERROR: INVALID POINTER\n");
    return false;
  }

  for (uint i = 0; i < g->nb_rows; i++) {
    for (uint j = 0; j < g->nb_cols; j++) {
      if (game_get_piece_shape(g, i, j) == EMPTY) continue;

      for (int d = 0; d < NB_DIRS; d++) {
        if (game_check_edge(g, i, j, d) == MISMATCH) {
          return false;
        }
      }
    }
  }
  return true;
}
