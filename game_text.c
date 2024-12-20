#include <stdio.h>
#include <stdlib.h>
#include "game.h" // Ensure the header contains declarations for all required functions.
#include"game_ext.h"
#include "game_struct.h"
int main(void) {
    game g = game_default();
    if (!g) {
        fprintf(stderr, "Error: Failed to initialize the game.\n");
        return EXIT_FAILURE;
    }

    game_print(g);

    while (!game_won(g)) {
        char v = '\0';
        printf(
            "Entrez un caractère : h (aide), r (recommencer), q (quitter), c "
            "(horaire), a (anti-horaire), z (undo), y (redo) : ");
        scanf(" %c", &v);
        while (getchar() != '\n'); // Clear input buffer

        if (v == 'z') {
            game_undo(g); // Updated to handle void return type
            printf("Undo effectué :\n");
            game_print(g);
        } else if (v == 'y') {
            game_redo(g); // Updated to handle void return type
            printf("Redo effectué :\n");
            game_print(g);
        } else if (v == 'c' || v == 'a') {
            int v2 = -1, v3 = -1;
            printf("Veuillez entrer les coordonnées (i j) : ");
            if (scanf("%d %d", &v2, &v3) != 2 || v2 < 0 || v2 >= game_nb_rows(g) || v3 < 0 || v3 >= game_nb_cols(g)) {
                printf("Coordonnées invalides, réessayez.\n");
                continue;
            }
            game_play_move(g, v2, v3, (v == 'c') ? 1 : -1);
            printf("Rotation effectuée :\n");
            game_print(g);
        } else if (v == 'q') {
            printf("Au revoir !\n");
            game_delete(g);
            return EXIT_SUCCESS;
        } else {
            printf("Caractère invalide ! Réessayez.\n");
        }
    }

    printf("Félicitations, vous avez gagné !\n");
    game_delete(g);
    return EXIT_SUCCESS;
}
