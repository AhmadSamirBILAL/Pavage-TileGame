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
    // Indices de colonnes
    printf("     ");
    for (int c = 0; c < state->cols; c++) {
        printf("%2d  ", c);
    }
    printf("\n");

    // Bordure supérieure
    printf("   ┌");
    for (int c = 0; c < state->cols; c++) {
        printf("───");
        if (c < state->cols - 1) printf("┬");
    }
    printf("┐\n");

    for (int r = 0; r < state->rows; r++) {
        // Indice de ligne et bordure gauche
        printf("%2d │", r);
        for (int c = 0; c < state->cols; c++) {
            Cell cell = state->grid[r][c];
            if (cell.type == CELL_EMPTY) {
                printf("\033[90m . \033[0m"); // Point gris
            } else if (cell.type == CELL_CHAR) {
                // Coloration en fonction du caractère
                if (cell.letter == 'A' || cell.letter == 'B') {
                    printf("\033[1;36m %c \033[0m", cell.letter); // Cyan Gras
                } else if (cell.letter == 'X' || cell.letter == 'Y') {
                    printf("\033[1;35m %c \033[0m", cell.letter); // Magenta Gras
                } else {
                    printf("\033[1m %c \033[0m", cell.letter); // Par défaut Gras
                }
            } else if (cell.type == CELL_NUMBER) {
                if (cell.value > 0) {
                    printf("\033[36m %d \033[0m", cell.value); // Cyan
                } else if (cell.value < 0) {
                    printf("\033[35m%d \033[0m", cell.value); // Magenta (pas d'espace avant car le signe '-' occupe la place)
                } else {
                    printf("\033[1;33m 0 \033[0m"); // Jaune Gras pour la valeur 0
                }
            }
            if (c < state->cols - 1) printf("│");
        }
        printf("│\n");

        // Bordures intermédiaires
        if (r < state->rows - 1) {
            printf("   ├");
            for (int c = 0; c < state->cols; c++) {
                printf("───");
                if (c < state->cols - 1) printf("┼");
            }
            printf("┤\n");
        }
    }

    // Bordure inférieure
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
    
    // Si ce n'est pas le premier tour, on doit aussi s'assurer qu'au moins un caractère de la tuile est posé
    // (cela est garanti par le fait que tous les caractères doivent atterrir sur des cases numéros,
    // et que chaque tuile contient au moins un caractère).
    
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
                // Les caractères de la tuile DOIVENT se trouver dans les limites de la grille
                if (!is_inside) {
                    return 0;
                }

                Cell grid_cell = state->grid[grid_row][grid_col];

                if (first_tile) {
                    // Pour la première tuile de chaque joueur : placement libre (dans les limites)
                    // Mais on évite d'écraser un caractère déjà posé (par exemple de l'autre joueur en 2J)
                    if (grid_cell.type == CELL_CHAR) {
                        return 0;
                    }
                } else {
                    // Pour les suivantes : le caractère doit obligatoirement être posé sur un numéro
                    if (grid_cell.type != CELL_NUMBER) {
                        return 0;
                    }
                    // En mode 2 joueurs, interdiction de poser un caractère sur un 0
                    if (state->mode == 2 && grid_cell.value == 0) {
                        return 0;
                    }
                }
            } else if (tile_cell.type == CELL_NUMBER) {
                // Les numéros de la tuile peuvent déborder (dans ce cas, ils sont ignorés)
                if (is_inside) {
                    Cell grid_cell = state->grid[grid_row][grid_col];
                    // Un numéro de la tuile ne peut pas être superposé sur un caractère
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
                    // Le caractère remplace la cellule
                    state->grid[grid_row][grid_col].type = CELL_CHAR;
                    state->grid[grid_row][grid_col].letter = tile_cell.letter;
                    state->grid[grid_row][grid_col].value = 0;
                } else if (tile_cell.type == CELL_NUMBER) {
                    // Les chiffres s'additionnent entre eux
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

    // Le joueur a réussi à poser sa première tuile
    if (player == 1) {
        state->player1_first_tile = 0;
    } else {
        state->player2_first_tile = 0;
    }

    return 1;
}
