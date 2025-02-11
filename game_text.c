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
int main(int argc, char *argv[]) {
  game g;
  if (argc > 1) {
    g = game_load(argv[1]);
  }
  if (argc == 1) {
    g = game_default();
  }

  while (!game_won(g)) {
    game_print(g);
    char c;
    printf("? [h for help]\n");
    scanf(" %c", &c);
    if (c == 'h') {
      printf("action: help\n");
      printf("press 'c <i> <j> to rotate piece clockwise in square (i,j)\n");
      printf(
          "press 'a <i> <j> to rotate piece anti-clockwise in square (i,j)\n");
      printf("press 'r' to shuffle game\n");
      printf("press 'q' to quit\n");
    }
    if (c == 'r') {
      printf("action: shuffle\n");
      game_shuffle_orientation(g);
    }
    if (c == 'q') {
      printf("action: restart\n");
      game_delete(g);
      printf("SHAME\n");
      return EXIT_SUCCESS;
    }
    if (c == 'c' || c == 'a') {
      int x, y;
      scanf(" %d %d", &x, &y);
      if (c == 'c') {
        game_play_move(g, x, y, 1);
        printf("action: play move 'c' into square (%d,%d)\n", x, y);
      } else {
        game_play_move(g, x, y, -1);
        printf("action: play move 'a' into square (%d,%d)\n", x, y);
      }
    }
    if (c == 's') {
      char filename[256];
      if (scanf(" %255s", filename) == 1) {
        game_save(g, filename);
        printf("Game saved to %s\n", filename);
      } else {
        printf("Error: No filename provided.\n");
      }
    }
  }
  game_print(g);
  printf("CONGRATULATIONS\n");
  game_delete(g);
  return EXIT_SUCCESS;
}