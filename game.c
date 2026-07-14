#include "game.h"
#include "tile.h"
#include "grid.h"
#include "save.h"
#include "gui.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Définitions de boutons statiques pour simplifier les allocations
static Button btn_menu_new = {380, 220, 200, 45, "Nouvelle Partie", {51, 65, 85, 255}, {6, 182, 212, 255}, {248, 250, 252, 255}, 0};
static Button btn_menu_load = {380, 280, 200, 45, "Reprendre", {51, 65, 85, 255}, {6, 182, 212, 255}, {248, 250, 252, 255}, 0};
static Button btn_menu_rules = {380, 340, 200, 45, "Regles", {51, 65, 85, 255}, {6, 182, 212, 255}, {248, 250, 252, 255}, 0};
static Button btn_menu_quit = {380, 400, 200, 45, "Quitter", {51, 65, 85, 255}, {239, 68, 68, 255}, {248, 250, 252, 255}, 0};

static Button btn_setup_mode1 = {320, 180, 150, 40, "1 Joueur", {51, 65, 85, 255}, {6, 182, 212, 255}, {248, 250, 252, 255}, 0};
static Button btn_setup_mode2 = {490, 180, 150, 40, "2 Joueurs", {51, 65, 85, 255}, {6, 182, 212, 255}, {248, 250, 252, 255}, 0};
static Button btn_setup_diff1 = {320, 250, 150, 40, "Facile", {51, 65, 85, 255}, {6, 182, 212, 255}, {248, 250, 252, 255}, 0};
static Button btn_setup_diff2 = {490, 250, 150, 40, "Difficile", {51, 65, 85, 255}, {6, 182, 212, 255}, {248, 250, 252, 255}, 0};

static Button btn_rows_minus = {430, 320, 30, 30, "-", {51, 65, 85, 255}, {6, 182, 212, 255}, {248, 250, 252, 255}, 0};
static Button btn_rows_plus = {500, 320, 30, 30, "+", {51, 65, 85, 255}, {6, 182, 212, 255}, {248, 250, 252, 255}, 0};
static Button btn_cols_minus = {430, 370, 30, 30, "-", {51, 65, 85, 255}, {6, 182, 212, 255}, {248, 250, 252, 255}, 0};
static Button btn_cols_plus = {500, 370, 30, 30, "+", {51, 65, 85, 255}, {6, 182, 212, 255}, {248, 250, 252, 255}, 0};

static Button btn_setup_start = {380, 460, 200, 50, "Demarrer !", {51, 65, 85, 255}, {34, 197, 94, 255}, {248, 250, 252, 255}, 0};
static Button btn_setup_back = {380, 530, 200, 45, "Retour", {51, 65, 85, 255}, {239, 68, 68, 255}, {248, 250, 252, 255}, 0};

static Button btn_rules_back = {380, 560, 200, 45, "Retour", {51, 65, 85, 255}, {6, 182, 212, 255}, {248, 250, 252, 255}, 0};

static Button btn_game_save = {710, 430, 200, 40, "Sauvegarder", {51, 65, 85, 255}, {34, 197, 94, 255}, {248, 250, 252, 255}, 0};
static Button btn_game_abandon = {710, 485, 200, 40, "Abandonner", {51, 65, 85, 255}, {239, 68, 68, 255}, {248, 250, 252, 255}, 0};
static Button btn_game_menu = {710, 540, 200, 40, "Menu Principal", {51, 65, 85, 255}, {6, 182, 212, 255}, {248, 250, 252, 255}, 0};

static Button btn_over_menu = {380, 450, 200, 50, "Menu Principal", {51, 65, 85, 255}, {6, 182, 212, 255}, {248, 250, 252, 255}, 0};

// Positionnement et dimensions pour le jeu
static const int GRID_CENTER_X = 350;
static const int GRID_CENTER_Y = 320;
static const int PANEL_X = 750;
static const int PANEL_TILES_Y = 60;
static const int TILE_CELL_SIZE = 18;

// Définitions de fonctions internes
static void set_status_message(AppState *app, const char *msg);
static void handle_menu_click(AppState *app, int mx, int my);
static void handle_setup_click(AppState *app, int mx, int my);
static void handle_gameplay_click(AppState *app, int mx, int my, int grid_x, int grid_y, int cell_size);
static void handle_gameover_click(AppState *app, int mx, int my);

int player_has_valid_moves(const GameState *state, int player) {
    if (player == 1 && state->player1_abandoned) return 0;
    if (player == 2 && state->player2_abandoned) return 0;

    const Tile *tiles = (player == 1) ? state->player1_tiles : state->player2_tiles;

    for (int t = 0; t < 5; t++) {
        Tile tile = tiles[t];
        for (int tr = 0; tr < 3; tr++) {
            for (int tc = 0; tc < 3; tc++) {
                if (tile.pattern[tr][tc].type == CELL_CHAR) {
                    for (int gr = 0; gr < state->rows; gr++) {
                        for (int gc = 0; gc < state->cols; gc++) {
                            int start_row = gr - tr;
                            int start_col = gc - tc;
                            if (is_valid_placement(state, tile, start_row, start_col, player)) {
                                return 1;
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}

int check_game_over(const GameState *state) {
    if (state->mode == 1) {
        if (state->player1_abandoned) return 1;
        return !player_has_valid_moves(state, 1);
    } else {
        int p1_can_play = !state->player1_abandoned && player_has_valid_moves(state, 1);
        int p2_can_play = !state->player2_abandoned && player_has_valid_moves(state, 2);
        return (!p1_can_play && !p2_can_play);
    }
}

static void set_status_message(AppState *app, const char *msg) {
    snprintf(app->status_message, sizeof(app->status_message), "%s", msg);
    app->status_message_timer = SDL_GetTicks() + 3000; // Affiche pendant 3 secondes
}

int run_game_gui() {
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS) < 0) {
        printf("Erreur lors de l'initialisation de la SDL: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window *window = SDL_CreateWindow(
        "Jeu de Pavage - UTBM IF2B P2024",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        960, 640,
        SDL_WINDOW_SHOWN
    );

    if (!window) {
        printf("Erreur de creation de la fenetre: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(
        window, -1,
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC
    );

    if (!renderer) {
        printf("Erreur de creation du renderer: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    AppState app;
    app.screen = SCREEN_MENU;
    app.selected_tile_idx = -1;
    app.align_char_r = 0;
    app.align_char_c = 0;
    app.setup_mode = 2; // Par défaut Duel
    app.setup_difficulty = 1; // Facile
    app.setup_rows = 6;
    app.setup_cols = 8;
    app.status_message[0] = '\0';
    app.status_message_timer = 0;
    app.running = 1;
    app.state.grid = NULL;

    while (app.running) {
        SDL_Event event;
        int mx = 0, my = 0;
        SDL_GetMouseState(&mx, &my);

        // Calcul dynamique de la taille de cellule pour la grille principale
        int cell_size = 50;
        if (app.state.grid != NULL) {
            int max_w = 480 / app.state.cols;
            int max_h = 420 / app.state.rows;
            cell_size = (max_w < max_h) ? max_w : max_h;
            if (cell_size < 20) cell_size = 20;
            if (cell_size > 60) cell_size = 60;
        }
        int grid_x = GRID_CENTER_X - (app.state.cols * cell_size) / 2;
        int grid_y = GRID_CENTER_Y - (app.state.rows * cell_size) / 2;

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                app.running = 0;
            } else if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT) {
                switch (app.screen) {
                    case SCREEN_MENU:
                        handle_menu_click(&app, mx, my);
                        break;
                    case SCREEN_SETUP:
                        handle_setup_click(&app, mx, my);
                        break;
                    case SCREEN_GAMEPLAY:
                        handle_gameplay_click(&app, mx, my, grid_x, grid_y, cell_size);
                        break;
                    case SCREEN_RULES:
                        if (is_button_clicked(&btn_rules_back, mx, my)) {
                            app.screen = SCREEN_MENU;
                        }
                        break;
                    case SCREEN_GAMEOVER:
                        handle_gameover_click(&app, mx, my);
                        break;
                }
            }
        }

        // Effacer l'écran
        SDL_SetRenderDrawColor(renderer, COLOR_BG.r, COLOR_BG.g, COLOR_BG.b, 255);
        SDL_RenderClear(renderer);

        // Rendu selon l'écran courant
        switch (app.screen) {
            case SCREEN_MENU:
                draw_string_centered(renderer, "PAVAGE - LE JEU DE TUILES", 480, 100, 3, COLOR_HIGHLIGHT);
                draw_string_centered(renderer, "Projet IF2B UTBM", 480, 140, 2, COLOR_TEXT_MUTED);
                draw_button(renderer, &btn_menu_new, mx, my);
                draw_button(renderer, &btn_menu_load, mx, my);
                draw_button(renderer, &btn_menu_rules, mx, my);
                draw_button(renderer, &btn_menu_quit, mx, my);
                break;

            case SCREEN_SETUP:
                draw_string_centered(renderer, "CONFIGURATION DE LA PARTIE", 480, 50, 3, COLOR_HIGHLIGHT);

                // Option : Mode de jeu
                draw_string(renderer, "Mode de jeu :", 150, 190, 2, COLOR_TEXT);
                btn_setup_mode1.bg_color = (app.setup_mode == 1) ? COLOR_P1 : COLOR_CELL_EMPTY;
                btn_setup_mode2.bg_color = (app.setup_mode == 2) ? COLOR_P2 : COLOR_CELL_EMPTY;
                draw_button(renderer, &btn_setup_mode1, mx, my);
                draw_button(renderer, &btn_setup_mode2, mx, my);

                // Option : Difficultée
                draw_string(renderer, "Difficulte :", 150, 260, 2, COLOR_TEXT);
                btn_setup_diff1.bg_color = (app.setup_difficulty == 1) ? COLOR_P1 : COLOR_CELL_EMPTY;
                btn_setup_diff2.bg_color = (app.setup_difficulty == 2) ? COLOR_P2 : COLOR_CELL_EMPTY;
                draw_button(renderer, &btn_setup_diff1, mx, my);
                draw_button(renderer, &btn_setup_diff2, mx, my);

                // Dimensions
                draw_string(renderer, "Dimensions de la grille :", 150, 345, 2, COLOR_TEXT);

                char rows_str[32];
                sprintf(rows_str, "Lignes :   %2d", app.setup_rows);
                draw_string(renderer, rows_str, 230, 325, 2, COLOR_TEXT);
                draw_button(renderer, &btn_rows_minus, mx, my);
                draw_button(renderer, &btn_rows_plus, mx, my);

                char cols_str[32];
                sprintf(cols_str, "Colonnes : %2d", app.setup_cols);
                draw_string(renderer, cols_str, 230, 375, 2, COLOR_TEXT);
                draw_button(renderer, &btn_cols_minus, mx, my);
                draw_button(renderer, &btn_cols_plus, mx, my);

                draw_button(renderer, &btn_setup_start, mx, my);
                draw_button(renderer, &btn_setup_back, mx, my);
                break;

            case SCREEN_RULES:
                draw_rules_screen(renderer, &btn_rules_back, mx, my);
                break;

            case SCREEN_GAMEPLAY:
                // Fond de panneau droit
                SDL_SetRenderDrawColor(renderer, COLOR_PANEL_BG.r, COLOR_PANEL_BG.g, COLOR_PANEL_BG.b, 255);
                SDL_Rect panel_rect = {680, 0, 280, 640};
                SDL_RenderFillRect(renderer, &panel_rect);
                SDL_SetRenderDrawColor(renderer, COLOR_BORDER.r, COLOR_BORDER.g, COLOR_BORDER.b, 255);
                SDL_RenderDrawLine(renderer, 680, 0, 680, 640);

                // Texte de statistiques
                draw_string(renderer, "STATISTIQUES", 710, 20, 2, COLOR_HIGHLIGHT);
                
                char turn_str[32];
                sprintf(turn_str, "Tour : %d", app.state.turn + 1);
                draw_string(renderer, turn_str, 710, 50, 2, COLOR_TEXT);

                if (app.state.mode == 2) {
                    char player_str[32];
                    sprintf(player_str, "Joueur actif : %d", app.state.player_turn);
                    SDL_Color active_color = (app.state.player_turn == 1) ? COLOR_P1 : COLOR_P2;
                    draw_string(renderer, player_str, 710, 80, 2, active_color);
                } else {
                    char score_str[32];
                    sprintf(score_str, "Tuiles : %d", app.state.score1);
                    draw_string(renderer, score_str, 710, 80, 2, COLOR_P1);
                }

                // Grille de jeu
                draw_grid(renderer, &app.state, grid_x, grid_y, cell_size);

                // Tuiles disponibles du joueur actif dans le panneau
                draw_player_tiles(renderer, &app.state, PANEL_X, PANEL_TILES_Y, TILE_CELL_SIZE, app.selected_tile_idx);

                // Boutons de contrôle
                draw_button(renderer, &btn_game_save, mx, my);
                draw_button(renderer, &btn_game_abandon, mx, my);
                draw_button(renderer, &btn_game_menu, mx, my);

                // Message de statut temporaire
                if (app.status_message[0] != '\0' && SDL_GetTicks() < app.status_message_timer) {
                    draw_string_centered(renderer, app.status_message, GRID_CENTER_X, 30, 2, COLOR_HIGHLIGHT);
                }

                // Prévisualisation du survol (si tuile sélectionnée)
                if (app.selected_tile_idx != -1) {
                    int hover_c = (mx - grid_x) / cell_size;
                    int hover_r = (my - grid_y) / cell_size;

                    // Si la souris survole une case valide de la grille
                    if (hover_c >= 0 && hover_c < app.state.cols && hover_r >= 0 && hover_r < app.state.rows) {
                        Tile t = (app.state.player_turn == 1) ? app.state.player1_tiles[app.selected_tile_idx] : app.state.player2_tiles[app.selected_tile_idx];
                        draw_placement_preview(renderer, &app.state, t, grid_x, grid_y, cell_size, 
                                               hover_r, hover_c, app.align_char_r, app.align_char_c);
                    }
                }
                break;

            case SCREEN_GAMEOVER:
                draw_string_centered(renderer, "PARTIE TERMINEE !", 480, 100, 4, COLOR_HIGHLIGHT);

                if (app.state.mode == 1) {
                    draw_string_centered(renderer, "Mode Solo", 480, 160, 2, COLOR_TEXT_MUTED);
                    char score_str[64];
                    sprintf(score_str, "Tuiles posees : %d", app.state.score1);
                    draw_string_centered(renderer, score_str, 480, 220, 3, COLOR_P1);
                } else {
                    draw_string_centered(renderer, "Mode Duel (2 Joueurs)", 480, 160, 2, COLOR_TEXT_MUTED);

                    // Recomptage final des scores
                    int count1 = 0, count2 = 0;
                    if (app.state.grid != NULL) {
                        for (int r = 0; r < app.state.rows; r++) {
                            for (int c = 0; c < app.state.cols; c++) {
                                if (app.state.grid[r][c].type == CELL_CHAR) {
                                    char l = app.state.grid[r][c].letter;
                                    if (l == 'A' || l == 'B') count1++;
                                    else if (l == 'X' || l == 'Y') count2++;
                                }
                            }
                        }
                    }

                    char res_str1[64];
                    sprintf(res_str1, "Joueur 1 (A/B) : %d lettres", count1);
                    draw_string_centered(renderer, res_str1, 480, 220, 2, COLOR_P1);

                    char res_str2[64];
                    sprintf(res_str2, "Joueur 2 (X/Y) : %d lettres", count2);
                    draw_string_centered(renderer, res_str2, 480, 260, 2, COLOR_P2);

                    if (count1 > count2) {
                        draw_string_centered(renderer, "VICTOIRE DU JOUEUR 1 !", 480, 340, 3, COLOR_P1);
                    } else if (count2 > count1) {
                        draw_string_centered(renderer, "VICTOIRE DU JOUEUR 2 !", 480, 340, 3, COLOR_P2);
                    } else {
                        draw_string_centered(renderer, "MATCH NUL !", 480, 340, 3, COLOR_ZERO);
                    }
                }

                draw_button(renderer, &btn_over_menu, mx, my);
                break;
        }

        SDL_RenderPresent(renderer);
        SDL_Delay(10); // Limite le CPU à ~100 FPS
    }

    // Libération de la mémoire
    free_grid(&app.state);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}

static void handle_menu_click(AppState *app, int mx, int my) {
    if (is_button_clicked(&btn_menu_new, mx, my)) {
        app->screen = SCREEN_SETUP;
    } else if (is_button_clicked(&btn_menu_load, mx, my)) {
        free_grid(&app->state);
        if (load_game(&app->state, "savegame.csv")) {
            app->screen = SCREEN_GAMEPLAY;
            app->selected_tile_idx = -1;
            set_status_message(app, "Partie chargee !");
        } else {
            set_status_message(app, "Echec du chargement !");
            // Pas de partie trouvée, afficher le message
            app->screen = SCREEN_MENU;
        }
    } else if (is_button_clicked(&btn_menu_rules, mx, my)) {
        app->screen = SCREEN_RULES;
    } else if (is_button_clicked(&btn_menu_quit, mx, my)) {
        app->running = 0;
    }
}

static void handle_setup_click(AppState *app, int mx, int my) {
    if (is_button_clicked(&btn_setup_mode1, mx, my)) {
        app->setup_mode = 1;
    } else if (is_button_clicked(&btn_setup_mode2, mx, my)) {
        app->setup_mode = 2;
    } else if (is_button_clicked(&btn_setup_diff1, mx, my)) {
        app->setup_difficulty = 1;
    } else if (is_button_clicked(&btn_setup_diff2, mx, my)) {
        app->setup_difficulty = 2;
    } else if (is_button_clicked(&btn_rows_minus, mx, my)) {
        if (app->setup_rows > 3) app->setup_rows--;
    } else if (is_button_clicked(&btn_rows_plus, mx, my)) {
        if (app->setup_rows < 15) app->setup_rows++;
    } else if (is_button_clicked(&btn_cols_minus, mx, my)) {
        if (app->setup_cols > 6) app->setup_cols--;
    } else if (is_button_clicked(&btn_cols_plus, mx, my)) {
        if (app->setup_cols < 20) app->setup_cols++;
    } else if (is_button_clicked(&btn_setup_back, mx, my)) {
        app->screen = SCREEN_MENU;
    } else if (is_button_clicked(&btn_setup_start, mx, my)) {
        // Démarrage de la partie
        free_grid(&app->state);
        app->state.mode = app->setup_mode;
        app->state.difficulty = app->setup_difficulty;
        app->state.rows = app->setup_rows;
        app->state.cols = app->setup_cols;
        app->state.turn = 0;
        app->state.score1 = 0;
        app->state.score2 = 0;
        app->state.player1_first_tile = 1;
        app->state.player2_first_tile = 1;
        app->state.player1_abandoned = 0;
        app->state.player2_abandoned = 0;

        initialize_grid(&app->state);

        for (int i = 0; i < 5; i++) {
            app->state.player1_tiles[i] = generate_tile(app->state.difficulty, 1, app->state.mode);
        }
        if (app->state.mode == 2) {
            for (int i = 0; i < 5; i++) {
                app->state.player2_tiles[i] = generate_tile(app->state.difficulty, 2, app->state.mode);
            }
            app->state.player_turn = (rand() % 2) + 1;
        } else {
            app->state.player_turn = 1;
        }

        app->selected_tile_idx = -1;
        app->screen = SCREEN_GAMEPLAY;
    }
}

static void handle_gameplay_click(AppState *app, int mx, int my, int grid_x, int grid_y, int cell_size) {
    // 1. Clic sur les boutons de contrôle
    if (is_button_clicked(&btn_game_save, mx, my)) {
        if (save_game(&app->state, "savegame.csv")) {
            set_status_message(app, "Partie sauvegardee !");
        } else {
            set_status_message(app, "Erreur de sauvegarde !");
        }
        return;
    }

    if (is_button_clicked(&btn_game_abandon, mx, my)) {
        if (app->state.mode == 1) {
            app->state.player1_abandoned = 1;
            app->screen = SCREEN_GAMEOVER;
        } else {
            if (app->state.player_turn == 1) {
                app->state.player1_abandoned = 1;
                set_status_message(app, "Joueur 1 declare forfait !");
            } else {
                app->state.player2_abandoned = 1;
                set_status_message(app, "Joueur 2 declare forfait !");
            }
            app->selected_tile_idx = -1;
            
            // Passer le tour
            app->state.player_turn = (app->state.player_turn == 1) ? 2 : 1;
            if (app->state.player_turn == 1) {
                app->state.turn++;
            }

            if (check_game_over(&app->state)) {
                app->screen = SCREEN_GAMEOVER;
            }
        }
        return;
    }

    if (is_button_clicked(&btn_game_menu, mx, my)) {
        app->screen = SCREEN_MENU;
        return;
    }

    // 2. Clic sur le panneau des tuiles
    const Tile *tiles = (app->state.player_turn == 1) ? app->state.player1_tiles : app->state.player2_tiles;
    int panel_h = 3 * TILE_CELL_SIZE + 16;
    int spacing = 15;

    for (int t = 0; t < 5; t++) {
        int tx = PANEL_X;
        int ty = PANEL_TILES_Y + t * (panel_h + spacing);

        // Détecter si clic sur cette tuile
        if (mx >= tx && mx < tx + 3 * TILE_CELL_SIZE && my >= ty && my < ty + 3 * TILE_CELL_SIZE) {
            int tr = (my - ty) / TILE_CELL_SIZE;
            int tc = (mx - tx) / TILE_CELL_SIZE;

            app->selected_tile_idx = t;
            // Si le joueur clique sur un caractère spécifique de sa tuile, on l'aligne
            if (tiles[t].pattern[tr][tc].type == CELL_CHAR) {
                app->align_char_r = tr;
                app->align_char_c = tc;
            } else {
                // Sinon on cherche par défaut la première lettre de la tuile
                for (int r = 0; r < 3; r++) {
                    for (int c = 0; c < 3; c++) {
                        if (tiles[t].pattern[r][c].type == CELL_CHAR) {
                            app->align_char_r = r;
                            app->align_char_c = c;
                            break;
                        }
                    }
                }
            }
            return;
        }
    }

    // 3. Clic sur la grille de jeu principale (pour poser la tuile sélectionnée)
    if (app->selected_tile_idx != -1) {
        int hover_c = (mx - grid_x) / cell_size;
        int hover_r = (my - grid_y) / cell_size;

        if (hover_c >= 0 && hover_c < app->state.cols && hover_r >= 0 && hover_r < app->state.rows) {
            Tile tile = tiles[app->selected_tile_idx];
            int start_row = hover_r - app->align_char_r;
            int start_col = hover_c - app->align_char_c;

            if (place_tile(&app->state, tile, start_row, start_col, app->state.player_turn)) {
                // Succès de pose
                if (app->state.player_turn == 1) {
                    app->state.player1_tiles[app->selected_tile_idx] = generate_tile(app->state.difficulty, 1, app->state.mode);
                    if (app->state.mode == 1) {
                        app->state.score1++;
                    }
                } else {
                    app->state.player2_tiles[app->selected_tile_idx] = generate_tile(app->state.difficulty, 2, app->state.mode);
                }

                app->selected_tile_idx = -1;

                // Changement de tour
                if (app->state.mode == 2) {
                    app->state.player_turn = (app->state.player_turn == 1) ? 2 : 1;
                    if (app->state.player_turn == 1) {
                        app->state.turn++;
                    }
                } else {
                    app->state.turn++;
                }

                // Vérification fin de partie
                if (check_game_over(&app->state)) {
                    app->screen = SCREEN_GAMEOVER;
                }
            } else {
                set_status_message(app, "Placement invalide !");
            }
        }
    }
}

static void handle_gameover_click(AppState *app, int mx, int my) {
    if (is_button_clicked(&btn_over_menu, mx, my)) {
        app->screen = SCREEN_MENU;
    }
}
