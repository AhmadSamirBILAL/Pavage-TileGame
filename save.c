#include "save.h"
#include "grid.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * @brief Parses a string token representing a single cell and populates the Cell structure.
 */
static void parse_cell(const char *token, Cell *cell) {
    if (token == NULL || token[0] == '\0' || (token[0] == '.' && token[1] == '\0')) {
        cell->type = CELL_EMPTY;
        cell->value = 0;
        cell->letter = '.';
    } else if ((token[0] >= 'A' && token[0] <= 'Z') || (token[0] >= 'a' && token[0] <= 'z')) {
        cell->type = CELL_CHAR;
        cell->letter = token[0];
        cell->value = 0;
    } else {
        cell->type = CELL_NUMBER;
        cell->value = atoi(token);
        cell->letter = '.';
    }
}

int save_game(const GameState *state, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        return 0;
    }

    // 1. Write metadata headers on the first line
    fprintf(file, "%d,%d,%d,%d,%d,%d,%d,%d,%d,%d\n",
            state->rows, state->cols, state->turn, state->mode, state->difficulty, state->player_turn,
            state->player1_first_tile, state->player2_first_tile, state->player1_abandoned, state->player2_abandoned);

    // 2. Write board grid cells row by row
    for (int r = 0; r < state->rows; r++) {
        for (int c = 0; c < state->cols; c++) {
            Cell cell = state->grid[r][c];
            if (cell.type == CELL_EMPTY) {
                fprintf(file, ".");
            } else if (cell.type == CELL_CHAR) {
                fprintf(file, "%c", cell.letter);
            } else if (cell.type == CELL_NUMBER) {
                fprintf(file, "%d", cell.value);
            }
            if (c < state->cols - 1) {
                fprintf(file, ",");
            }
        }
        fprintf(file, "\n");
    }

    // 3. Write Player 1's 5 active tiles (one line per tile, flattened 3x3)
    for (int i = 0; i < 5; i++) {
        for (int r = 0; r < 3; r++) {
            for (int c = 0; c < 3; c++) {
                Cell cell = state->player1_tiles[i].pattern[r][c];
                if (cell.type == CELL_EMPTY) {
                    fprintf(file, ".");
                } else if (cell.type == CELL_CHAR) {
                    fprintf(file, "%c", cell.letter);
                } else if (cell.type == CELL_NUMBER) {
                    fprintf(file, "%d", cell.value);
                }
                if (r * 3 + c < 8) {
                    fprintf(file, ",");
                }
            }
        }
        fprintf(file, "\n");
    }

    // 4. Write Player 2's 5 active tiles (one line per tile, flattened 3x3)
    for (int i = 0; i < 5; i++) {
        for (int r = 0; r < 3; r++) {
            for (int c = 0; c < 3; c++) {
                Cell cell = state->player2_tiles[i].pattern[r][c];
                if (cell.type == CELL_EMPTY) {
                    fprintf(file, ".");
                } else if (cell.type == CELL_CHAR) {
                    fprintf(file, "%c", cell.letter);
                } else if (cell.type == CELL_NUMBER) {
                    fprintf(file, "%d", cell.value);
                }
                if (r * 3 + c < 8) {
                    fprintf(file, ",");
                }
            }
        }
        fprintf(file, "\n");
    }

    fclose(file);
    return 1;
}

int load_game(GameState *state, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        return 0;
    }

    char line[1024];

    // 1. Read metadata headers from the first line
    if (!fgets(line, sizeof(line), file)) {
        fclose(file);
        return 0;
    }
    if (sscanf(line, "%d,%d,%d,%d,%d,%d,%d,%d,%d,%d",
               &state->rows, &state->cols, &state->turn, &state->mode, &state->difficulty, &state->player_turn,
               &state->player1_first_tile, &state->player2_first_tile, &state->player1_abandoned, &state->player2_abandoned) != 10) {
        fclose(file);
        return 0;
    }

    // Allocate memory and initialize the board grid
    initialize_grid(state);

    // 2. Read board grid cells
    for (int r = 0; r < state->rows; r++) {
        if (!fgets(line, sizeof(line), file)) {
            free_grid(state);
            fclose(file);
            return 0;
        }

        int c = 0;
        char *token = strtok(line, ",\n\r");
        while (token && c < state->cols) {
            parse_cell(token, &state->grid[r][c]);
            c++;
            token = strtok(NULL, ",\n\r");
        }
    }

    // 3. Read Player 1's active tiles
    for (int i = 0; i < 5; i++) {
        if (!fgets(line, sizeof(line), file)) {
            free_grid(state);
            fclose(file);
            return 0;
        }

        int cell_idx = 0;
        char *token = strtok(line, ",\n\r");
        while (token && cell_idx < 9) {
            int tr = cell_idx / 3;
            int tc = cell_idx % 3;
            parse_cell(token, &state->player1_tiles[i].pattern[tr][tc]);
            cell_idx++;
            token = strtok(NULL, ",\n\r");
        }
    }

    // 4. Read Player 2's active tiles
    for (int i = 0; i < 5; i++) {
        if (!fgets(line, sizeof(line), file)) {
            free_grid(state);
            fclose(file);
            return 0;
        }

        int cell_idx = 0;
        char *token = strtok(line, ",\n\r");
        while (token && cell_idx < 9) {
            int tr = cell_idx / 3;
            int tc = cell_idx % 3;
            parse_cell(token, &state->player2_tiles[i].pattern[tr][tc]);
            cell_idx++;
            token = strtok(NULL, ",\n\r");
        }
    }

    fclose(file);
    return 1;
}

void free_grid(GameState *state) {
    if (state->grid) {
        for (int r = 0; r < state->rows; r++) {
            free(state->grid[r]);
        }
        free(state->grid);
        state->grid = NULL;
    }
}
