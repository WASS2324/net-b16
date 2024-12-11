#ifndef __MODULE_H__
#define __MODULE_H__

#include <stdbool.h>

#include "game.h"
#include "game_aux.h"

struct game_s {
  direction **d;
  shape **s;
  bool wrapping ; 
  uint nb_rows;
  uint nb_cols;
};

#endif