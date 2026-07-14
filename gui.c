#include "gui.h"
#include "font.h"
#include "grid.h"
#include <stdio.h>
#include <string.h>

// Color palette definitions
const SDL_Color COLOR_BG = {15, 23, 42, 255};          // Slate 900
const SDL_Color COLOR_PANEL_BG = {30, 41, 59, 255};    // Slate 800
const SDL_Color COLOR_CELL_EMPTY = {51, 65, 85, 255};   // Slate 700
const SDL_Color COLOR_BORDER = {71, 85, 105, 255};      // Slate 600
const SDL_Color COLOR_P1 = {6, 182, 212, 255};          // Cyan 500 (Player 1)
const SDL_Color COLOR_P2 = {217, 70, 239, 255};        // Magenta 500 (Player 2)
const SDL_Color COLOR_ZERO = {234, 179, 8, 255};        // Yellow 500
const SDL_Color COLOR_TEXT = {248, 250, 252, 255};      // Slate 50
const SDL_Color COLOR_TEXT_MUTED = {148, 163, 184, 255};// Slate 400
const SDL_Color COLOR_HIGHLIGHT = {250, 204, 21, 255};  // Yellow 400
const SDL_Color COLOR_VALID = {34, 197, 94, 128};       // Green 500 Translucent (alpha 128)
const SDL_Color COLOR_INVALID = {239, 68, 68, 128};     // Red 500 Translucent (alpha 128)

void draw_char(SDL_Renderer *renderer, char c, int x, int y, int scale, SDL_Color color) {
    if (c < 32 || c > 127) {
        c = '?';
    }

    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);

    // Render character column by column
    for (int col = 0; col < 5; col++) {
        unsigned char b = font_5x7[(unsigned char)c][col];
        for (int row = 0; row < 7; row++) {
            if ((b >> row) & 1) {
                SDL_Rect pixel_rect = {
                    x + col * scale,
                    y + row * scale,
                    scale,
                    scale
                };
                SDL_RenderFillRect(renderer, &pixel_rect);
            }
        }
    }
}

void draw_string(SDL_Renderer *renderer, const char *str, int x, int y, int scale, SDL_Color color) {
    int cur_x = x;
    int cur_y = y;
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == '\n') {
            cur_x = x;
            cur_y += 8 * scale; // 7 pixels high + 1 pixel spacing
        } else {
            draw_char(renderer, str[i], cur_x, cur_y, scale, color);
            cur_x += 6 * scale; // 5 pixels wide + 1 pixel spacing
        }
    }
}

void draw_string_centered(SDL_Renderer *renderer, const char *str, int cx, int cy, int scale, SDL_Color color) {
    int len = 0;
    while (str[len] != '\0' && str[len] != '\n') {
        len++;
    }
    int w = len * 6 * scale - scale;
    int h = 7 * scale;
    draw_string(renderer, str, cx - w / 2, cy - h / 2, scale, color);
}

void draw_button(SDL_Renderer *renderer, Button *btn, int mx, int my) {
    // Hover detection
    btn->is_hovered = (mx >= btn->x && mx < btn->x + btn->w && my >= btn->y && my < btn->y + btn->h);
    
    SDL_Color bg = btn->is_hovered ? btn->hover_color : btn->bg_color;
    
    // Renders button background
    SDL_SetRenderDrawColor(renderer, bg.r, bg.g, bg.b, bg.a);
    SDL_Rect rect = {btn->x, btn->y, btn->w, btn->h};
    SDL_RenderFillRect(renderer, &rect);

    // Renders button border
    SDL_SetRenderDrawColor(renderer, COLOR_BORDER.r, COLOR_BORDER.g, COLOR_BORDER.b, COLOR_BORDER.a);
    SDL_RenderDrawRect(renderer, &rect);

    // Renders centered label text (scale 2 for buttons)
    draw_string_centered(renderer, btn->label, btn->x + btn->w / 2, btn->y + btn->h / 2, 2, btn->text_color);
}

int is_button_clicked(const Button *btn, int mx, int my) {
    return (mx >= btn->x && mx < btn->x + btn->w && my >= btn->y && my < btn->y + btn->h);
}

void draw_grid(SDL_Renderer *renderer, const GameState *state, int grid_x, int grid_y, int cell_size) {
    // 1. Draw column headers at the top
    for (int c = 0; c < state->cols; c++) {
        char idx_str[4];
        sprintf(idx_str, "%d", c);
        draw_string_centered(renderer, idx_str, 
                             grid_x + c * cell_size + cell_size / 2, 
                             grid_y - 15, 1, COLOR_TEXT_MUTED);
    }

    // 2. Draw row headers on the left
    for (int r = 0; r < state->rows; r++) {
        char idx_str[4];
        sprintf(idx_str, "%d", r);
        draw_string_centered(renderer, idx_str, 
                             grid_x - 15, 
                             grid_y + r * cell_size + cell_size / 2, 1, COLOR_TEXT_MUTED);
    }

    // 3. Draw grid cells
    for (int r = 0; r < state->rows; r++) {
        for (int c = 0; c < state->cols; c++) {
            int cx = grid_x + c * cell_size;
            int cy = grid_y + r * cell_size;
            SDL_Rect cell_rect = {cx, cy, cell_size, cell_size};

            Cell cell = state->grid[r][c];

            if (cell.type == CELL_CHAR) {
                SDL_Color player_color = COLOR_P1;
                if (state->mode == 2 && (cell.letter == 'X' || cell.letter == 'Y')) {
                    player_color = COLOR_P2;
                }
                
                // Color cell background slightly based on player
                SDL_SetRenderDrawColor(renderer, player_color.r, player_color.g, player_color.b, 80);
                SDL_RenderFillRect(renderer, &cell_rect);

                SDL_SetRenderDrawColor(renderer, COLOR_BORDER.r, COLOR_BORDER.g, COLOR_BORDER.b, COLOR_BORDER.a);
                SDL_RenderDrawRect(renderer, &cell_rect);

                // Draw uppercase character letter
                char str[2] = {cell.letter, '\0'};
                draw_string_centered(renderer, str, cx + cell_size / 2, cy + cell_size / 2, cell_size / 15 + 1, COLOR_TEXT);
            } else {
                SDL_SetRenderDrawColor(renderer, COLOR_CELL_EMPTY.r, COLOR_CELL_EMPTY.g, COLOR_CELL_EMPTY.b, COLOR_CELL_EMPTY.a);
                SDL_RenderFillRect(renderer, &cell_rect);

                SDL_SetRenderDrawColor(renderer, COLOR_BORDER.r, COLOR_BORDER.g, COLOR_BORDER.b, COLOR_BORDER.a);
                SDL_RenderDrawRect(renderer, &cell_rect);

                if (cell.type == CELL_NUMBER) {
                    SDL_Color num_color = COLOR_TEXT;
                    if (cell.value > 0) {
                        num_color = COLOR_P1;
                    } else if (cell.value < 0) {
                        num_color = COLOR_P2;
                    } else {
                        num_color = COLOR_ZERO;
                    }

                    char val_str[8];
                    sprintf(val_str, "%d", cell.value);
                    draw_string_centered(renderer, val_str, cx + cell_size / 2, cy + cell_size / 2, cell_size / 20 + 1, num_color);
                }
            }
        }
    }
}

void draw_player_tiles(SDL_Renderer *renderer, const GameState *state, int start_x, int start_y, int cell_size, int selected_idx) {
    const Tile *tiles = (state->player_turn == 1) ? state->player1_tiles : state->player2_tiles;
    int col_width = 3 * cell_size;
    int col_height = 3 * cell_size;

    for (int t = 0; t < 5; t++) {
        int col = t % 2;
        int row = t / 2;
        int tx = 734 + col * 106;
        int ty = 125 + row * 105;

        // Highlight border around selected active tile
        if (t == selected_idx) {
            SDL_Rect highlight_rect = {tx - 4, ty - 4, col_width + 8, col_height + 8};
            SDL_SetRenderDrawColor(renderer, COLOR_HIGHLIGHT.r, COLOR_HIGHLIGHT.g, COLOR_HIGHLIGHT.b, COLOR_HIGHLIGHT.a);
            SDL_RenderDrawRect(renderer, &highlight_rect);
            
            SDL_Rect highlight_rect2 = {tx - 3, ty - 3, col_width + 6, col_height + 6};
            SDL_RenderDrawRect(renderer, &highlight_rect2);
        }

        // Active Tile Header Label (scale 2, yellow if selected, else muted)
        char label_str[16];
        sprintf(label_str, "Tile %d", t + 1);
        draw_string(renderer, label_str, tx, ty - 13, 2, (t == selected_idx) ? COLOR_HIGHLIGHT : COLOR_TEXT_MUTED);

        // Active Tile grid cells (3x3)
        for (int tr = 0; tr < 3; tr++) {
            for (int tc = 0; tc < 3; tc++) {
                int cx = tx + tc * cell_size;
                int cy = ty + tr * cell_size;
                SDL_Rect cell_rect = {cx, cy, cell_size, cell_size};

                Cell cell = tiles[t].pattern[tr][tc];

                SDL_SetRenderDrawColor(renderer, COLOR_PANEL_BG.r, COLOR_PANEL_BG.g, COLOR_PANEL_BG.b, COLOR_PANEL_BG.a);
                SDL_RenderFillRect(renderer, &cell_rect);

                SDL_SetRenderDrawColor(renderer, COLOR_BORDER.r, COLOR_BORDER.g, COLOR_BORDER.b, COLOR_BORDER.a);
                SDL_RenderDrawRect(renderer, &cell_rect);

                if (cell.type == CELL_CHAR) {
                    SDL_Color p_color = (state->player_turn == 1) ? COLOR_P1 : COLOR_P2;
                    char str[2] = {cell.letter, '\0'};
                    draw_string_centered(renderer, str, cx + cell_size / 2, cy + cell_size / 2, 2, p_color);
                } else if (cell.type == CELL_NUMBER) {
                    SDL_Color num_color = (cell.value > 0) ? COLOR_P1 : COLOR_P2;
                    char val_str[8];
                    sprintf(val_str, "%d", cell.value);
                    draw_string_centered(renderer, val_str, cx + cell_size / 2, cy + cell_size / 2, 2, num_color);
                } else {
                    // Small gray dot inside empty tile cells
                    SDL_SetRenderDrawColor(renderer, COLOR_BORDER.r, COLOR_BORDER.g, COLOR_BORDER.b, 60);
                    SDL_Rect dot = {cx + cell_size / 2 - 1, cy + cell_size / 2 - 1, 2, 2};
                    SDL_RenderFillRect(renderer, &dot);
                }
            }
        }
    }
}

void draw_placement_preview(SDL_Renderer *renderer, const GameState *state, Tile tile, 
                             int grid_x, int grid_y, int cell_size, 
                             int hover_row, int hover_col, 
                             int align_char_r, int align_char_c) {
    int start_row = hover_row - align_char_r;
    int start_col = hover_col - align_char_c;

    int valid = is_valid_placement(state, tile, start_row, start_col, state->player_turn);
    SDL_Color overlay_color = valid ? COLOR_VALID : COLOR_INVALID;

    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(renderer, overlay_color.r, overlay_color.g, overlay_color.b, overlay_color.a);

    for (int tr = 0; tr < 3; tr++) {
        for (int tc = 0; tc < 3; tc++) {
            if (tile.pattern[tr][tc].type == CELL_EMPTY) {
                continue;
            }

            int gr = start_row + tr;
            int gc = start_col + tc;

            if (gr >= 0 && gr < state->rows && gc >= 0 && gc < state->cols) {
                int cx = grid_x + gc * cell_size;
                int cy = grid_y + gr * cell_size;
                SDL_Rect overlay_rect = {cx + 2, cy + 2, cell_size - 4, cell_size - 4};
                SDL_RenderFillRect(renderer, &overlay_rect);
            }
        }
    }

    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_NONE);
}

void draw_rules_screen(SDL_Renderer *renderer, Button *back_btn, int mx, int my) {
    SDL_SetRenderDrawColor(renderer, COLOR_BG.r, COLOR_BG.g, COLOR_BG.b, COLOR_BG.a);
    SDL_RenderClear(renderer);

    // 1. Header Title
    draw_string_centered(renderer, "HOW TO PLAY PAVAGE", 480, 35, 3, COLOR_HIGHLIGHT);

    // 2. Section 1: Tile Types (Left Column)
    draw_string(renderer, "1. TILE TYPES", 80, 95, 2, COLOR_P1);
    draw_string(renderer, 
        "Tiles are 3x3 grids of\n"
        "letters and numbers.\n\n"
        "- Easy: 1 letter, 1-3 nums.\n"
        "- Hard: 2 letters, 2-4 nums.", 
        80, 130, 2, COLOR_TEXT);

    // Mini 3x3 diagrams for Easy/Hard Tiles (cell size 16)
    int scale = 16;
    // Easy Tile (P1)
    int ex = 80, ey = 245;
    SDL_Rect easy_border = {ex, ey, 3 * scale, 3 * scale};
    SDL_SetRenderDrawColor(renderer, COLOR_PANEL_BG.r, COLOR_PANEL_BG.g, COLOR_PANEL_BG.b, 255);
    SDL_RenderFillRect(renderer, &easy_border);
    SDL_SetRenderDrawColor(renderer, COLOR_BORDER.r, COLOR_BORDER.g, COLOR_BORDER.b, 255);
    SDL_RenderDrawRect(renderer, &easy_border);
    SDL_RenderDrawLine(renderer, ex + scale, ey, ex + scale, ey + 3 * scale);
    SDL_RenderDrawLine(renderer, ex + 2 * scale, ey, ex + 2 * scale, ey + 3 * scale);
    SDL_RenderDrawLine(renderer, ex, ey + scale, ex + 3 * scale, ey + scale);
    SDL_RenderDrawLine(renderer, ex, ey + 2 * scale, ex + 3 * scale, ey + 2 * scale);
    draw_char(renderer, 'A', ex + scale + 5, ey + scale + 4, 1, COLOR_P1); // char A
    draw_char(renderer, '2', ex + 2 * scale + 5, ey + 4, 1, COLOR_P1);    // number 2
    draw_string(renderer, "Easy (P1)", ex, ey + 3 * scale + 10, 2, COLOR_TEXT_MUTED);

    // Hard Tile (P2)
    int hx = 230, hy = 245;
    SDL_Rect hard_border = {hx, hy, 3 * scale, 3 * scale};
    SDL_SetRenderDrawColor(renderer, COLOR_PANEL_BG.r, COLOR_PANEL_BG.g, COLOR_PANEL_BG.b, 255);
    SDL_RenderFillRect(renderer, &hard_border);
    SDL_SetRenderDrawColor(renderer, COLOR_BORDER.r, COLOR_BORDER.g, COLOR_BORDER.b, 255);
    SDL_RenderDrawRect(renderer, &hard_border);
    SDL_RenderDrawLine(renderer, hx + scale, hy, hx + scale, hy + 3 * scale);
    SDL_RenderDrawLine(renderer, hx + 2 * scale, hy, hx + 2 * scale, hy + 3 * scale);
    SDL_RenderDrawLine(renderer, hx, hy + scale, hx + 3 * scale, hy + scale);
    SDL_RenderDrawLine(renderer, hx, hy + 2 * scale, hx + 3 * scale, hy + 2 * scale);
    draw_char(renderer, 'X', hx + 5, hy + scale + 4, 1, COLOR_P2);        // char X
    draw_char(renderer, 'Y', hx + 2 * scale + 5, hy + scale + 4, 1, COLOR_P2); // char Y
    draw_char(renderer, '3', hx + scale + 5, hy + 4, 1, COLOR_P2);        // number -3
    draw_string(renderer, "Hard (P2)", hx, hy + 3 * scale + 10, 2, COLOR_TEXT_MUTED);

    // 3. Section 2: Placement Rules (Right Column)
    draw_string(renderer, "2. PLACEMENT RULES", 480, 95, 2, COLOR_P1);
    draw_string(renderer, 
        "- First: place anywhere.\n"
        "- Next: letters must land\n"
        "  on existing numbers.\n"
        "- Letters replace numbers.\n"
        "- Numbers add up.", 
        480, 130, 2, COLOR_TEXT);

    // Placement Diagram
    int px1 = 480, py1 = 245, psize = 35;
    // Valid landing cell (OK)
    SDL_Rect cell_ok1 = {px1, py1, psize, psize};
    SDL_SetRenderDrawColor(renderer, COLOR_CELL_EMPTY.r, COLOR_CELL_EMPTY.g, COLOR_CELL_EMPTY.b, 255);
    SDL_RenderFillRect(renderer, &cell_ok1);
    SDL_SetRenderDrawColor(renderer, COLOR_BORDER.r, COLOR_BORDER.g, COLOR_BORDER.b, 255);
    SDL_RenderDrawRect(renderer, &cell_ok1);
    draw_string_centered(renderer, "3", px1 + psize/2, py1 + psize/2, 2, COLOR_P1);

    SDL_Rect cell_ok2 = {px1 + 55, py1, psize, psize};
    SDL_SetRenderDrawColor(renderer, COLOR_P1.r, COLOR_P1.g, COLOR_P1.b, 80);
    SDL_RenderFillRect(renderer, &cell_ok2);
    SDL_SetRenderDrawColor(renderer, COLOR_P1.r, COLOR_P1.g, COLOR_P1.b, 255);
    SDL_RenderDrawRect(renderer, &cell_ok2);
    draw_string_centered(renderer, "A", px1 + 55 + psize/2, py1 + psize/2, 2, COLOR_TEXT);

    // Draw Arrow for replacement
    SDL_SetRenderDrawColor(renderer, COLOR_VALID.r, COLOR_VALID.g, COLOR_VALID.b, 255);
    SDL_RenderDrawLine(renderer, px1 + psize + 4, py1 + psize/2, px1 + 55 - 4, py1 + psize/2);
    SDL_RenderDrawLine(renderer, px1 + 55 - 8, py1 + psize/2 - 4, px1 + 55 - 4, py1 + psize/2);
    SDL_RenderDrawLine(renderer, px1 + 55 - 8, py1 + psize/2 + 4, px1 + 55 - 4, py1 + psize/2);
    draw_string(renderer, "Landing -> OK", px1, py1 + psize + 10, 2, COLOR_VALID);

    // Invalid landing cell (NO)
    int px2 = 720, py2 = 245;
    SDL_Rect cell_no1 = {px2, py2, psize, psize};
    SDL_SetRenderDrawColor(renderer, COLOR_P1.r, COLOR_P1.g, COLOR_P1.b, 80);
    SDL_RenderFillRect(renderer, &cell_no1);
    SDL_SetRenderDrawColor(renderer, COLOR_BORDER.r, COLOR_BORDER.g, COLOR_BORDER.b, 255);
    SDL_RenderDrawRect(renderer, &cell_no1);
    draw_string_centered(renderer, "A", px2 + psize/2, py2 + psize/2, 2, COLOR_TEXT);

    SDL_SetRenderDrawColor(renderer, COLOR_INVALID.r, COLOR_INVALID.g, COLOR_INVALID.b, 255);
    SDL_RenderDrawLine(renderer, px2 + psize + 4, py2 + psize/2, px2 + 55 - 4, py2 + psize/2);
    SDL_RenderDrawLine(renderer, px2 + psize + 4, py2 + psize/2 - 4, px2 + psize + 4, py2 + psize/2 + 4);
    SDL_RenderDrawLine(renderer, px2 + 53, py2 + 4, px2 + 53 + psize - 8, py2 + psize - 4);
    SDL_RenderDrawLine(renderer, px2 + 53, py2 + psize - 4, px2 + 53 + psize - 8, py2 + 4);
    draw_string(renderer, "Landing -> NO", px2, py2 + psize + 10, 2, COLOR_INVALID);

    // 4. Section 3: Duel Mode & Blocked Cells (Bottom Section)
    draw_string(renderer, "3. DUEL MODE & BLOCKED CELLS (2P Mode)", 80, 360, 2, COLOR_P1);
    draw_string(renderer, 
        "Player 1 uses positive numbers (+1 to +3) and letters A/B.\n"
        "Player 2 uses negative numbers (-1 to -3) and letters X/Y.\n"
        "If a cell sum reaches exactly 0, it becomes BLOCKED (neutralized).\n"
        "No letters can land on blocked cells.", 
        80, 395, 2, COLOR_TEXT);

    // Math summation diagram
    int mx1 = 120, my1 = 480, msize = 40;
    // Cyan +2
    SDL_Rect rect_p1 = {mx1, my1, msize, msize};
    SDL_SetRenderDrawColor(renderer, COLOR_P1.r, COLOR_P1.g, COLOR_P1.b, 255);
    SDL_RenderFillRect(renderer, &rect_p1);
    draw_string_centered(renderer, "+2", mx1 + msize/2, my1 + msize/2, 2, COLOR_TEXT);
    
    // Plus
    draw_string(renderer, "+", mx1 + msize + 15, my1 + 10, 2, COLOR_TEXT);
    
    // Magenta -2
    int mx2 = mx1 + msize + 45;
    SDL_Rect rect_p2 = {mx2, my1, msize, msize};
    SDL_SetRenderDrawColor(renderer, COLOR_P2.r, COLOR_P2.g, COLOR_P2.b, 255);
    SDL_RenderFillRect(renderer, &rect_p2);
    draw_string_centered(renderer, "-2", mx2 + msize/2, my1 + msize/2, 2, COLOR_TEXT);

    // Equals
    draw_string(renderer, "=", mx2 + msize + 15, my1 + 10, 2, COLOR_TEXT);

    // Yellow 0
    int mx3 = mx2 + msize + 45;
    SDL_Rect rect_zero = {mx3, my1, msize, msize};
    SDL_SetRenderDrawColor(renderer, COLOR_ZERO.r, COLOR_ZERO.g, COLOR_ZERO.b, 255);
    SDL_RenderFillRect(renderer, &rect_zero);
    draw_string_centered(renderer, "0", mx3 + msize/2, my1 + msize/2, 2, COLOR_BG);

    // Draw thick red cross over the zero box
    SDL_SetRenderDrawColor(renderer, COLOR_INVALID.r, COLOR_INVALID.g, COLOR_INVALID.b, 255);
    SDL_RenderDrawLine(renderer, mx3 - 4, my1 - 4, mx3 + msize + 4, my1 + msize + 4);
    SDL_RenderDrawLine(renderer, mx3 - 4, my1 + msize + 4, mx3 + msize + 4, my1 - 4);
    SDL_RenderDrawLine(renderer, mx3 - 3, my1 - 4, mx3 + msize + 5, my1 + msize + 4);
    SDL_RenderDrawLine(renderer, mx3 - 4, my1 + msize + 3, mx3 + msize + 4, my1 - 5);

    // Text next to blocked cell
    draw_string(renderer, "<- Cell blocked!\n   No characters allowed.", mx3 + msize + 20, my1 + 5, 2, COLOR_ZERO);

    // Draw back button
    draw_button(renderer, back_btn, mx, my);
}

void draw_slot_selection_screen(SDL_Renderer *renderer, const char *title, Button *slots, Button *back_btn, int mx, int my) {
    SDL_SetRenderDrawColor(renderer, COLOR_BG.r, COLOR_BG.g, COLOR_BG.b, COLOR_BG.a);
    SDL_RenderClear(renderer);

    // Centered slot selection title
    draw_string_centered(renderer, title, 480, 100, 3, COLOR_HIGHLIGHT);
    draw_string_centered(renderer, "Select a slot to proceed", 480, 140, 1, COLOR_TEXT_MUTED);

    // Render the 3 slot buttons
    for (int i = 0; i < 3; i++) {
        draw_button(renderer, &slots[i], mx, my);
    }

    // Render back button
    draw_button(renderer, back_btn, mx, my);
}

void draw_player_cards(SDL_Renderer *renderer, const GameState *state) {
    // 1. Calculate active letters counts
    int count1 = 0;
    int count2 = 0;
    if (state->grid != NULL) {
        for (int r = 0; r < state->rows; r++) {
            for (int c = 0; c < state->cols; c++) {
                if (state->grid[r][c].type == CELL_CHAR) {
                    char l = state->grid[r][c].letter;
                    if (l == 'A' || l == 'B') count1++;
                    else if (l == 'X' || l == 'Y') count2++;
                }
            }
        }
    }

    if (state->mode == 2) {
        // Player 1 Card (Cyan)
        SDL_Rect p1_rect = {700, 20, 110, 65};
        
        // Glow outline if P1 is active
        if (state->player_turn == 1) {
            SDL_Rect glow1 = {696, 16, 118, 73};
            SDL_Rect glow2 = {697, 17, 116, 71};
            SDL_SetRenderDrawColor(renderer, COLOR_HIGHLIGHT.r, COLOR_HIGHLIGHT.g, COLOR_HIGHLIGHT.b, 255);
            SDL_RenderDrawRect(renderer, &glow1);
            SDL_RenderDrawRect(renderer, &glow2);
        }
        
        SDL_SetRenderDrawColor(renderer, COLOR_PANEL_BG.r, COLOR_PANEL_BG.g, COLOR_PANEL_BG.b, 255);
        SDL_RenderFillRect(renderer, &p1_rect);
        SDL_SetRenderDrawColor(renderer, COLOR_P1.r, COLOR_P1.g, COLOR_P1.b, 255);
        SDL_RenderDrawRect(renderer, &p1_rect);
        draw_string_centered(renderer, "PLAYER 1", 755, 38, 2, COLOR_P1);
        
        char cell1_str[16];
        sprintf(cell1_str, "Cells: %d", count1);
        draw_string_centered(renderer, cell1_str, 755, 58, 2, COLOR_TEXT);

        // Player 2 Card (Magenta)
        SDL_Rect p2_rect = {830, 20, 110, 65};
        
        // Glow outline if P2 is active
        if (state->player_turn == 2) {
            SDL_Rect glow1 = {826, 16, 118, 73};
            SDL_Rect glow2 = {827, 17, 116, 71};
            SDL_SetRenderDrawColor(renderer, COLOR_HIGHLIGHT.r, COLOR_HIGHLIGHT.g, COLOR_HIGHLIGHT.b, 255);
            SDL_RenderDrawRect(renderer, &glow1);
            SDL_RenderDrawRect(renderer, &glow2);
        }

        SDL_SetRenderDrawColor(renderer, COLOR_PANEL_BG.r, COLOR_PANEL_BG.g, COLOR_PANEL_BG.b, 255);
        SDL_RenderFillRect(renderer, &p2_rect);
        SDL_SetRenderDrawColor(renderer, COLOR_P2.r, COLOR_P2.g, COLOR_P2.b, 255);
        SDL_RenderDrawRect(renderer, &p2_rect);
        draw_string_centered(renderer, "PLAYER 2", 885, 38, 2, COLOR_P2);

        char cell2_str[16];
        sprintf(cell2_str, "Cells: %d", count2);
        draw_string_centered(renderer, cell2_str, 885, 58, 2, COLOR_TEXT);
    } else {
        // Solo Card
        SDL_Rect solo_rect = {700, 20, 240, 65};
        SDL_SetRenderDrawColor(renderer, COLOR_PANEL_BG.r, COLOR_PANEL_BG.g, COLOR_PANEL_BG.b, 255);
        SDL_RenderFillRect(renderer, &solo_rect);
        SDL_SetRenderDrawColor(renderer, COLOR_P1.r, COLOR_P1.g, COLOR_P1.b, 255);
        SDL_RenderDrawRect(renderer, &solo_rect);

        draw_string_centered(renderer, "SOLO PLAYER", 820, 38, 2, COLOR_P1);
        
        char score_str[64];
        sprintf(score_str, "Placed: %d   Turn: %d", state->score1, state->turn + 1);
        draw_string_centered(renderer, score_str, 820, 58, 2, COLOR_TEXT);
    }
}
