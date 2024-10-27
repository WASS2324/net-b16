#include "game.h"
#include "game_aux.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

bool default_check(game g) {

  return game_get_piece_shape(g, 0, 0) == 3 &&
         game_get_piece_orientation(g, 0, 0) == WEST &&
         game_get_piece_shape(g, 0, 1) == 1 &&
         game_get_piece_orientation(g, 0, 1) == NORTH &&
         game_get_piece_shape(g, 0, 2) == 1 &&
         game_get_piece_orientation(g, 0, 2) == WEST &&
         game_get_piece_shape(g, 0, 3) == 3 &&
         game_get_piece_orientation(g, 0, 3) == NORTH &&
         game_get_piece_shape(g, 0, 4) == 1 &&
         game_get_piece_orientation(g, 0, 4) == SOUTH &&
         game_get_piece_shape(g, 1, 0) == 4 &&
         game_get_piece_orientation(g, 1, 0) == SOUTH &&
         game_get_piece_shape(g, 1, 1) == 4 &&
         game_get_piece_orientation(g, 1, 1) == WEST &&
         game_get_piece_shape(g, 1, 2) == 4 &&
         game_get_piece_orientation(g, 1, 2) == NORTH &&
         game_get_piece_shape(g, 1, 3) == 4 &&
         game_get_piece_orientation(g, 1, 3) == EAST &&
         game_get_piece_shape(g, 1, 4) == 4 &&
         game_get_piece_orientation(g, 1, 4) == EAST &&
         game_get_piece_shape(g, 2, 0) == 1 &&
         game_get_piece_orientation(g, 2, 0) == EAST &&
         game_get_piece_shape(g, 2, 1) == 1 &&
         game_get_piece_orientation(g, 2, 1) == NORTH &&
         game_get_piece_shape(g, 2, 2) == 4 &&
         game_get_piece_orientation(g, 2, 2) == WEST &&
         game_get_piece_shape(g, 2, 3) == 1 &&
         game_get_piece_orientation(g, 2, 3) == WEST &&
         game_get_piece_shape(g, 2, 4) == 2 &&
         game_get_piece_orientation(g, 2, 4) == EAST &&
         game_get_piece_shape(g, 3, 0) == 1 &&
         game_get_piece_orientation(g, 3, 0) == SOUTH &&
         game_get_piece_shape(g, 3, 1) == 4 &&
         game_get_piece_orientation(g, 3, 1) == SOUTH &&
         game_get_piece_shape(g, 3, 2) == 4 &&
         game_get_piece_orientation(g, 3, 2) == NORTH &&
         game_get_piece_shape(g, 3, 3) == 3 &&
         game_get_piece_orientation(g, 3, 3) == WEST &&
         game_get_piece_shape(g, 3, 4) == 2 &&
         game_get_piece_orientation(g, 3, 4) == NORTH &&
         game_get_piece_shape(g, 4, 0) == 1 &&
         game_get_piece_orientation(g, 4, 0) == EAST &&
         game_get_piece_shape(g, 4, 1) == 4 &&
         game_get_piece_orientation(g, 4, 1) == WEST &&
         game_get_piece_shape(g, 4, 2) == 1 &&
         game_get_piece_orientation(g, 4, 2) == SOUTH &&
         game_get_piece_shape(g, 4, 3) == 1 &&
         game_get_piece_orientation(g, 4, 3) == EAST &&
         game_get_piece_shape(g, 4, 4) == 1 &&
         game_get_piece_orientation(g, 4, 4) == SOUTH;
}
bool game_test_out_of_range(cgame g, int i, int j) {
  if (i < 0 || i >= DEFAULT_SIZE || j < 0 || j >= DEFAULT_SIZE) {
    return true;
  }
  return false;
}

// Fonction de test pour game_is_connected
int test_game_is_connected() {
  int result = EXIT_SUCCESS;

  // Test 1: Vérifier qu'un jeu avec un pointeur nul retourne une erreur
  if (game_is_connected(NULL)) {
    fprintf(
        stderr,
        "Erreur : game_is_connected devrait échouer avec un pointeur nul.\n");
    result = EXIT_FAILURE;
  }

  // Test 2: Vérifier qu'un jeu non bien apparié n'est pas considéré comme
  // connecté
  game mispaired_game = game_new_empty();
  game_set_piece_shape(mispaired_game, 0, 0, TEE);
  game_set_piece_orientation(mispaired_game, 0, 0, NORTH);
  game_set_piece_shape(mispaired_game, 0, 1, ENDPOINT); // Pièce incompatible
  game_set_piece_orientation(mispaired_game, 0, 1, WEST);
  if (game_is_connected(mispaired_game)) {
    fprintf(stderr,
            "Erreur : un jeu non bien apparié ne devrait pas être connecté.\n");
    result = EXIT_FAILURE;
  }
  game_delete(mispaired_game);

  // Test 3: Vérifier qu'un jeu contenant uniquement des pièces `EMPTY` n'est
  // pas connecté
  game empty_game = game_new_empty();
  if (game_is_connected(empty_game)) {
    fprintf(stderr, "Erreur : un jeu vide ne devrait pas être connecté.\n");
    result = EXIT_FAILURE;
  }
  game_delete(empty_game);

  // Test 4: Vérifier la connectivité partielle avec des groupes de pièces
  // connectées mais isolées
  game isolated_game = game_new_empty();
  game_set_piece_shape(isolated_game, 0, 0, SEGMENT);
  game_set_piece_orientation(isolated_game, 0, 0, EAST);
  game_set_piece_shape(isolated_game, 0, 1, SEGMENT);
  game_set_piece_orientation(isolated_game, 0, 1, WEST); // Connecté entre eux
  game_set_piece_shape(isolated_game, 4, 4, ENDPOINT);   // Pièce isolée
  if (game_is_connected(isolated_game)) {
    fprintf(stderr, "Erreur : un jeu avec des groupes connectés isolés ne "
                    "devrait pas être considéré comme connecté.\n");
    result = EXIT_FAILURE;
  }
  game_delete(isolated_game);

  // Test 5: Vérifier que deux pièces connectées de manière incompatible ne sont
  // pas considérées comme connectées
  game incompatible_game = game_new_empty();
  game_set_piece_shape(incompatible_game, 1, 1, TEE);
  game_set_piece_orientation(incompatible_game, 1, 1, NORTH);
  game_set_piece_shape(incompatible_game, 1, 2, TEE); // Orientation opposée
  game_set_piece_orientation(incompatible_game, 1, 2, SOUTH);
  if (game_is_connected(incompatible_game)) {
    fprintf(stderr, "Erreur : des pièces connectées de manière incompatible ne "
                    "devraient pas être considérées comme connectées.\n");
    result = EXIT_FAILURE;
  }
  game_delete(incompatible_game);

  // Test 6: Vérifier qu'un jeu bien connecté est détecté correctement
  game connected_game = game_default_solution();
  if (!game_is_connected(connected_game)) {
    fprintf(stderr, "Erreur : un jeu entièrement connecté devrait être détecté "
                    "comme connecté.\n");
    result = EXIT_FAILURE;
  }
  game_delete(connected_game);

  // Test 7: Vérifier la connectivité d'un jeu avec une seule pièce isolée dans
  // un coin
  game single_piece_game = game_new_empty();
  game_set_piece_shape(single_piece_game, 0, 0,
                       ENDPOINT); // Pièce isolée dans le coin
  if (game_is_connected(single_piece_game)) {
    fprintf(stderr, "Erreur : une seule pièce isolée ne devrait pas être "
                    "considérée comme connectée.\n");
    result = EXIT_FAILURE;
  }
  game_delete(single_piece_game);

  // Test 8: Vérifier la connectivité après avoir vidé une pièce dans un jeu
  // initialement connecté
  game interrupted_game = game_default_solution();
  game_set_piece_shape(interrupted_game, 2, 2,
                       EMPTY); // Vide une pièce au centre
  if (game_is_connected(interrupted_game)) {
    fprintf(stderr, "Erreur : un jeu avec une pièce vide au centre ne devrait "
                    "pas être connecté.\n");
    result = EXIT_FAILURE;
  }
  game_delete(interrupted_game);

  if (result == EXIT_SUCCESS) {
    printf("Tous les tests de `game_is_connected` ont réussi !\n");
  }

  return result;
}
// GAME DEFAULT
int test_game_has_half_edge() {
  bool test;
  int res = EXIT_SUCCESS;
  game g = game_new_empty();
  if (g == NULL) {
    fprintf(stderr, "Le jeu n'a pas été crée");
    res = EXIT_FAILURE;
  }
  game_set_piece_shape(g, 0, 0, SEGMENT);
  game_set_piece_orientation(g, 0, 0, NORTH);

  bool test_SOUTH = game_has_half_edge(g, 0, 0, SOUTH);
  bool test_NORTH = game_has_half_edge(g, 0, 0, NORTH);
  bool test_EAST = game_has_half_edge(g, 0, 0, EAST);
  bool test_WEST = game_has_half_edge(g, 0, 0, WEST);

  test = test_SOUTH && test_NORTH && !test_WEST && !test_EAST;
  if (!test) {
    fprintf(stderr,
            "La fonction 'game_has_half_edge' Indique des information eronnée");
    res = EXIT_FAILURE;
  }
  return res;
}
int test_game_default() {
  int result = EXIT_SUCCESS;

  game g = game_default();
  if (!default_check(g)) {
    result = EXIT_FAILURE;
  }
  if (g == NULL) {
    fprintf(stderr, "Erreur : La fonction retourne une variable game vide.\n");
    result = EXIT_FAILURE;
  }

  if (g != NULL && game_won(g)) {
    fprintf(stderr, "Erreur : La fonction crée un jeu déjà résolu\n");
    result = EXIT_FAILURE;
  }
  // Vérification des pièces hors des limites
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      if (game_test_out_of_range(g, i, j)) {
        fprintf(stderr,
                "Erreur : Le jeu créé par game_default() a une pièce hors des "
                "limites aux indices (%d, %d).\n",
                i, j);
        result = EXIT_FAILURE;
      }
    }
  }
  game_delete(g);
  if (result == EXIT_SUCCESS) {
    printf("La fonction game_default() a passé tous les tests avec succès !\n");
  }
  return result;
}

// Test dummy simple
int test_dummy() { return EXIT_SUCCESS; }
int test_game_default_solution() {
  int resultat = EXIT_SUCCESS;
  game test = game_default_solution();
  if (test == NULL) {
    fprintf(stderr, "La fonction 'Game_default_solution' retourne une variable "
                    "Game de valeur NULL\n");
    resultat = EXIT_FAILURE;
  }
  if (!game_won(test)) {
    fprintf(stderr,
            "La fonction 'Game_default_solution' indique que le jeu n'est "
            "toujours pas gagné alors que le jeu devrait l'être\n ");
    resultat = EXIT_FAILURE;
  }
  // Vérification des pièces hors des limites
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      if (game_test_out_of_range(test, i, j)) {
        fprintf(stderr,
                "Erreur : Le jeu créé par game_default() a une pièce hors des "
                "limites aux indices (%d, %d).\n",
                i, j);
        resultat = EXIT_FAILURE;
      }
    }
  }
  game_delete(test);
  game var = game_default();
  game solution = game_default_solution();
  if (var == solution) {
    fprintf(stderr, "La fonction game_default_solution a la même valeur que "
                    "game_default\n");
    resultat = EXIT_FAILURE;
  }
  game_delete(var);
  game_delete(solution);
  if (resultat == EXIT_SUCCESS) {
    printf("La fonction 'Game_default_solution' a passé tous les tests avec "
           "succès !\n");
  }
  return resultat;
}

// Test game_well_paired
int test_game_is_well_paired() {
  int resultat = EXIT_SUCCESS;

  // Scénario 1 : Jeu bien apparié
  game well_paired_game = game_default_solution();
  if (!game_is_well_paired(well_paired_game)) {
    fprintf(stderr,
            "Erreur : Le jeu bien apparié est considéré comme mal apparié.\n");
    resultat = EXIT_FAILURE;
  }
  game_delete(well_paired_game);

  // Scénario 2 : Jeu mal apparié
  game mispaired_game = game_default();
  if (game_is_well_paired(mispaired_game)) {
    fprintf(stderr,
            "Erreur : Le jeu mal apparié est considéré comme bien apparié.\n");
    resultat = EXIT_FAILURE;
  }
  game_delete(mispaired_game);

  // Scénario 3 : Jeu vide
  game empty_game = game_new_empty();
  if (!game_is_well_paired(empty_game)) {
    fprintf(stderr, "Erreur : Le jeu vide est incorrectement considéré comme "
                    "mal apparié.\n");
    resultat = EXIT_FAILURE;
  }
  game_delete(empty_game);

  if (resultat == EXIT_SUCCESS) {
    printf("La fonction `game_is_well_paired` a passé tous les tests avec "
           "succès !\n");
  }

  return resultat;
}
int test_game_check_edge() {
  int result = EXIT_SUCCESS;

  game g = game_default();
  if (g == NULL) {
    fprintf(stderr, "Erreur : La fonction retourne une variable game vide.\n");
    return EXIT_FAILURE;
  }

  // Boucler sur toutes les cases de la grille
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      // Boucler sur toutes les directions
      for (direction d = 0; d < NB_DIRS; d++) {
        // Vérifier chaque arête
        edge_status status = game_check_edge(g, i, j, d);

        // Vérification des cas valides et invalides
        switch (d) {
        case NORTH:
          if (i == 0 && status != NOEDGE) {
            fprintf(stderr,
                    "Erreur : La case (%d, %d) ne devrait pas avoir d'arête "
                    "vers le nord.\n",
                    i, j);
            result = EXIT_FAILURE;
          }
          break;
        case SOUTH:
          if (i == DEFAULT_SIZE - 1 && status != NOEDGE) {
            fprintf(stderr,
                    "Erreur : La case (%d, %d) ne devrait pas avoir d'arête "
                    "vers le sud.\n",
                    i, j);
            result = EXIT_FAILURE;
          }
          break;
        case EAST:
          if (j == DEFAULT_SIZE - 1 && status != NOEDGE) {
            fprintf(stderr,
                    "Erreur : La case (%d, %d) ne devrait pas avoir d'arête "
                    "vers l'est.\n",
                    i, j);
            result = EXIT_FAILURE;
          }
          break;
        case WEST:
          if (j == 0 && status != NOEDGE) {
            fprintf(stderr,
                    "Erreur : La case (%d, %d) ne devrait pas avoir d'arête "
                    "vers l'ouest.\n",
                    i, j);
            result = EXIT_FAILURE;
          }
          break;
        default:
          break;
        }
      }
    }
  }

  game_delete(g);

  if (result == EXIT_SUCCESS) {
    printf(
        "La fonction game_check_edge() a passé tous les tests avec succès !\n");
  }

  return result;
}

int test_get_adjacent_square() {
  int res = EXIT_SUCCESS;
  game g = game_default();
  int i = 0;
  int j = 0;

  // Test des cases adjacentes au nord
  while (i < DEFAULT_SIZE) {
    if (!game_get_ajacent_square(g, 0, 0, NORTH, &i, &j)) {
      fprintf(stderr, "Erreur : le code indique qu'il y a un carreau au nord "
                      "alors qu'il n'y en a pas\n");
      res = EXIT_FAILURE;
    }
    i++;
  }

  // Test des cases adjacentes à l'ouest
  i = 0;
  j = 0;
  while (j < DEFAULT_SIZE) {
    if (!game_get_ajacent_square(g, 0, 0, WEST, &i, &j)) {
      fprintf(stderr, "Erreur : le code indique qu'il y a un carreau à l'ouest "
                      "alors qu'il n'y en a pas\n");
      res = EXIT_FAILURE;
    }
    j++;
  }

  // Test des cases adjacentes au sud
  i = DEFAULT_SIZE;
  j = 0;
  while (i > 0) {
    if (!game_get_ajacent_square(g, 0, 0, SOUTH, &i, &j)) {
      fprintf(stderr, "Erreur : le code indique qu'il y a un carreau au sud "
                      "alors qu'il n'y en a pas\n");
      res = EXIT_FAILURE;
    }
    i--;
  }

  // Test des cases adjacentes à l'est
  i = 0;
  j = DEFAULT_SIZE;
  while (j > 0) {
    if (!game_get_ajacent_square(g, 0, 0, EAST, &i, &j)) {
      fprintf(stderr, "Erreur : le code indique qu'il y a un carreau à l'est "
                      "alors qu'il n'y en a pas\n");
      res = EXIT_FAILURE;
    }
    j--;
  }

  if (res == EXIT_SUCCESS) {
    printf("La fonction `game_get_adjacent_square` a retourné un résultat "
           "correct !\n");
  }

  game_delete(g);
  return res;
}

int main(int argc, char *argv[]) {
  if (argc != 2) {
    fprintf(
        stderr,
        "Erreur : il faut passer exactement un argument (le nom du test).\n");
    return EXIT_FAILURE;
  }

  if (strcmp(argv[1], "game_is_connected") == 0) {
    bool res = test_game_is_connected();
    if (res) {
      printf("La fonction game is connected fait parfaitement son travail\n");
    } else {
      fprintf(stderr, "La fonction indique qu'il y'a une erreur\n");
    }
  } else if (strcmp(argv[1], "game_is_well_paired") == 0) {
    int test0 = test_game_is_well_paired();
    if (test0 == EXIT_FAILURE) {
      printf("Test de la fonction `game_is_well_paired` indique que la "
             "fonction ne fait pas bien son travail !\n");
    } else {
      printf("La fonction `game_is_well_paired` fonctionne correctement !\n");
    }
  } else if (strcmp(argv[1], "game_check_edge") == 0) {
    int test6 = test_game_check_edge();
    if (test6 == EXIT_FAILURE) {
      printf("Test de la fonction `game_check_edge` indique que la fonction ne "
             "fait pas bien son travail !\n");
    } else {
      printf("La fonction `game_check_edge` fonctionne correctement !\n");
    }
  } else if (strcmp(argv[1], "get_adjacent_square") == 0) {
    int test0 = test_get_adjacent_square();
    if (test0 == EXIT_FAILURE) {
      printf("Test de la fonction `get_adjacent_square` indique que la "
             "fonction ne fait pas bien son travail !\n");
    } else {
      printf("La fonction `get_adjacent_square` fonctionne correctement !\n");
    }
  } else if (strcmp(argv[1], "game_default") == 0) {
    int test1 = test_game_default();
    if (test1 == EXIT_FAILURE) {
      printf("Test de la fonction 'Game_default' indique que la fonction ne "
             "fait pas bien son travail \n");
    } else {
      printf("La fonction 'Game_default' fonctionne correctement ! \n");
    }
  } else if (strcmp(argv[1], "game_default_solution") == 0) {
    int test2 = test_game_default_solution();
    if (test2 == EXIT_FAILURE) {
      printf("Test de la fonction 'Game_default_solution' indique que la "
             "fonction ne fait pas bien son travail\n");
    } else {
      printf("La fonction Game_default_solution fonctionne correctement !\n");
    }
  } else if (strcmp(argv[1], "game_check_edge") == 0) {
    int test3 = test_game_check_edge();
    if (test3 == EXIT_FAILURE) {
      printf("Test de la fonction `game_check_edge` indique que la fonction ne "
             "fait pas bien son travail !\n");
    } else {
      printf("La fonction `game_check_edge` fonctionne correctement !\n");
    }
  } else if (strcmp(argv[1], "dummy") == 0) {
    int b = test_dummy();
    if (b == EXIT_SUCCESS) {
      printf("Le test dummy a été effectué avec succès\n");
    } else {
      printf("Le test dummy a échoué\n");
    }
  } else if (strcmp(argv[1], "game_has_half_edge") == 0) {
    int test99 = test_game_has_half_edge();
    if (test99 == EXIT_FAILURE) {
      printf("Test de la fonction 'Game_has_half_edge' indique que la "
             "fonction ne fait pas bien son travail\n");
    } else {
      printf("La fonction Game_has_half_edge fonctionne correctement !\n");
    }
  }

  else {
    fprintf(stderr, "Erreur : test inconnu '%s'.\n", argv[1]);
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}
