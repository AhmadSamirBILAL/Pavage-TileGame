#include "tile.h"
#include <stdio.h>
#include <stdlib.h>

Tile generate_tile(int difficulty, int player, int mode) {
    Tile tile;
    
    // Initialize the entire tile block to empty cells
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            tile.pattern[r][c].type = CELL_EMPTY;
            tile.pattern[r][c].value = 0;
            tile.pattern[r][c].letter = '.';
        }
    }

    int num_chars = (difficulty == 1) ? 1 : 2;
    int num_numbers = (difficulty == 1) ? (rand() % 3) + 1 : (rand() % 3) + 2;

    // 1. Determine characters to place in the tile
    char chars[2] = {0};
    if (mode == 1) {
        // In Solo (1 Player) mode, characters are randomly chosen distinct letters
        chars[0] = 'A' + (rand() % 26);
        if (num_chars == 2) {
            do {
                chars[1] = 'A' + (rand() % 26);
            } while (chars[1] == chars[0]);
        }
    } else {
        // In Duel (2 Player) mode, characters are fixed character sets
        if (player == 1) {
            chars[0] = 'A';
            chars[1] = 'B';
        } else {
            chars[0] = 'X';
            chars[1] = 'Y';
        }
    }

    // Place character letters in random empty tile cells
    for (int i = 0; i < num_chars; i++) {
        int r, c;
        do {
            r = rand() % 3;
            c = rand() % 3;
        } while (tile.pattern[r][c].type != CELL_EMPTY);

        tile.pattern[r][c].type = CELL_CHAR;
        tile.pattern[r][c].letter = chars[i];
    }

    // Place numeric values in random empty tile cells
    for (int i = 0; i < num_numbers; i++) {
        int r, c;
        do {
            r = rand() % 3;
            c = rand() % 3;
        } while (tile.pattern[r][c].type != CELL_EMPTY);

        tile.pattern[r][c].type = CELL_NUMBER;
        if (player == 1) {
            tile.pattern[r][c].value = (rand() % 3) + 1; // 1, 2, or 3
        } else {
            tile.pattern[r][c].value = -((rand() % 3) + 1); // -1, -2, or -3
        }
    }

    return tile;
}

void print_tiles(const GameState *state) {
    const Tile *tiles = (state->player_turn == 1) ? state->player1_tiles : state->player2_tiles;
    
    printf("\n   ");
    // Print tile header titles
    for (int i = 0; i < 5; i++) {
        printf("\033[1;33mTile %d\033[0m          ", i + 1);
    }
    printf("\n");

    // Print cell patterns row by row, side-by-side
    for (int r = 0; r < 3; r++) {
        printf("   ");
        for (int i = 0; i < 5; i++) {
            for (int c = 0; c < 3; c++) {
                Cell cell = tiles[i].pattern[r][c];
                if (cell.type == CELL_EMPTY) {
                    printf("\033[90m . \033[0m"); // Gray dot
                } else if (cell.type == CELL_CHAR) {
                    if (state->player_turn == 1) {
                        printf("\033[1;36m %c \033[0m", cell.letter); // Bold Cyan
                    } else {
                        printf("\033[1;35m %c \033[0m", cell.letter); // Bold Magenta
                    }
                } else if (cell.type == CELL_NUMBER) {
                    if (cell.value > 0) {
                        printf("\033[36m %d \033[0m", cell.value); // Cyan
                    } else {
                        printf("\033[35m%d \033[0m", cell.value); // Magenta (no leading space because of negative sign)
                    }
                }
            }
            printf("        "); // Margin spacing between tiles
        }
        printf("\n");
    }
    printf("\n");
}
