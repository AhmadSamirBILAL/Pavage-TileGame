#ifndef SAVE_H
#define SAVE_H

#include "types.h"

/**
 * @brief Saves the current game state to a CSV file.
 * 
 * Writes the grid size, current scores, turn counts, active player ID,
 * full board grid cells, and active player tiles to a file.
 * 
 * @param state Pointer to the GameState structure
 * @param filename Save file target name/path (e.g. "savegame.csv")
 * @return int 1 if save succeeded, 0 otherwise
 */
int save_game(const GameState *state, const char *filename);

/**
 * @brief Loads a saved game state from a CSV file.
 * 
 * Rebuilds the board grid by dynamically allocating memory,
 * and recovers all game progress data.
 * 
 * @param state Pointer to the GameState structure to populate
 * @param filename Source save file name/path
 * @return int 1 if load succeeded, 0 if file not found or malformed
 */
int load_game(GameState *state, const char *filename);

/**
 * @brief Deallocates memory dynamically allocated for the board grid.
 * 
 * @param state Pointer to the GameState structure
 */
void free_grid(GameState *state);

#endif // SAVE_H
