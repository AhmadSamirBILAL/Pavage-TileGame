#ifndef GUI_H
#define GUI_H

#include <SDL2/SDL.h>
#include "types.h"

// Color palette constants
extern const SDL_Color COLOR_BG;
extern const SDL_Color COLOR_PANEL_BG;
extern const SDL_Color COLOR_CELL_EMPTY;
extern const SDL_Color COLOR_BORDER;
extern const SDL_Color COLOR_P1;
extern const SDL_Color COLOR_P2;
extern const SDL_Color COLOR_ZERO;
extern const SDL_Color COLOR_TEXT;
extern const SDL_Color COLOR_TEXT_MUTED;
extern const SDL_Color COLOR_HIGHLIGHT;
extern const SDL_Color COLOR_VALID;
extern const SDL_Color COLOR_INVALID;

/**
 * @brief Structure representing a clickable UI button.
 */
typedef struct {
    int x, y, w, h;
    const char *label;
    SDL_Color bg_color;
    SDL_Color hover_color;
    SDL_Color text_color;
    int is_hovered;
} Button;

/**
 * @brief Draws a single character using the custom 5x7 matrix font.
 */
void draw_char(SDL_Renderer *renderer, char c, int x, int y, int scale, SDL_Color color);

/**
 * @brief Draws a string of characters (supports multiline '\n').
 */
void draw_string(SDL_Renderer *renderer, const char *str, int x, int y, int scale, SDL_Color color);

/**
 * @brief Draws a string centered horizontally and vertically around (cx, cy).
 */
void draw_string_centered(SDL_Renderer *renderer, const char *str, int cx, int cy, int scale, SDL_Color color);

/**
 * @brief Draws a button and updates its hover state based on mouse coordinates.
 */
void draw_button(SDL_Renderer *renderer, Button *btn, int mx, int my);

/**
 * @brief Checks if a mouse click occurred inside the button bounds.
 */
int is_button_clicked(const Button *btn, int mx, int my);

/**
 * @brief Draws the main board grid.
 * 
 * @param renderer SDL2 renderer
 * @param state Pointer to the game state
 * @param grid_x Grid top-left X coordinate
 * @param grid_y Grid top-left Y coordinate
 * @param cell_size Grid cell width/height in pixels
 */
void draw_grid(SDL_Renderer *renderer, const GameState *state, int grid_x, int grid_y, int cell_size);

/**
 * @brief Draws the 5 active tiles of the active player in the side panel.
 * 
 * @param renderer SDL2 renderer
 * @param state Pointer to the game state
 * @param start_x Starting X coordinate
 * @param start_y Starting Y coordinate
 * @param cell_size Tile cell size in pixels
 * @param selected_idx Currently selected tile index (0-4) or -1
 */
void draw_player_tiles(SDL_Renderer *renderer, const GameState *state, int start_x, int start_y, int cell_size, int selected_idx);

/**
 * @brief Draws the placement preview (green/red overlay mask) on the board.
 * 
 * @param renderer SDL2 renderer
 * @param state Pointer to the game state
 * @param tile Tile structure to project
 * @param grid_x Board grid X position
 * @param grid_y Board grid Y position
 * @param cell_size Board cell size in pixels
 * @param hover_row Board cell row index currently hovered
 * @param hover_col Board cell column index currently hovered
 * @param align_char_r Row offset (0-2) of the character aligned in the tile
 * @param align_char_c Column offset (0-2) of the character aligned in the tile
 */
void draw_placement_preview(SDL_Renderer *renderer, const GameState *state, Tile tile, 
                             int grid_x, int grid_y, int cell_size, 
                             int hover_row, int hover_col, 
                             int align_char_r, int align_char_c);

/**
 * @brief Draws the interactive graphical Rules/Tutorial screen.
 */
void draw_rules_screen(SDL_Renderer *renderer, Button *back_btn, int mx, int my);

/**
 * @brief Draws the save/load slot selection screen.
 * 
 * @param renderer SDL2 renderer
 * @param title Header title ("SELECT SAVE SLOT" or "SELECT LOAD SLOT")
 * @param slots Array of 3 button structures for Slot 1, Slot 2, Slot 3
 * @param back_btn Back button structure
 * @param mx Mouse X coordinate
 * @param my Mouse Y coordinate
 */
void draw_slot_selection_screen(SDL_Renderer *renderer, const char *title, Button *slots, Button *back_btn, int mx, int my);

/**
 * @brief Draws the Player Status Cards in the gameplay screen (P1 Cyan, P2 Magenta).
 * 
 * In Duel mode, highlights the active player's card with a glowing border.
 * 
 * @param renderer SDL2 renderer
 * @param state Pointer to the game state
 */
void draw_player_cards(SDL_Renderer *renderer, const GameState *state);

#endif // GUI_H
