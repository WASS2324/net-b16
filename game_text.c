#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h> // Pour strcmp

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

    while (1) { // Boucle infinie, sortie gérée explicitement
        char command[100]; // Tampon pour la commande
        char coords[100];  // Tampon pour les coordonnées
        printf("Entrez un caractère : h (aide), q (quitter), c (horaire), a (anti-horaire), z (undo), y (redo) : ");

        if (fgets(command, sizeof(command), stdin) == NULL) {
            fprintf(stderr, "Erreur de lecture de l'entrée.\n");
            break;
        }

        // Retirer le caractère de nouvelle ligne
        command[strcspn(command, "\n")] = 0;

        if (strcmp(command, "z") == 0) {
            game_undo(g);
            printf("Undo effectué :\n");
            game_print(g);
        } else if (strcmp(command, "y") == 0) {
            game_redo(g);
            printf("Redo effectué :\n");
            game_print(g);
        } else if (strcmp(command, "c") == 0 || strcmp(command, "a") == 0) {
            int v2 = -1, v3 = -1;
            printf("Veuillez entrer les coordonnées (i j) : ");

            if (fgets(coords, sizeof(coords), stdin) == NULL) {
                fprintf(stderr, "Erreur de lecture de l'entrée.\n");
                break;
            }
            coords[strcspn(coords, "\n")] = 0;

            if (sscanf(coords, "%d %d", &v2, &v3) != 2 || v2 < 0 || v2 >= game_nb_rows(g) || v3 < 0 || v3 >= game_nb_cols(g)) {
                printf("Coordonnées invalides, réessayez.\n");
                continue;
            }

            game_play_move(g, v2, v3, (strcmp(command, "c") == 0) ? 1 : -1);
            printf("Rotation effectuée :\n");
            game_print(g);

            if (game_won(g)) { // Vérification de la victoire après chaque mouvement valide
                printf("Félicitations, vous avez gagné !\n");
                break; // Sortir de la boucle principale
            }

        } else if (strcmp(command, "q") == 0) {
            printf("Au revoir !\n");
            game_delete(g);
            return EXIT_SUCCESS;
        } else if (strcmp(command, "") != 0){ // Ignorer les lignes vides
            printf("Caractère invalide ! Réessayez.\n");
        }
    }

    game_delete(g);
    return EXIT_SUCCESS;
}
