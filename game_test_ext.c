#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "game_struct.h"
#include "game.h"
#include "game_aux.h"
#include "game_ext.h"

bool test_game_new_ext() {
    uint rows = 3, cols = 3;
    shape shapes[] = {EMPTY, EMPTY, EMPTY,
                      EMPTY, EMPTY, EMPTY,
                      EMPTY, EMPTY, EMPTY};
    direction orientations[] = {NORTH, EAST, SOUTH,
                                 WEST, NORTH, EAST,
                                 SOUTH, WEST, NORTH};

    game g = game_new_ext(rows, cols, shapes, orientations, true);
    if (g == NULL) {
        fprintf(stderr, "Erreur : game_new_ext a retourné NULL.\n");
        return false;
    }

    // Vérification des dimensions
    if (game_nb_rows(g) != rows || game_nb_cols(g) != cols) {
        fprintf(stderr, "Erreur : Dimensions incorrectes (%u, %u).\n", 
                game_nb_rows(g), game_nb_cols(g));
        game_delete(g);
        return false;
    }

    // Vérification des orientations et des formes
    for (uint i = 0; i < rows; i++) {
        for (uint j = 0; j < cols; j++) {
            uint index = i * cols + j;
            if (g->d[i][j] != orientations[index] || g->s[i][j] != shapes[index]) {
                fprintf(stderr, "Erreur : Orientation ou forme incorrecte à (%u, %u).\n", i, j);
                game_delete(g);
                return false;
            }
        }
    }
    game_delete(g);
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

    // Vérification des dimensions
    if (game_nb_rows(g) != rows || game_nb_cols(g) != cols) {
        fprintf(stderr, "Erreur : Dimensions incorrectes (%u, %u).\n", 
                game_nb_rows(g), game_nb_cols(g));
        game_delete(g);
        return false;
    }

    // Vérification des valeurs par défaut
    for (uint i = 0; i < rows; i++) {
        for (uint j = 0; j < cols; j++) {
            if (g->d[i][j] != NORTH || g->s[i][j] != EMPTY) {
                fprintf(stderr, "Erreur : Valeurs par défaut incorrectes à (%u, %u).\n", i, j);
                game_delete(g);
                return false;
            }
        }
    }

    game_delete(g);
    return true;
}
bool test_game_nb_rows() {
    uint rows = 4, cols = 5;
    game g = game_new_empty_ext(rows, cols, false);
    if (g == NULL) {
        fprintf(stderr, "Erreur : game_new_empty_ext a retourné NULL.\n");
        return false;
    }

    if (game_nb_rows(g) != rows) {
        fprintf(stderr, "Erreur : Nombre de lignes incorrect (%u).\n", game_nb_rows(g));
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
        fprintf(stderr, "Erreur : Nombre de colonnes incorrect (%u).\n", game_nb_cols(g));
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
    }else if (strcmp("game_nb_cols", argv[1]) == 0) {
        ok = test_game_nb_cols();
    }else if (strcmp("game_is_wrapping", argv[1]) == 0) {
        ok = test_game_is_wrapping();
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