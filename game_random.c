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
  game g = game_random(atoi(argv[1]), atoi(argv[2]), argv[3], atoi(argv[4]),
                       atoi(argv[5]));
  int shuffle = atoi(argv[6]);
  if (shuffle) {
    game_shuffle_orientation(g);
  }

  game_print(g);
  game_delete(g);

  return EXIT_SUCCESS;
}