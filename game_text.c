#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_private.h"
#include "game_struct.h"
#include "game_tools.h"
#include "queue.h"
// Cette fonction que j'ai faites, a été utilisé pour vider le buffer d'entrée
// dans les parties du code où l'entrée de l'utilisateur est nécessaire.
void clear_input_buffer() {
  int c;
  while ((c = getchar()) != '\n' && c != EOF)
    ;
}

int main(int argc, char* argv[]) {
  srand(time(
      NULL));  // ici on génère une graine aléatoire pour la fonction rand()

  game g;
  if (argc > 1) {
    g = game_load(argv[1]);
  } else {
    g = game_default();
  }

  if (!g) {
    fprintf(stderr, "Erreur : Échec de l'initialisation du jeu.\n");
    return EXIT_FAILURE;
  }

  game_print(g);

  while (1) {              // Boucle infinie, sortie gérée explicitement
    char command;          // Stocke la commande de l'utilisateur
    int v2 = -1, v3 = -1;  // Coordonnées par défaut non valides

    printf(
        "Entrez un caractère : h (aide), q (quitter), c (horaire), a "
        "(anti-horaire), z (undo), y (redo), s (save) : ");
    if (scanf(" %c", &command) != 1) {
      fprintf(stderr, "Erreur de lecture de l'entrée.\n");
      break;
    }

    // Si notre utilisateur veut sauvegarder le jeu,
    // on lui demande le nom du fichier de sauvegarde
    // et on sauvegarde le jeu dans ce fichier
    else if (command == 's') {
      printf("Veuillez entrer le nom du fichier de sauvegarde : ");
      char filename[100];
      if (scanf("%s", filename) != 1) {
        fprintf(stderr, "Erreur de lecture du nom de fichier.\n");
        exit(1);
      }
      game_save(g, filename);
      printf("Jeu sauvegardé dans %s.\n", filename);

    } else if (command == 'z') {
      game_undo(g);
      printf("Undo effectué :\n");
      game_print(g);
    } else if (command == 'y') {
      game_redo(g);
      printf("Redo effectué :\n");
      game_print(g);
    } else if (command == 'c' || command == 'a') {
      printf("Veuillez entrer les coordonnées (i j) : ");
      if (scanf("%d %d", &v2, &v3) != 2 || v2 < 0 || v2 >= game_nb_rows(g) ||
          v3 < 0 || v3 >= game_nb_cols(g)) {
        printf("Coordonnées invalides, réessayez.\n");
        clear_input_buffer();  // utilisation de la fonction pour vider le
                               // buffer "Expliqué en haut !"
        continue;
      }
      game_play_move(g, v2, v3, (command == 'c') ? 1 : -1);
      printf("Rotation effectuée :\n");
      game_print(g);
      if (game_won(g)) {  // Vérification de la victoire après chaque mouvement
                          // valide
        printf("Félicitations, vous avez gagné !\n");
        break;  // Sortir de la boucle principale
      }
    } else if (command == 'q') {
      printf("Au revoir !\n");
      game_delete(g);
      return EXIT_SUCCESS;
    } else if (command == 'h') {
      printf("Commandes disponibles :\n");
      printf("h : Aide\n");
      printf("q : Quitter\n");
      printf("c : Rotation horaire\n");
      printf("a : Rotation anti-horaire\n");
      printf("z : Annuler le dernier mouvement (undo)\n");
      printf("y : Refaire le dernier mouvement annulé (redo)\n");
      printf("r : Générer un nouveau jeu aléatoire\n");
    } else {
      printf("Caractère invalide ! Réessayez.\n");
    }
  }

  game_delete(g);
  return EXIT_SUCCESS;
}