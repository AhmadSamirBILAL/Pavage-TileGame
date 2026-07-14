#ifndef GRID_H
#define GRID_H

#include "types.h"

/**
 * @brief Dynamically allocates and initializes the board grid structure.
 * 
 * Allocates memory for a 2D array of cells of size rows x cols
 * and initializes all cell values to CELL_EMPTY.
 * 
 * @param state Pointer to the GameState structure
 */
void initialize_grid(GameState *state);

/**
 * @brief Prints the game board grid in console output (retained for backward debug/terminal fallback).
 * 
 * The display includes:
 * - A border drawn with Unicode box-drawing characters (e.g. ┌ ─ ┐ │ └ ┘)
 * - Row and column index headers for navigation assistance
 * - ANSI colors (Cyan for Player 1/positive values, Magenta for Player 2/negative values,
 *   Yellow for 0, Gray for empty).
 * 
 * @param state Pointer to the GameState structure
 */
void print_grid(const GameState *state);

/**
 * @brief Checks if placing a tile with its top-left corner at (start_row, start_col) is legal.
 * 
 * @param state Pointer to the game state
 * @param tile The tile block to project
 * @param start_row Bounding top-left row coordinate on grid
 * @param start_col Bounding top-left column coordinate on grid
 * @param player Player turn index making the placement (1 or 2)
 * @return int 1 if placement is legal, 0 otherwise
 */
int is_valid_placement(const GameState *state, Tile tile, int start_row, int start_col, int player);

/**
 * @brief Places a tile on the board grid if the placement conforms to all constraints.
 * 
 * If valid:
 * - Letters from the tile overwrite numbers on the grid.
 * - Numbers from the tile add up to numbers on the grid.
 * - Out-of-bounds cells of the tile are ignored.
 * - The player's first tile flag is disabled.
 * 
 * @param state Pointer to the game state
 * @param tile The tile block to place
 * @param start_row Bounding top-left row coordinate on grid
 * @param start_col Bounding top-left column coordinate on grid
 * @param player Player turn index making the placement (1 or 2)
 * @return int 1 if placed successfully, 0 if placement was illegal
 */
int place_tile(GameState *state, Tile tile, int start_row, int start_col, int player);

#endif // GRID_H
