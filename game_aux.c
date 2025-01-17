#include "game_aux.h"

#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_moves.h"
#include "game_struct.h"
#include "queue.h"
const char *shape_to_char(shape s, direction d) {
  switch (s) {
    case EMPTY:
      return " ";  // Case vide
    case ENDPOINT:
      switch (d) {
        case NORTH:
          return "^";
        case EAST:
          return ">";
        case SOUTH:
          return "v";
        case WEST:
          return "<";
        default:
          return "?";
      }
    case SEGMENT:
      switch (d) {
        case NORTH:
        case SOUTH:
          return "|";
        case EAST:
        case WEST:
          return "-";
        default:
          return "?";
      }
    case CORNER:
      switch (d) {
        case SOUTH:
          return "\u2510";  // └
        case WEST:
          return "\u2518";  // ┘
        case NORTH:
          return "\u2514";  // ┐u2514
        case EAST:
          return "\u250C";  // ┌
        default:
          return "?";
      }
    case TEE:
      switch (d) {
        case SOUTH:
          return "\u252C";  // ┬
        case WEST:
          return "\u2524";  // ┤
        case NORTH:
          return "\u2534";  // ┴
        case EAST:
          return "\u251C";  // ├
        default:
          return "?";
      }
    default:
      return "?";
  }
}

// Fonction d'affichage
void game_print(cgame g) {
  if (!g) {
    printf("Le jeu est invalide (null).\n");
    exit(EXIT_FAILURE);
  }

  // Utilisation des dimensions dynamiques
  uint nb_rows = g->nb_rows;
  uint nb_cols = g->nb_cols;

  // Affichage des numéros de colonnes
  printf("   ");
  for (uint col = 0; col < nb_cols; col++) {
    printf("%u ", col);
  }
  printf("\n   ");

  // Ligne de séparation
  for (uint col = 0; col < nb_cols; col++) {
    printf("--");
  }
  printf("-\n");

  // Affichage des lignes de la grille
  for (uint i = 0; i < nb_rows; i++) {
    printf("%u |", i);  // Affiche le numéro de ligne
    for (uint j = 0; j < nb_cols; j++) {
      // Déréférencement des pointeurs pour obtenir la forme et l'orientation
      shape s = g->s[i][j];
      direction d = g->d[i][j];
      printf("%s ", shape_to_char(s, d));
    }
    printf("|\n");
  }

  // Ligne de séparation finale
  printf("   ");
  for (uint col = 0; col < nb_cols; col++) {
    printf("--");
  }
  printf("-\n");
}

// Implémentation de la fonction game_default

game game_default(void) {
  game g = game_new_empty();
  if (g == NULL) {
    fprintf(stderr, "erreur");
    exit(EXIT_FAILURE);
  }
  // D

  shape shapes[5 * 5] = {
      CORNER,   ENDPOINT, ENDPOINT, CORNER,   ENDPOINT,  // Ligne 0
      TEE,      TEE,      TEE,      TEE,      TEE,       // Ligne 1
      ENDPOINT, ENDPOINT, TEE,      ENDPOINT, SEGMENT,   // Ligne 2
      ENDPOINT, TEE,      TEE,      CORNER,   SEGMENT,   // Ligne 3
      ENDPOINT, TEE,      ENDPOINT, ENDPOINT, ENDPOINT   // Ligne 4
  };

  direction orientations[5 * 5] = {
      WEST,  NORTH, WEST,  NORTH, SOUTH,  // Ligne 0
      SOUTH, WEST,  NORTH, EAST,  EAST,   // Ligne 1
      EAST,  NORTH, WEST,  WEST,  WEST,   // Ligne 2
      SOUTH, SOUTH, NORTH, WEST,  NORTH,  // Ligne 3
      EAST,  WEST,  SOUTH, EAST,  SOUTH   // Ligne 4
  };

  for (uint i = 0; i < 5; i++) {
    for (uint j = 0; j < 5; j++) {
      game_set_piece_shape(g, i, j, shapes[i * 5 + j]);
      game_set_piece_orientation(g, i, j, orientations[i * 5 + j]);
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
                             uint *pi_next, uint *pj_next) {
  if (g == NULL || pi_next == NULL || pj_next == NULL) {
    return false;
  }

  switch (d) {
    case NORTH:
      *pi_next = (i == 0 && g->wrapping) ? g->nb_rows - 1 : i - 1;
      *pj_next = j;
      break;
    case EAST:
      *pi_next = i;
      *pj_next = (j == g->nb_cols - 1 && g->wrapping) ? 0 : j + 1;
      break;
    case SOUTH:
      *pi_next = (i == g->nb_rows - 1 && g->wrapping) ? 0 : i + 1;
      *pj_next = j;
      break;
    case WEST:
      *pi_next = i;
      *pj_next = (j == 0 && g->wrapping) ? g->nb_cols - 1 : j - 1;
      break;
    default:
      return false;
  }

  if (*pi_next >= g->nb_rows || *pj_next >= g->nb_cols) {
    return false;
  }

  return true;
}

bool game_has_half_edge(cgame game, uint row, uint col, direction dir) {
  if (game == NULL) {
    fprintf(stderr, "ERROR: INVALID POINTER\n");
    exit(EXIT_FAILURE);
  }
  if (row >= game->nb_rows || col >= game->nb_cols) {
    fprintf(stderr, "ERROR: INDEX OUT OF RANGE\n");
    exit(EXIT_FAILURE);
  }

  shape piece_shape = game_get_piece_shape(game, row, col);
  direction piece_orientation = game_get_piece_orientation(game, row, col);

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
    case CROSS:
      return true;
    default:
      fprintf(stderr, "ERROR: INVALID SHAPE\n");
      exit(EXIT_FAILURE);
  }
}

edge_status game_check_edge(cgame g, uint i, uint j, direction d) {
  if (g == NULL || i >= game_nb_rows(g) || j >= game_nb_cols(g)) {
    fprintf(stderr, "Invalid game or indices out of bounds\n");
    exit(EXIT_FAILURE);
  }

  bool hh1, hh2;  // Half-edge presence flags

  switch (d) {
    case NORTH:
      hh1 = game_has_half_edge(g, i, j, NORTH);
      if (i == 0) {  // Topmost row
        if (g->wrapping) {
          hh2 = game_has_half_edge(g, g->nb_rows - 1, j, SOUTH);
        } else {
          return hh1 ? MISMATCH : NOEDGE;
        }
      } else {
        hh2 = game_has_half_edge(g, i - 1, j, SOUTH);
      }
      break;

    case SOUTH:
      hh1 = game_has_half_edge(g, i, j, SOUTH);
      if (i == g->nb_rows - 1) {  // Bottommost row
        if (g->wrapping) {
          hh2 = game_has_half_edge(g, 0, j, NORTH);
        } else {
          return hh1 ? MISMATCH : NOEDGE;
        }
      } else {
        hh2 = game_has_half_edge(g, i + 1, j, NORTH);
      }
      break;

    case WEST:
      hh1 = game_has_half_edge(g, i, j, WEST);
      if (j == 0) {  // Leftmost column
        if (g->wrapping) {
          hh2 = game_has_half_edge(g, i, g->nb_cols - 1, EAST);
        } else {
          return hh1 ? MISMATCH : NOEDGE;
        }
      } else {
        hh2 = game_has_half_edge(g, i, j - 1, EAST);
      }
      break;

    case EAST:
      hh1 = game_has_half_edge(g, i, j, EAST);
      if (j == g->nb_cols - 1) {  // Rightmost column
        if (g->wrapping) {
          hh2 = game_has_half_edge(g, i, 0, WEST);
        } else {
          return hh1 ? MISMATCH : NOEDGE;
        }
      } else {
        hh2 = game_has_half_edge(g, i, j + 1, WEST);
      }
      break;

    default:
      fprintf(stderr, "Invalid direction\n");
      return NOEDGE;
  }

  if (hh1 && hh2) {
    return MATCH;
  } else if (hh1 || hh2) {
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

  // Parcours de chaque pièce du jeu
  for (uint i = 0; i < g->nb_rows; i++) {
    for (uint j = 0; j < g->nb_cols; j++) {
      if (game_get_piece_shape(g, i, j) == EMPTY) continue;

      for (direction d = 0; d < NB_DIRS; d++) {
        edge_status status = game_check_edge(g, i, j, d);

        // Ajout de logs pour identifier les erreurs
        if (status == MISMATCH) {
          fprintf(stderr, "Mismatch found at (%u, %u) in direction %d\n", i, j,
                  d);
          return false;
        }
      }
    }
  }

  return true;
}

void game_undo(game g) {
  if (!g || queue_is_empty(g->history)) return;

  // Récupérer le dernier mouvement
  move_t *last_move = queue_pop_head(g->history);
  if (!last_move) return;

  // Restaurer l'orientation précédente
  g->d[last_move->row][last_move->col] = last_move->old_dir;

  // Ajouter le mouvement à l'historique redo
  queue_push_head(g->redo_history, last_move);
}

void game_redo(game g) {
  if (!g || queue_is_empty(g->redo_history)) return;

  // Récupérer le dernier mouvement annulé
  move_t *last_move = queue_pop_head(g->redo_history);
  if (!last_move) return;

  // Appliquer le mouvement
  g->d[last_move->row][last_move->col] =
      (last_move->old_dir + last_move->nb_turns) % 4;

  // Ajouter le mouvement à l'historique undo
  queue_push_head(g->history, last_move);
}