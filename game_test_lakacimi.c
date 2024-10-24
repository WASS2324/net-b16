#include <stdbool.h>
#include <stdio.h>
#include<stdlib.h>
#include<string.h>
#include "game.h"
#include"game_aux.h"
#include <assert.h>


  bool test_dummy(){
    return EXIT_SUCCESS;
}

bool test_game_set_piece_orientation() {
    game g = game_default();
    assert(g != NULL);

    for (uint i = 0; i < DEFAULT_SIZE; i++) {
        for (uint j = 0; j < DEFAULT_SIZE; j++) {
            direction initial_dir = game_get_piece_orientation(g, i, j);
            direction new_dir = (initial_dir + 1) % NB_DIRS;

            game_set_piece_orientation(g, i, j, new_dir);
            direction result_dir = game_get_piece_orientation(g, i, j);

            if (result_dir != new_dir) {
                game_delete(g);
                return false;
            }
        }
    }

    game_delete(g);
    return true;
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
    // Créons un nouveau jeu pour s'assurer que nous pouvons encore allouer de la mémoire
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
    shape *s1 = get_random_shape_tab();
    direction *dr1 = get_random_dir_tab();
    shape *s2 = get_random_shape_tab();
    direction *dr2 = get_random_dir_tab();
    game g1;
    game g2;

    if (!s1 || !dr1 || !s2 || !dr2) {
        free(s1);
        free(dr1);
        free(s2);
        free(dr2);
        return false;
    }

    g1 = game_new(s1, dr1);
    g2 = game_new(s2, dr2);

    bool are_equal = game_equal(g1, g2, true);

    free(s1);
    free(dr1);
    free(s2);
    free(dr2);
    game_delete(g1);
    game_delete(g2);

    return are_equal;
}

bool test_game_copy() {
    game g = game_default();
    assert(g != NULL);
    game g1 = game_copy(g);
    assert(g1 != NULL);
    bool equal = game_equal(g, g1, true);
    game_delete(g1);
    return equal;
}


bool test_game_new() {
    game g = game_new_empty();
    if (g == NULL) return false;

    for (uint i = 0; i < DEFAULT_SIZE; i++) {
        for (uint j = 0; j < DEFAULT_SIZE; j++) {
            if (game_get_piece_shape(g, i, j) != EMPTY) return false;
            if (game_get_piece_orientation(g, i, j) != NORTH) return false;
        }
    }

    game_delete(g);
    return true;
}


bool test_game_new_empty() {
    game g = game_new_empty();
    if (g == NULL) return false;

    for (uint i = 0; i < DEFAULT_SIZE; i++) {
        for (uint j = 0; j < DEFAULT_SIZE; j++) {
            if (game_get_piece_shape(g, i, j) != EMPTY) {
                game_delete(g);
                return false;
            }
            if (game_get_piece_orientation(g, i, j) != NORTH) {
                game_delete(g);
                return false;
            }
        }
    }

    game_delete(g);
    return true;
}
void usage(int argc , char *argv[]){
    fprintf(stderr," Usage : %s <testname> [<...>]\n",argv[0]);
    exit(EXIT_FAILURE);
}
 int main (int argc , char *argv[]){

    bool res = false; 
    if(argc == 1)
        usage(argc , argv);

    fprintf(stderr,"=> Start test \"%s\"\n" , argv[1]);

    if(strcmp("dummy" , argv[1]) == 0){
    printf( "Test \"%s\" finished : SUCCES\n", argv[1]);
    res = test_dummy();
    }
    else if(strcmp("test_game_set_piece_orientation" , argv[1]) == 0){
    fprintf(stderr, "Test \"%s\" finished : SUCCES\n", argv[1]);
    res = test_game_set_piece_orientation();
    }

    else if(strcmp("test_game_set_piece_shape" , argv[1]) == 0){
    printf( "Test \"%s\" finished : SUCCES\n", argv[1]);
    res= test_game_set_piece_shape();
    }

    else if(strcmp("test_game_delete" , argv[1]) == 0){
    printf( "Test \"%s\" finished : SUCCES\n", argv[1]);
    res= test_game_delete();
    }
    else if(strcmp("test_game_equal" , argv[1]) == 0){
    printf("Test \"%s\" finished : SUCCES\n", argv[1]);
    res= test_game_equal();
    }
    else if(strcmp("test_game_copy" , argv[1]) == 0){
    printf( "Test \"%s\" finished : SUCCES\n", argv[1]);
    res= test_game_copy();
    }

    else{
        fprintf(stderr, "Error :test \"%s\" not found!\n",argv[1]);
        return EXIT_FAILURE;
    }

    if (res) {
        return EXIT_SUCCESS;
    } else {
        return EXIT_FAILURE;  
           }

 }
/*mon nouveau fichier */