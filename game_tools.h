/**
 * @file game_tools.h
 * @brief Game Tools.
 * @details See @ref index for further details.
 * @copyright University of Bordeaux. All rights reserved, 2024.
 *
 **/

#ifndef __GAME_TOOLS_H__
#define __GAME_TOOLS_H__
#include <stdbool.h>
#include <stdio.h>

#include "game.h"
#include "game_ext.h"

/**
 * @name Game Tools
 * @{
 */

/**
 * @brief Creates a game by loading its description from a text file.
 * @details See details in the file format description.
 * @param filename input file
 * @return the loaded game
 **/
game game_load(char* filename);

/**
 * @brief Saves a game in a text file.
 * @details See details the file format description.
 * @param g game to save
 * @param filename output file
 **/
void game_save(cgame g, char* filename);

/**
 * @}
 */

#endif  // __GAME_TOOLS_H__

// game_tools.h
#ifndef GAME_TOOLS_H
#define GAME_TOOLS_H

#include "game.h"

// Déclarations explicites des fonctions de traduction
char shape_to_char(shape s);
char direction_to_char(direction d);


#endif