#include "game.h"
#include "game_aux.h"
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

bool test_dummy() { return true; }

bool test_game_set_piece_orientation() {
  game g = game_new_empty();
  game_set_piece_orientation(g, 1, 1, EAST);
  direction result_orientation = game_get_piece_orientation(g, 1, 1);
  printf("Expected: %d, Found: %d\n", EAST, result_orientation);
  bool result = (result_orientation == EAST);
  game_delete(g);
  return result;
}

bool test_game_set_piece_shape() {
  game g = game_default();
  assert(g != NULL);

  for (uint i = 0; i < DEFAULT_SIZE; i++) {
    for (uint j = 0; j < DEFAULT_SIZE; j++) {
      shape initial_shape = game_get_piece_shape(g, i, j);
      shape new_shape = (initial_shape + 1) % NB_SHAPES;

      game_set_piece_shape(g, i, j, new_shape);
      shape result_shape = game_get_piece_shape(g, i, j);

      if (result_shape != new_shape) {
        game_delete(g);
        return false;
      }
    }
  }

  game_delete(g);
  return true;
}

bool test_game_delete() {
  game g = game_default();
  assert(g != NULL);
  // Effectuez quelques opérations sur le jeu pour s'assurer qu'il est valide
  game_set_piece_shape(g, 0, 0, SEGMENT);
  assert(game_get_piece_shape(g, 0, 0) == SEGMENT);
  game_delete(g);
  // Après la suppression, g est un pointeur invalide.
  g = NULL;
  // Créons un nouveau jeu pour s'assurer que nous pouvons encore allouer de la
  // mémoire
  game new_g = game_default();
  assert(new_g != NULL);
  game_delete(new_g);

  return true;
}

shape *get_random_shape_tab(void) {
  shape *tab = malloc(DEFAULT_SIZE * DEFAULT_SIZE * sizeof(shape));
  if (tab == NULL) {
    return NULL;
  }

  for (int i = 0; i < DEFAULT_SIZE * DEFAULT_SIZE; i++) {
    tab[i] = rand() % NB_SHAPES;
  }

  return tab;
}

direction *get_random_dir_tab(void) {
  direction *tab = malloc(DEFAULT_SIZE * DEFAULT_SIZE * sizeof(direction));
  if (tab == NULL) {
    return NULL;
  }

  for (int i = 0; i < DEFAULT_SIZE * DEFAULT_SIZE; i++) {
    tab[i] = rand() % NB_DIRS;
  }

  return tab;
}

bool test_game_equal(void) {
  game g1 = game_default();
  game g2 = game_copy(g1);
  if (!game_equal(g1, g2, false)) {
    fprintf(stderr, "function should return true!!");
    return false;
  }
  game_play_move(g2, 0, 0, 1);
  if (game_equal(g1, g2, false)) {
    fprintf(stderr, "function should return false!!");
    return false;
  }
  game g3 = game_new_empty();
  if (game_equal(g1, g3, false)) {
    fprintf(stderr, "function should return false!!");
    return false;
  }
  game_delete(g1);
  game_delete(g2);
  game_delete(g3);
  return true;
}

bool test_game_copy() {
  game g = game_default();
  assert(g != NULL);
  game g1 = game_copy(g);
  assert(g1 != NULL);
  bool equal = game_equal(g, g1, false);
  game_delete(g1);
  return equal;
}

bool test_game_new() {

  game g = game_new(NULL, NULL);
  if (g == NULL) {
    fprintf(stderr, "game is null!\n");
    return false;
  }
  for (uint i = 0; i < DEFAULT_SIZE; i++) {
    for (uint j = 0; j < DEFAULT_SIZE; j++) {
      if (game_get_piece_shape(g, i, j) != EMPTY) {
        fprintf(stderr, "La fonction game_get_piece_shape a retourné un square "
                        "alors qu'elle etait sensé être vide !\n");
        return false;
      }
    }

    game gg = game_default();
    if (game_equal(g, gg, true)) {
      fprintf(stderr, "the two game should not be equal \n");
      return false;
    }
    game_delete(g);
    game_delete(gg);
    return true;
  }
}
bool test_game_new_empty() {
    printf("Début du test : création d'un nouveau jeu vide...\n");
    
    // Crée un nouveau jeu vide
    game g = game_new_empty();
    
    // Vérifie si le jeu est correctement alloué
    if (g == NULL) {
        fprintf(stderr, "Erreur critique : game_new_empty a retourné NULL, échec d'allocation.\n");
        return false;
    } else {
        printf("Allocation réussie : adresse du jeu %p\n", (void*)g);
    }

    bool success = true;  // Indicateur de succès pour le test

    // Vérifie chaque case du jeu pour la forme et l'orientation
    for (uint i = 0; i < DEFAULT_SIZE; i++) {
        for (uint j = 0; j < DEFAULT_SIZE; j++) {
            shape s = game_get_piece_shape(g, i, j);
            direction d = game_get_piece_orientation(g, i, j);

            // Affiche les détails de la case pour le débogage
            printf("Case (%u, %u): Forme = %d, Orientation = %d\n", i, j, s, d);

            // Vérifie si la case a la forme et l'orientation attendues
            if (s != EMPTY) {
                fprintf(stderr, "Erreur : La case (%u, %u) devrait être EMPTY mais a la forme %d.\n", i, j, s);
                success = false;
                goto end_test;  // Arrête dès qu'une erreur est trouvée
            }
            if (d != NORTH) {
                fprintf(stderr, "Erreur : La case (%u, %u) devrait être orientée NORTH mais a l'orientation %d.\n", i, j, d);
                success = false;
                goto end_test;  // Arrête dès qu'une erreur est trouvée
            }
        }
    }

    end_test:
    game_delete(g);

    if (success) {
        printf("Succès : Toutes les cases sont correctement initialisées avec EMPTY et NORTH.\n");
    } else {
        printf("Échec : Certaines cases n'ont pas été correctement initialisées.\n");
    }
    
    return success;
}
void usage(int argc, char *argv[]) {
  fprintf(stderr, "Usage : %s <testname>\n", argv[0]);
  exit(EXIT_FAILURE);
}
int main(int argc, char *argv[]) {
  if (argc == 1)
    usage(argc, argv); // Passez argc et argv ici

  bool res = false;
  fprintf(stderr, "=> Start test \"%s\"\n", argv[1]);

  if (strcmp("dummy", argv[1]) == 0) {
    res = test_dummy();
  } else if (strcmp("test_game_set_piece_orientation", argv[1]) == 0) {
    res = test_game_set_piece_orientation();
  } else if (strcmp("test_game_set_piece_shape", argv[1]) == 0) {
    res = test_game_set_piece_shape();
  } else if (strcmp("test_game_new", argv[1]) == 0) {
    res = test_game_new();
  } else if (strcmp("test_game_new_empty", argv[1]) == 0) {
    res = test_game_new_empty();
  } else if (strcmp("test_game_delete", argv[1]) == 0) {
    res = test_game_delete();
  } else if (strcmp("test_game_equal", argv[1]) == 0) {
    res = test_game_equal();
  } else if (strcmp("test_game_copy", argv[1]) == 0) {
    res = test_game_copy();
  } else {
    fprintf(stderr, "Erreur: test \"%s\" non trouvé!\n", argv[1]);
    return EXIT_FAILURE;
  }

  if (res) {
    printf("Test \"%s\" terminé : SUCCES\n", argv[1]);
    return EXIT_SUCCESS;
  } else {
    fprintf(stderr, "Test \"%s\" terminé : ECHEC\n", argv[1]);
    return EXIT_FAILURE;
  }
}
