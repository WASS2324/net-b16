#include <stdio.h>
#include <stdlib.h>
#include <ctype.h> // Inclure pour isdigit

#include "game.h"
#include "game_ext.h"
#include "game_struct.h"

int main(void) {
    game g = game_default();
    if (!g) {
        fprintf(stderr, "Erreur : Échec de l'initialisation du jeu.\n");
        return EXIT_FAILURE;
    }

    game_print(g);

    while (!game_won(g)) {
        char v[100]; // Utiliser un tampon pour lire toute la ligne
        printf("Entrez un caractère : h (aide), q (quitter), c (horaire), a (anti-horaire), z (undo), y (redo) : ");

        if (fgets(v, sizeof(v), stdin) == NULL) {
            fprintf(stderr, "Erreur de lecture de l'entrée.\n");
            break; // Sortir de la boucle en cas d'erreur de lecture
        }

        if (v[0] == 'z') {
            game_undo(g);
            printf("Undo effectué :\n");
            game_print(g);
        } else if (v[0] == 'y') {
            game_redo(g);
            printf("Redo effectué :\n");
            game_print(g);
        } else if (v[0] == 'c' || v[0] == 'a') {
            int v2 = -1, v3 = -1;
            printf("Veuillez entrer les coordonnées (i j) : ");

            if (fgets(v, sizeof(v), stdin) == NULL) {
                fprintf(stderr, "Erreur de lecture de l'entrée.\n");
                break;
            }

            if (sscanf(v, "%d %d", &v2, &v3) != 2 || v2 < 0 || v2 >= game_nb_rows(g) || v3 < 0 || v3 >= game_nb_cols(g)) {
                printf("Coordonnées invalides, réessayez.\n");
                continue; // Important : continuer à l'itération suivante de la boucle
            }

            game_play_move(g, v2, v3, (v[0] == 'c') ? 1 : -1);
            printf("Rotation effectuée :\n");
            game_print(g);
        } else if (v[0] == 'q') {
            printf("Au revoir !\n");
            game_delete(g);
            return EXIT_SUCCESS;
        } else if (v[0] != '\n'){ // Ignorer les lignes vides (juste appuyer sur Entrée)
          printf("Caractère invalide ! Réessayez.\n");
        }
    }

    printf("Félicitations, vous avez gagné !\n");
    game_delete(g);
    return EXIT_SUCCESS;
}