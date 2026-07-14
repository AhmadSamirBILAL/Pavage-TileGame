#ifndef GAME_H
#define GAME_H

#include "types.h"

// Screen states for the GUI application
typedef enum {
    SCREEN_MENU,       // Main Title Menu
    SCREEN_SETUP,      // Custom game configuration (mode, difficulty, grid size)
    SCREEN_GAMEPLAY,   // Active game board and player tiles
    SCREEN_RULES,      // Graphical tutorial/rules screen
    SCREEN_GAMEOVER,   // Match results and scores
    SCREEN_LOAD_SLOT,  // Load game slot selection (Slot 1, Slot 2, Slot 3)
    SCREEN_SAVE_SLOT   // Save game slot selection (Slot 1, Slot 2, Slot 3)
} ScreenState;

/**
 * @brief Main application state structure for the graphical C game.
 */
typedef struct {
    GameState state;                ///< Logical game board state
    ScreenState screen;             ///< Currently active screen state
    int selected_tile_idx;          ///< Index of selected active tile (0-4) or -1
    int align_char_r;               ///< Row coordinate (0-2) of the tile's character selected to align
    int align_char_c;               ///< Column coordinate (0-2) of the tile's character selected to align

    // Temporary configuration variables
    int setup_mode;                 ///< 1 (Solo) or 2 (Duel)
    int setup_difficulty;           ///< 1 (Easy) or 2 (Difficult)
    int setup_rows;                 ///< Chosen grid rows
    int setup_cols;                 ///< Chosen grid columns

    // Status notification system
    char status_message[64];        ///< Notification message text
    unsigned int status_message_timer; ///< Time (ms) when notification disappears
    
    int running;                    ///< Game loop control variable (1=running, 0=exit)
} AppState;

/**
 * @brief Main entry point to initialize SDL2, create the window/renderer, and run the event loop.
 * 
 * @return int 0 if success, 1 if initialization failed
 */
int run_game_gui();

/**
 * @brief Checks if a player has any valid placements left on the board.
 */
int player_has_valid_moves(const GameState *state, int player);

/**
 * @brief Checks if the game is over.
 */
int check_game_over(const GameState *state);

#endif // GAME_H
