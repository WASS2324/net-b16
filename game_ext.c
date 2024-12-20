#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>


// Structure pour stocker un mouvement
typedef struct {
    uint row;
    uint col;
    direction old_dir;  // Direction avant le mouvement
    int nb_turns;      // Nombre de rotations effectuées
} move_t;

game game_new_ext(uint nb_rows, uint nb_cols, shape *shapes, direction *orientations, bool wrapping) {
    if (nb_rows == 0 || nb_cols == 0) {
        fprintf(stderr, "Erreur : Les dimensions doivent être supérieures à 0.\n");
        return NULL;
    }

    game g = (game)malloc(sizeof(struct game_s));
    if (g == NULL) {
        return NULL;
    }

    g->nb_rows = nb_rows;
    g->nb_cols = nb_cols;
    g->wrapping = wrapping;

    // Allocation des matrices
    g->d = (direction **)malloc(nb_rows * sizeof(direction *));
    g->s = (shape **)malloc(nb_rows * sizeof(shape *));
    if (g->d == NULL || g->s == NULL) {
        if (g->d) free(g->d);
        if (g->s) free(g->s);
        free(g);
        return NULL;
    }

    // Allocation et initialisation des lignes
    for (uint i = 0; i < nb_rows; i++) {
        g->d[i] = (direction *)malloc(nb_cols * sizeof(direction));
        g->s[i] = (shape *)malloc(nb_cols * sizeof(shape));
        if (g->d[i] == NULL || g->s[i] == NULL) {
            // Libération de la mémoire déjà allouée
            for (uint j = 0; j < i; j++) {
                free(g->d[j]);
                free(g->s[j]);
            }
            free(g->d);
            free(g->s);
            free(g);
            return NULL;
        }

        // Initialisation des valeurs
        for (uint j = 0; j < nb_cols; j++) {
            g->s[i][j] = shapes ? shapes[i * nb_cols + j] : EMPTY;
            g->d[i][j] = orientations ? orientations[i * nb_cols + j] : NORTH;
        }
    }

    // Initialisation des files pour undo/redo
    g->history = queue_new();
    g->redo_history = queue_new();
    if (!g->history || !g->redo_history) {
        game_delete(g);
        return NULL;
    }

    return g;
}

game game_new_empty_ext(uint nb_rows, uint nb_cols, bool wrapping) {
    return game_new_ext(nb_rows, nb_cols, NULL, NULL, wrapping);
}


uint game_nb_rows(cgame g) {
    return g -> nb_rows ;
}

uint game_nb_cols(cgame g) {
    
    return g -> nb_cols; 
}


bool game_is_wrapping(cgame g)
{
    if (g == NULL) {
        fprintf(stderr, "Error: NULL pointer passed to game.\n");
        return false; 
    }
    return g->wrapping;
}






bool game_get_adjacent_square(cgame g, uint i, uint j, direction d,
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
