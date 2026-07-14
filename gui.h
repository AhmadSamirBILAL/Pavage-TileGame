#ifndef GUI_H
#define GUI_H

#include <SDL2/SDL.h>
#include "types.h"

// Définitions de couleurs prédéfinies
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
 * @brief Structure représentant un bouton cliquable.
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
 * @brief Dessine un caractère à l'aide de la police matricielle 5x7.
 */
void draw_char(SDL_Renderer *renderer, char c, int x, int y, int scale, SDL_Color color);

/**
 * @brief Dessine une chaîne de caractères.
 */
void draw_string(SDL_Renderer *renderer, const char *str, int x, int y, int scale, SDL_Color color);

/**
 * @brief Dessine une chaîne de caractères centrée horizontalement et verticalement.
 */
void draw_string_centered(SDL_Renderer *renderer, const char *str, int cx, int cy, int scale, SDL_Color color);

/**
 * @brief Initialise et dessine un bouton.
 */
void draw_button(SDL_Renderer *renderer, Button *btn, int mx, int my);

/**
 * @brief Vérifie si les coordonnées de la souris cliquent sur le bouton.
 */
int is_button_clicked(const Button *btn, int mx, int my);

/**
 * @brief Dessine la grille de jeu principale.
 * 
 * @param renderer Le renderer SDL2
 * @param state Pointeur vers l'état du jeu
 * @param grid_x Abscisse du coin supérieur gauche de la grille
 * @param grid_y Ordonnée du coin supérieur gauche de la grille
 * @param cell_size Taille d'une cellule en pixels
 */
void draw_grid(SDL_Renderer *renderer, const GameState *state, int grid_x, int grid_y, int cell_size);

/**
 * @brief Dessine les 5 tuiles disponibles pour le joueur actif dans le panneau.
 * 
 * @param renderer Le renderer SDL2
 * @param state Pointeur vers l'état du jeu
 * @param start_x Abscisse de départ
 * @param start_y Ordonnée de départ
 * @param cell_size Taille d'une cellule de tuile en pixels
 * @param selected_idx Index de la tuile actuellement sélectionnée (0-4, ou -1)
 */
void draw_player_tiles(SDL_Renderer *renderer, const GameState *state, int start_x, int start_y, int cell_size, int selected_idx);

/**
 * @brief Dessine la prévisualisation de la tuile survolée sur le plateau.
 * 
 * @param renderer Le renderer SDL2
 * @param state Pointeur vers l'état du jeu
 * @param tile La tuile à prévisualiser
 * @param grid_x Abscisse de la grille
 * @param grid_y Ordonnée de la grille
 * @param cell_size Taille d'une cellule de la grille
 * @param hover_row Ligne survolée
 * @param hover_col Colonne survolée
 * @param align_char_r Ligne du caractère de la tuile aligné
 * @param align_char_c Colonne du caractère de la tuile aligné
 */
void draw_placement_preview(SDL_Renderer *renderer, const GameState *state, Tile tile, 
                             int grid_x, int grid_y, int cell_size, 
                             int hover_row, int hover_col, 
                             int align_char_r, int align_char_c);

/**
 * @brief Écran d'affichage des règles du jeu.
 */
void draw_rules_screen(SDL_Renderer *renderer, Button *back_btn, int mx, int my);

#endif // GUI_H
