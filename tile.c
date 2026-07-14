#include "tile.h"
#include <stdio.h>
#include <stdlib.h>

Tile generate_tile(int difficulty, int player, int mode) {
    Tile tile;
    
    // Initialise toute la tuile à vide
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            tile.pattern[r][c].type = CELL_EMPTY;
            tile.pattern[r][c].value = 0;
            tile.pattern[r][c].letter = '.';
        }
    }

    int num_chars = (difficulty == 1) ? 1 : 2;
    int num_numbers = (difficulty == 1) ? (rand() % 3) + 1 : (rand() % 3) + 2;

    // 1. Détermination des caractères
    char chars[2] = {0};
    if (mode == 1) {
        // En mode 1 joueur, les caractères sont aléatoires et distincts
        chars[0] = 'A' + (rand() % 26);
        if (num_chars == 2) {
            do {
                chars[1] = 'A' + (rand() % 26);
            } while (chars[1] == chars[0]);
        }
    } else {
        // En mode 2 joueurs, ils sont fixes
        if (player == 1) {
            chars[0] = 'A';
            chars[1] = 'B';
        } else {
            chars[0] = 'X';
            chars[1] = 'Y';
        }
    }

    // Placer les caractères dans des positions aléatoires libres
    for (int i = 0; i < num_chars; i++) {
        int r, c;
        do {
            r = rand() % 3;
            c = rand() % 3;
        } while (tile.pattern[r][c].type != CELL_EMPTY);

        tile.pattern[r][c].type = CELL_CHAR;
        tile.pattern[r][c].letter = chars[i];
    }

    // Placer les numéros dans des positions aléatoires libres
    for (int i = 0; i < num_numbers; i++) {
        int r, c;
        do {
            r = rand() % 3;
            c = rand() % 3;
        } while (tile.pattern[r][c].type != CELL_EMPTY);

        tile.pattern[r][c].type = CELL_NUMBER;
        if (player == 1) {
            tile.pattern[r][c].value = (rand() % 3) + 1; // 1, 2 ou 3
        } else {
            tile.pattern[r][c].value = -((rand() % 3) + 1); // -1, -2 ou -3
        }
    }

    return tile;
}

void print_tiles(const GameState *state) {
    const Tile *tiles = (state->player_turn == 1) ? state->player1_tiles : state->player2_tiles;
    
    printf("\n   ");
    // Affichage des en-têtes de tuiles
    for (int i = 0; i < 5; i++) {
        printf("\033[1;33mTuile %d\033[0m          ", i + 1);
    }
    printf("\n");

    // Affichage ligne par ligne des 5 tuiles côte à côte
    for (int r = 0; r < 3; r++) {
        printf("   ");
        for (int i = 0; i < 5; i++) {
            for (int c = 0; c < 3; c++) {
                Cell cell = tiles[i].pattern[r][c];
                if (cell.type == CELL_EMPTY) {
                    printf("\033[90m . \033[0m"); // Gris
                } else if (cell.type == CELL_CHAR) {
                    if (state->player_turn == 1) {
                        printf("\033[1;36m %c \033[0m", cell.letter); // Cyan Gras
                    } else {
                        printf("\033[1;35m %c \033[0m", cell.letter); // Magenta Gras
                    }
                } else if (cell.type == CELL_NUMBER) {
                    if (cell.value > 0) {
                        printf("\033[36m %d \033[0m", cell.value); // Cyan
                    } else {
                        printf("\033[35m%d \033[0m", cell.value); // Magenta (pas d'espace avant car le signe '-' prend une place)
                    }
                }
            }
            printf("        "); // Espace entre les tuiles
        }
        printf("\n");
    }
    printf("\n");
}
