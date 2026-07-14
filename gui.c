#include "gui.h"
#include "font.h"
#include "grid.h"
#include <stdio.h>
#include <string.h>

// Définitions de couleurs
const SDL_Color COLOR_BG = {15, 23, 42, 255};          // Slate 900
const SDL_Color COLOR_PANEL_BG = {30, 41, 59, 255};    // Slate 800
const SDL_Color COLOR_CELL_EMPTY = {51, 65, 85, 255};   // Slate 700
const SDL_Color COLOR_BORDER = {71, 85, 105, 255};      // Slate 600
const SDL_Color COLOR_P1 = {6, 182, 212, 255};          // Cyan 500 (Joueur 1)
const SDL_Color COLOR_P2 = {217, 70, 239, 255};        // Magenta 500 (Joueur 2)
const SDL_Color COLOR_ZERO = {234, 179, 8, 255};        // Yellow 500
const SDL_Color COLOR_TEXT = {248, 250, 252, 255};      // Slate 50
const SDL_Color COLOR_TEXT_MUTED = {148, 163, 184, 255};// Slate 400
const SDL_Color COLOR_HIGHLIGHT = {250, 204, 21, 255};  // Yellow 400
const SDL_Color COLOR_VALID = {34, 197, 94, 128};       // Green 500 Translucide (alpha 128)
const SDL_Color COLOR_INVALID = {239, 68, 68, 128};     // Red 500 Translucide (alpha 128)

void draw_char(SDL_Renderer *renderer, char c, int x, int y, int scale, SDL_Color color) {
    if (c < 32 || c > 127) {
        c = '?';
    }

    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);

    // Dessine le caractère colonne par colonne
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
            cur_y += 8 * scale; // 7 pixels de haut + 1 pixel d'espacement
        } else {
            draw_char(renderer, str[i], cur_x, cur_y, scale, color);
            cur_x += 6 * scale; // 5 pixels de large + 1 pixel d'espacement
        }
    }
}

void draw_string_centered(SDL_Renderer *renderer, const char *str, int cx, int cy, int scale, SDL_Color color) {
    int len = 0;
    // Trouve la longueur de la première ligne
    while (str[len] != '\0' && str[len] != '\n') {
        len++;
    }
    int w = len * 6 * scale - scale;
    int h = 7 * scale;
    draw_string(renderer, str, cx - w / 2, cy - h / 2, scale, color);
}

void draw_button(SDL_Renderer *renderer, Button *btn, int mx, int my) {
    // Détection du survol
    btn->is_hovered = (mx >= btn->x && mx < btn->x + btn->w && my >= btn->y && my < btn->y + btn->h);
    
    SDL_Color bg = btn->is_hovered ? btn->hover_color : btn->bg_color;
    
    // Rendu du fond
    SDL_SetRenderDrawColor(renderer, bg.r, bg.g, bg.b, bg.a);
    SDL_Rect rect = {btn->x, btn->y, btn->w, btn->h};
    SDL_RenderFillRect(renderer, &rect);

    // Rendu de la bordure
    SDL_SetRenderDrawColor(renderer, COLOR_BORDER.r, COLOR_BORDER.g, COLOR_BORDER.b, COLOR_BORDER.a);
    SDL_RenderDrawRect(renderer, &rect);

    // Rendu du texte centré (échelle 2 pour les boutons standard)
    draw_string_centered(renderer, btn->label, btn->x + btn->w / 2, btn->y + btn->h / 2, 2, btn->text_color);
}

int is_button_clicked(const Button *btn, int mx, int my) {
    return (mx >= btn->x && mx < btn->x + btn->w && my >= btn->y && my < btn->y + btn->h);
}

void draw_grid(SDL_Renderer *renderer, const GameState *state, int grid_x, int grid_y, int cell_size) {
    // 1. Dessiner les indices des colonnes en haut
    for (int c = 0; c < state->cols; c++) {
        char idx_str[4];
        sprintf(idx_str, "%d", c);
        draw_string_centered(renderer, idx_str, 
                             grid_x + c * cell_size + cell_size / 2, 
                             grid_y - 15, 1, COLOR_TEXT_MUTED);
    }

    // 2. Dessiner les indices des lignes à gauche
    for (int r = 0; r < state->rows; r++) {
        char idx_str[4];
        sprintf(idx_str, "%d", r);
        draw_string_centered(renderer, idx_str, 
                             grid_x - 15, 
                             grid_y + r * cell_size + cell_size / 2, 1, COLOR_TEXT_MUTED);
    }

    // 3. Dessiner les cellules de la grille
    for (int r = 0; r < state->rows; r++) {
        for (int c = 0; c < state->cols; c++) {
            int cx = grid_x + c * cell_size;
            int cy = grid_y + r * cell_size;
            SDL_Rect cell_rect = {cx, cy, cell_size, cell_size};

            Cell cell = state->grid[r][c];

            if (cell.type == CELL_CHAR) {
                // Déterminer la couleur du joueur propriétaire du caractère
                SDL_Color player_color = (cell.letter == 'A' || cell.letter == 'B') ? COLOR_P1 : COLOR_P2;
                // Dessine un fond plein coloré pour le caractère
                SDL_SetRenderDrawColor(renderer, player_color.r, player_color.g, player_color.b, 80); // Translucide soft
                SDL_RenderFillRect(renderer, &cell_rect);

                // Bordure de la cellule
                SDL_SetRenderDrawColor(renderer, COLOR_BORDER.r, COLOR_BORDER.g, COLOR_BORDER.b, COLOR_BORDER.a);
                SDL_RenderDrawRect(renderer, &cell_rect);

                // Lettre du joueur en gras blanc
                char str[2] = {cell.letter, '\0'};
                draw_string_centered(renderer, str, cx + cell_size / 2, cy + cell_size / 2, cell_size / 15 + 1, COLOR_TEXT);
            } else {
                // Fond vide ou numéro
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
    int spacing = 15;
    int panel_w = 3 * cell_size + 16;
    int panel_h = 3 * cell_size + 16;

    for (int t = 0; t < 5; t++) {
        int tx = start_x;
        int ty = start_y + t * (panel_h + spacing);

        // Dessiner le cadre de sélection si cette tuile est sélectionnée
        if (t == selected_idx) {
            SDL_Rect highlight_rect = {tx - 4, ty - 4, panel_w + 8, panel_h + 8};
            SDL_SetRenderDrawColor(renderer, COLOR_HIGHLIGHT.r, COLOR_HIGHLIGHT.g, COLOR_HIGHLIGHT.b, COLOR_HIGHLIGHT.a);
            SDL_RenderDrawRect(renderer, &highlight_rect);
            
            SDL_Rect highlight_rect2 = {tx - 3, ty - 3, panel_w + 6, panel_h + 6};
            SDL_RenderDrawRect(renderer, &highlight_rect2);
        }

        // Dessiner l'en-tête de la tuile
        char label_str[16];
        sprintf(label_str, "Tuile %d", t + 1);
        draw_string(renderer, label_str, tx, ty - 12, 1, (t == selected_idx) ? COLOR_HIGHLIGHT : COLOR_TEXT_MUTED);

        // Dessiner la mini-tuile 3x3
        for (int tr = 0; tr < 3; tr++) {
            for (int tc = 0; tc < 3; tc++) {
                int cx = tx + tc * cell_size;
                int cy = ty + tr * cell_size;
                SDL_Rect cell_rect = {cx, cy, cell_size, cell_size};

                Cell cell = tiles[t].pattern[tr][tc];

                // Fond
                SDL_SetRenderDrawColor(renderer, COLOR_PANEL_BG.r, COLOR_PANEL_BG.g, COLOR_PANEL_BG.b, COLOR_PANEL_BG.a);
                SDL_RenderFillRect(renderer, &cell_rect);

                // Bordure
                SDL_SetRenderDrawColor(renderer, COLOR_BORDER.r, COLOR_BORDER.g, COLOR_BORDER.b, COLOR_BORDER.a);
                SDL_RenderDrawRect(renderer, &cell_rect);

                // Contenu
                if (cell.type == CELL_CHAR) {
                    SDL_Color p_color = (state->player_turn == 1) ? COLOR_P1 : COLOR_P2;
                    char str[2] = {cell.letter, '\0'};
                    draw_string_centered(renderer, str, cx + cell_size / 2, cy + cell_size / 2, cell_size / 15 + 1, p_color);
                } else if (cell.type == CELL_NUMBER) {
                    SDL_Color num_color = (cell.value > 0) ? COLOR_P1 : COLOR_P2;
                    char val_str[8];
                    sprintf(val_str, "%d", cell.value);
                    draw_string_centered(renderer, val_str, cx + cell_size / 2, cy + cell_size / 2, cell_size / 20 + 1, num_color);
                } else {
                    // CELL_EMPTY : petit point gris au centre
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

    // Activer le mode de transparence pour dessiner la surbrillance
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(renderer, overlay_color.r, overlay_color.g, overlay_color.b, overlay_color.a);

    // Dessine le masque vert/rouge sur la grille
    for (int tr = 0; tr < 3; tr++) {
        for (int tc = 0; tc < 3; tc++) {
            if (tile.pattern[tr][tc].type == CELL_EMPTY) {
                continue;
            }

            int gr = start_row + tr;
            int gc = start_col + tc;

            // La prévisualisation s'affiche uniquement sur les cases internes de la grille
            if (gr >= 0 && gr < state->rows && gc >= 0 && gc < state->cols) {
                int cx = grid_x + gc * cell_size;
                int cy = grid_y + gr * cell_size;
                SDL_Rect overlay_rect = {cx + 2, cy + 2, cell_size - 4, cell_size - 4};
                SDL_RenderFillRect(renderer, &overlay_rect);
            }
        }
    }

    // Réinitialiser le mode de rendu par défaut
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_NONE);
}

void draw_rules_screen(SDL_Renderer *renderer, Button *back_btn, int mx, int my) {
    // Effacer l'écran
    SDL_SetRenderDrawColor(renderer, COLOR_BG.r, COLOR_BG.g, COLOR_BG.b, COLOR_BG.a);
    SDL_RenderClear(renderer);

    // Titre
    draw_string_centered(renderer, "REGLES DU JEU DE PAVAGE", 480, 50, 3, COLOR_HIGHLIGHT);

    // Texte des règles
    const char *rules_text = 
        "- Le but du jeu est de recouvrir le plateau 2D en y plaquant vos tuiles 3x3.\n\n"
        "- Chaque tuile contient des lettres (ex: A, X) et des chiffres.\n\n"
        "- En mode FACILE : les tuiles ont 1 lettre et 1 a 3 chiffres.\n"
        "- En mode DIFFICILE : les tuiles ont 2 lettres et 2 a 4 chiffres.\n\n"
        "- CONTRAINTES DE PLACEMENT :\n"
        "  * Le premier coup de chaque joueur est libre (limites de la grille).\n"
        "  * Les coups suivants obligent a poser les lettres de la tuile sur des\n"
        "    cases de la grille contenant deja des numeros.\n"
        "  * Les lettres remplacent les numeros.\n"
        "  * Les chiffres de la tuile s'additionnent aux chiffres du plateau.\n\n"
        "- MODE DE JEU DUEL (2 Joueurs) :\n"
        "  * Le Joueur 1 a des chiffres positifs (+1 a +3) et les lettres A/B.\n"
        "  * Le Joueur 2 a des chiffres negatifs (-1 a -3) et les lettres X/Y.\n"
        "  * Si la somme d'une cellule devient EXACTEMENT 0, aucun joueur ne peut plus\n"
        "    y poser de lettre.\n"
        "  * Si un joueur est bloque, l'autre continue. Le vainqueur est celui qui\n"
        "    possede le plus grand nombre de ses lettres sur le plateau a la fin.";

    draw_string(renderer, rules_text, 100, 120, 2, COLOR_TEXT);

    // Dessiner le bouton de retour
    draw_button(renderer, back_btn, mx, my);
}
