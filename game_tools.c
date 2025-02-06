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
#include "game_tools.h"

char shape_to_char(shape s) {
    switch(s) {
        case SEGMENT :
         return 'S'; 
         
        case CROSS :
          return 'X'  ;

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

// Convertit une orientation (direction) en caractère
char direction_to_char(direction d) {
    switch(d) {
        case NORTH: return 'N';  // Nord → 'N'
        case EAST:  return 'E';  // Est → 'E'
        case SOUTH: return 'S';  // Sud → 'S'
        case WEST:  return 'W';  // Ouest → 'W'
        default:
            fprintf(stderr, "Erreur : Orientation inconnue (%d)\n", d);
            exit(EXIT_FAILURE);
    }
}

shape translate_char_to_shape(char a) {
    switch (a) {
        case 'C': return CORNER;
        case 'T': return TEE;
        case 'E': return EMPTY;
        case 'N': return ENDPOINT;
        case 'S': return SEGMENT;
        case 'X': return CROSS;
        default:
            fprintf(stderr, "Erreur : Forme inconnue '%c'\n", a);
            exit(EXIT_FAILURE);
    }
}

// Correction 2: Type de retour corrigé (direction au lieu de shape)
direction translate_char_to_direction(char a) {
    switch (a) {
        case 'N': return NORTH;
        case 'S': return SOUTH;
        case 'E': return EAST;
        case 'W': return WEST;
        default:
            fprintf(stderr, "Erreur : Orientation inconnue '%c'\n", a);
            exit(EXIT_FAILURE);
    }
}

//------------------------------------------------------------------
// game_load corrigé
//------------------------------------------------------------------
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

    // Correction 3: Appel des fonctions renommées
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

    // Écrire les métadonnées (lignes, colonnes, wrapping)
    fprintf(file, "%u %u %u\n", 
            game_nb_rows(g), 
            game_nb_cols(g), 
            game_is_wrapping(g) ? 1 : 0); // Convertir bool → 0/1

    // Écrire la grille caractère par caractère
    for (uint i = 0; i < game_nb_rows(g); i++) {
        for (uint j = 0; j < game_nb_cols(g); j++) {
            // Récupérer la forme et l'orientation
            shape s = game_get_piece_shape(g, i, j);
            direction d = game_get_piece_orientation(g, i, j);

            // Écrire la paire de caractères (ex: "CW", "TN")
            fprintf(file, "%c%c", shape_to_char(s), direction_to_char(d));
            
            // Ajouter un espace sauf après la dernière colonne
            if (j < game_nb_cols(g) - 1) {
                fprintf(file, " ");
            }
        }
        fprintf(file, "\n"); // Nouvelle ligne après chaque ligne
    }

    fclose(file);
}

// Convertit une forme (shape) en caractère
