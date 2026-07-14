#ifndef TYPES_H
#define TYPES_H

/**
 * @brief Represents the type of a cell on the board or within a tile pattern.
 */
typedef enum {
    CELL_EMPTY,   ///< Empty cell (represented by '.')
    CELL_NUMBER,  ///< Numbered cell (positive, negative, or zero)
    CELL_CHAR     ///< Letter cell (contains alphabetical characters)
} CellType;

/**
 * @brief Structure representing a single grid/tile cell.
 */
typedef struct {
    CellType type;
    int value;    ///< Numeric value if type == CELL_NUMBER
    char letter;  ///< Alphabetical character if type == CELL_CHAR
} Cell;

/**
 * @brief Structure representing a 3x3 tile block.
 */
typedef struct {
    Cell pattern[3][3];
} Tile;

/**
 * @brief Structure representing the complete state of the game.
 */
typedef struct {
    Cell **grid;              ///< Dynamic 2D array representing the game board grid
    int rows;                 ///< Bounding height (number of rows) of the grid
    int cols;                 ///< Bounding width (number of columns) of the grid
    Tile player1_tiles[5];    ///< The 5 active tiles currently available to Player 1
    Tile player2_tiles[5];    ///< The 5 active tiles currently available to Player 2
    int turn;                 ///< Full game round count
    int mode;                 ///< Game mode: 1 for Solo (1 Player), 2 for Duel (2 Players)
    int difficulty;           ///< Difficulty: 1 for Easy, 2 for Difficult
    int player_turn;          ///< Active player turn indicator (1 or 2)
    int score1;               ///< Total tiles placed (Solo mode) or P1 letter cell count (Duel mode)
    int score2;               ///< Player 2 letter cell count (Duel mode)
    int player1_first_tile;   ///< Boolean flag (1/0) indicating if P1 has not placed a tile yet
    int player2_first_tile;   ///< Boolean flag (1/0) indicating if P2 has not placed a tile yet
    int player1_abandoned;    ///< Boolean flag (1/0) indicating if P1 forfeited the game
    int player2_abandoned;    ///< Boolean flag (1/0) indicating if P2 forfeited the game
} GameState;

#endif // TYPES_H
