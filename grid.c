#include "grid.h"
#include <stdio.h>
#include <stdlib.h>

void initialize_grid(GameState *state) {
    state->grid = (Cell **)malloc(state->rows * sizeof(Cell *));
    for (int r = 0; r < state->rows; r++) {
        state->grid[r] = (Cell *)malloc(state->cols * sizeof(Cell));
        for (int c = 0; c < state->cols; c++) {
            state->grid[r][c].type = CELL_EMPTY;
            state->grid[r][c].value = 0;
            state->grid[r][c].letter = '.';
        }
    }
}

void print_grid(const GameState *state) {
    printf("\n");
    // Column header indices
    printf("     ");
    for (int c = 0; c < state->cols; c++) {
        printf("%2d  ", c);
    }
    printf("\n");

    // Top border drawing
    printf("   ┌");
    for (int c = 0; c < state->cols; c++) {
        printf("───");
        if (c < state->cols - 1) printf("┬");
    }
    printf("┐\n");

    for (int r = 0; r < state->rows; r++) {
        // Row indices and left border drawing
        printf("%2d │", r);
        for (int c = 0; c < state->cols; c++) {
            Cell cell = state->grid[r][c];
            if (cell.type == CELL_EMPTY) {
                printf("\033[90m . \033[0m"); // Gray dot
            } else if (cell.type == CELL_CHAR) {
                // Colorize depending on character identity
                if (cell.letter == 'A' || cell.letter == 'B') {
                    printf("\033[1;36m %c \033[0m", cell.letter); // Bold Cyan
                } else if (cell.letter == 'X' || cell.letter == 'Y') {
                    printf("\033[1;35m %c \033[0m", cell.letter); // Bold Magenta
                } else {
                    printf("\033[1m %c \033[0m", cell.letter); // Default Bold
                }
            } else if (cell.type == CELL_NUMBER) {
                if (cell.value > 0) {
                    printf("\033[36m %d \033[0m", cell.value); // Cyan
                } else if (cell.value < 0) {
                    printf("\033[35m%d \033[0m", cell.value); // Magenta (no leading space because '-' takes room)
                } else {
                    printf("\033[1;33m 0 \033[0m"); // Bold Yellow for 0
                }
            }
            if (c < state->cols - 1) printf("│");
        }
        printf("│\n");

        // Intermediate horizontal borders drawing
        if (r < state->rows - 1) {
            printf("   ├");
            for (int c = 0; c < state->cols; c++) {
                printf("───");
                if (c < state->cols - 1) printf("┼");
            }
            printf("┤\n");
        }
    }

    // Bottom border drawing
    printf("   └");
    for (int c = 0; c < state->cols; c++) {
        printf("───");
        if (c < state->cols - 1) printf("┴");
    }
    printf("┘\n");
    printf("\n");
}

int is_valid_placement(const GameState *state, Tile tile, int start_row, int start_col, int player) {
    int first_tile = (player == 1) ? state->player1_first_tile : state->player2_first_tile;
    
    // If not the first turn, we must also ensure that at least one character from the tile is placed.
    // (This is guaranteed by the rule that letters must land on numbers, and every tile contains letters).
    
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            Cell tile_cell = tile.pattern[r][c];
            if (tile_cell.type == CELL_EMPTY) {
                continue;
            }

            int grid_row = start_row + r;
            int grid_col = start_col + c;
            int is_inside = (grid_row >= 0 && grid_row < state->rows && grid_col >= 0 && grid_col < state->cols);

            if (tile_cell.type == CELL_CHAR) {
                // Letter cells from tiles MUST be strictly within grid boundaries
                if (!is_inside) {
                    return 0;
                }

                Cell grid_cell = state->grid[grid_row][grid_col];

                if (first_tile) {
                    // For the player's first tile: free placement inside grid limits
                    // Avoid overwriting letters that are already placed (e.g. from the opponent in Duel mode)
                    if (grid_cell.type == CELL_CHAR) {
                        return 0;
                    }
                } else {
                    // For subsequent turns: letters must land strictly on numbered cells
                    if (grid_cell.type != CELL_NUMBER) {
                        return 0;
                    }
                    // In 2-Player (Duel) mode, letters cannot land on a blocked zero cell
                    if (state->mode == 2 && grid_cell.value == 0) {
                        return 0;
                    }
                }
            } else if (tile_cell.type == CELL_NUMBER) {
                // Number cells from tiles can overflow the grid boundaries (in which case, they are ignored)
                if (is_inside) {
                    Cell grid_cell = state->grid[grid_row][grid_col];
                    // A number from a tile cannot overlap a placed letter
                    if (grid_cell.type == CELL_CHAR) {
                        return 0;
                    }
                }
            }
        }
    }
    return 1;
}

int place_tile(GameState *state, Tile tile, int start_row, int start_col, int player) {
    if (!is_valid_placement(state, tile, start_row, start_col, player)) {
        return 0;
    }

    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            Cell tile_cell = tile.pattern[r][c];
            if (tile_cell.type == CELL_EMPTY) {
                continue;
            }

            int grid_row = start_row + r;
            int grid_col = start_col + c;
            int is_inside = (grid_row >= 0 && grid_row < state->rows && grid_col >= 0 && grid_col < state->cols);

            if (is_inside) {
                if (tile_cell.type == CELL_CHAR) {
                    // Letter replaces the board cell entirely
                    state->grid[grid_row][grid_col].type = CELL_CHAR;
                    state->grid[grid_row][grid_col].letter = tile_cell.letter;
                    state->grid[grid_row][grid_col].value = 0;
                } else if (tile_cell.type == CELL_NUMBER) {
                    // Numeric values add up
                    if (state->grid[grid_row][grid_col].type == CELL_EMPTY) {
                        state->grid[grid_row][grid_col].type = CELL_NUMBER;
                        state->grid[grid_row][grid_col].value = tile_cell.value;
                    } else if (state->grid[grid_row][grid_col].type == CELL_NUMBER) {
                        state->grid[grid_row][grid_col].value += tile_cell.value;
                    }
                }
            }
        }
    }

    // Mark the player's first tile placement as complete
    if (player == 1) {
        state->player1_first_tile = 0;
    } else {
        state->player2_first_tile = 0;
    }

    return 1;
}
