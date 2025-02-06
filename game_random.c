#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>  // Pour strcmp
#include "game.h"
#include "game_ext.h"
#include "game_struct.h"
#include "game_private.h"
#include "game_tools.h"
#include "queue.h"
#include "game_aux.h"
#include <time.h>

int main(int argc, char *argv[]) {
  if (argc < 7) {
    printf("erreur, manque d'arguments");
    return EXIT_FAILURE;
  }
  game g = game_random(atoi(argv[1]), atoi(argv[2]), argv[3], atoi(argv[4]),
                       atoi(argv[5]));


 // printf("%s",argv[7]);                     
  /*                     
  if (argc == 8) {
    //char filename[256];
    //memcpy(filename, argv[7], strlen(argv[7]) + 1);
    if (scanf(" %255s", argv[7]) == 1) {
      game_save(g, argv[7]);
      printf("Game saved to %s\n", argv[7]);
    } else {
      printf("Error: No filename provided.\n");
    }
  }
  */
  game_print(g);

  return EXIT_SUCCESS;
}