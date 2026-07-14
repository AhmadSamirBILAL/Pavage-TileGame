#ifndef TILE_H
#define TILE_H

#include "types.h"

/**
 * @brief Generates a random 3x3 tile block based on game settings and player ID.
 * 
 * Easy Mode: 1 letter, between 1 and 3 numbers.
 * Difficult Mode: 2 letters, between 2 and 4 numbers.
 * 
 * For Player 1 (or Solo mode):
 * - Numbers are positive (+1 to +3).
 * - In Solo mode (mode == 1), characters are random alphabetical letters.
 * - In Duel mode (mode == 2), characters are 'A' (and also 'B' in difficult mode).
 * 
 * For Player 2 (Duel mode):
 * - Numbers are negative (-1 to -3).
 * - Characters are 'X' (and also 'Y' in difficult mode).
 * 
 * @param difficulty 1 for Easy, 2 for Difficult
 * @param player 1 for Player 1, 2 for Player 2
 * @param mode 1 for Solo (1P), 2 for Duel (2P)
 * @return Tile The generated tile structure
 */
Tile generate_tile(int difficulty, int player, int mode);

/**
 * @brief Prints the 5 active player tiles side-by-side in console format (debug fallback).
 * 
 * Features ANSI colors matching player color themes (Cyan for P1, Magenta for P2).
 * 
 * @param state Pointer to the GameState structure
 */
void print_tiles(const GameState *state);

#endif // TILE_H
