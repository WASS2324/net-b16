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

int main(int argc, char *argv[]) {
  if (argc < 7) {
    printf("Nombre d'arguments insuffisant\n");
    return EXIT_FAILURE;
  }
  if (atoi(argv[1]) > 9 || atoi(argv[2]) > 9) {
    printf("Les colonnes et les lignes doivent être inférieurs à 10\n");
    return EXIT_FAILURE;
  }
  // ici on recup un fichier si il est introduit comme argument sinon NULL
  char *fichier = (argc > 7) ? argv[7] : NULL;

  srand(time(NULL));  // Initialisation de rand avec le temps actuel pour avoir
                      // des valeurs aléatoires

  game g = game_random(atoi(argv[1]), atoi(argv[2]), atoi(argv[3]) != 0,
                       atoi(argv[4]), atoi(argv[5]));
  if (!g) {
    printf("Erreur lors de la création du jeu\n");
    return EXIT_FAILURE;  // ici on vérifie simplement que notre jau a bien été
                          // crée " Comme on le fait avec les matrices en
                          // Langage C"
  }
  bool shuffle = (atoi(argv[6]) != 0);
  // On verifie la taille des col + row qui doivent etre inférieur à 10

  if (shuffle) {  // ici on shuffle notre jeu si l'argument est introduit
    game_shuffle_orientation(g);
  }

  game_print(g);
  if (fichier) {
    game_save(g, fichier);  // ici on sauvegarde notre jeu dans un fichier si
                            // l'argument est introduit
    printf("Jeu sauvegardé dans %s\n", fichier);
  }
  game_delete(g);

  return EXIT_SUCCESS;
}