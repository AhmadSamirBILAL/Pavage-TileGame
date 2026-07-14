#include "game.h"
#include "tile.h"
#include "grid.h"
#include "save.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/**
 * @brief Vide le tampon d'entrée standard pour éviter les boucles infinies en cas de saisie invalide.
 */
static void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/**
 * @brief Lit un entier de manière sécurisée.
 */
static int read_int(int *value) {
    if (scanf("%d", value) != 1) {
        clear_input_buffer();
        return 0;
    }
    clear_input_buffer();
    return 1;
}

/**
 * @brief Lit un caractère de manière sécurisée.
 */
static int read_char(char *value) {
    if (scanf(" %c", value) != 1) {
        clear_input_buffer();
        return 0;
    }
    clear_input_buffer();
    return 1;
}

void run_menu() {
    GameState state;
    state.grid = NULL; // Sécurité
    int choice;

    while (1) {
        printf("\n\033[1;32m=== JEU DE PAVAGE ===\033[0m\n");
        printf("1. Démarrer une nouvelle partie\n");
        printf("2. Reprendre la partie sauvegardée\n");
        printf("3. Quitter\n");
        printf("Votre choix : ");

        if (!read_int(&choice)) {
            printf("\033[1;31mChoix invalide. Veuillez entrer un nombre.\033[0m\n");
            continue;
        }

        if (choice == 1) {
            start_new_game(&state);
            play_game(&state);
            free_grid(&state);
        } else if (choice == 2) {
            resume_saved_game(&state);
        } else if (choice == 3) {
            printf("Au revoir !\n");
            break;
        } else {
            printf("\033[1;31mChoix invalide. Entrez 1, 2 ou 3.\033[0m\n");
        }
    }
}

void start_new_game(GameState *state) {
    state->grid = NULL;
    state->player1_abandoned = 0;
    state->player2_abandoned = 0;
    state->player1_first_tile = 1;
    state->player2_first_tile = 1;
    state->turn = 0;
    state->score1 = 0;
    state->score2 = 0;

    // 1. Choix du mode de jeu
    do {
        printf("\nChoisissez le mode de jeu :\n");
        printf("1. Mode 1 joueur (Solo)\n");
        printf("2. Mode 2 joueurs (Duel)\n");
        printf("Votre choix : ");
        if (!read_int(&state->mode) || (state->mode != 1 && state->mode != 2)) {
            printf("\033[1;31mChoix incorrect. Veuillez saisir 1 ou 2.\033[0m\n");
            state->mode = 0;
        }
    } while (state->mode == 0);

    // 2. Choix de la difficulté
    do {
        printf("\nChoisissez le niveau de difficulté :\n");
        printf("1. Facile (1 caractère, 1-3 chiffres)\n");
        printf("2. Difficile (2 caractères, 2-4 chiffres)\n");
        printf("Votre choix : ");
        if (!read_int(&state->difficulty) || (state->difficulty != 1 && state->difficulty != 2)) {
            printf("\033[1;31mChoix incorrect. Veuillez saisir 1 ou 2.\033[0m\n");
            state->difficulty = 0;
        }
    } while (state->difficulty == 0);

    // 3. Choix des dimensions de la grille
    do {
        printf("\nEntrez le nombre de lignes de la grille (>= 3) : ");
        read_int(&state->rows);
        printf("Entrez le nombre de colonnes de la grille (>= 6) : ");
        read_int(&state->cols);
        if (state->rows < 3 || state->cols < 6) {
            printf("\033[1;31mDimensions invalides. Le plateau doit faire au moins 3 lignes et 6 colonnes.\033[0m\n");
        }
    } while (state->rows < 3 || state->cols < 6);

    // Initialisation de la grille
    initialize_grid(state);

    // 4. Génération des tuiles de départ
    for (int i = 0; i < 5; i++) {
        state->player1_tiles[i] = generate_tile(state->difficulty, 1, state->mode);
    }
    if (state->mode == 2) {
        for (int i = 0; i < 5; i++) {
            state->player2_tiles[i] = generate_tile(state->difficulty, 2, state->mode);
        }
        // Tirage au sort du joueur qui commence
        state->player_turn = (rand() % 2) + 1;
        printf("\n\033[1;33mLe tirage au sort a désigné le Joueur %d pour commencer la partie !\033[0m\n", state->player_turn);
    } else {
        state->player_turn = 1;
    }
}

void resume_saved_game(GameState *state) {
    if (load_game(state, "savegame.csv")) {
        printf("\n\033[1;32mPartie chargée avec succès !\033[0m\n");
        play_game(state);
        free_grid(state);
    } else {
        printf("\033[1;31mAucune partie sauvegardée trouvée sous 'savegame.csv'.\033[0m\n");
    }
}

int player_has_valid_moves(const GameState *state, int player) {
    if (player == 1 && state->player1_abandoned) return 0;
    if (player == 2 && state->player2_abandoned) return 0;

    const Tile *tiles = (player == 1) ? state->player1_tiles : state->player2_tiles;

    // Teste chacune des 5 tuiles
    for (int t = 0; t < 5; t++) {
        Tile tile = tiles[t];
        // Pour chaque case de la tuile
        for (int tr = 0; tr < 3; tr++) {
            for (int tc = 0; tc < 3; tc++) {
                // Si la cellule contient un caractère, on essaie de l'aligner avec chaque case de la grille
                if (tile.pattern[tr][tc].type == CELL_CHAR) {
                    for (int gr = 0; gr < state->rows; gr++) {
                        for (int gc = 0; gc < state->cols; gc++) {
                            int start_row = gr - tr;
                            int start_col = gc - tc;
                            if (is_valid_placement(state, tile, start_row, start_col, player)) {
                                return 1; // Un coup valide a été trouvé !
                            }
                        }
                    }
                }
            }
        }
    }
    return 0; // Aucun coup possible
}

int check_game_over(const GameState *state) {
    if (state->mode == 1) {
        // En mode solo
        if (state->player1_abandoned) {
            return 1;
        }
        if (!player_has_valid_moves(state, 1)) {
            printf("\n\033[1;31mPlus aucun coup n'est possible avec vos tuiles disponibles. La partie est bloquée.\033[0m\n");
            return 1;
        }
        return 0;
    } else {
        // En mode duo
        int p1_can_play = !state->player1_abandoned && player_has_valid_moves(state, 1);
        int p2_can_play = !state->player2_abandoned && player_has_valid_moves(state, 2);
        
        if (!p1_can_play && !p2_can_play) {
            printf("\n\033[1;31mLes deux joueurs sont bloqués ou ont abandonné. Fin du jeu.\033[0m\n");
            return 1;
        }
        return 0;
    }
}

void play_game(GameState *state) {
    while (!check_game_over(state)) {
        // Si en mode 2 joueurs, on vérifie si le joueur actif est bloqué ou a abandonné
        if (state->mode == 2) {
            int active_abandoned = (state->player_turn == 1) ? state->player1_abandoned : state->player2_abandoned;
            if (active_abandoned || !player_has_valid_moves(state, state->player_turn)) {
                printf("\n\033[1;33mLe Joueur %d est bloqué ou a abandonné. Son tour est passé !\033[0m\n", state->player_turn);
                
                // On passe le tour
                state->player_turn = (state->player_turn == 1) ? 2 : 1;
                if (state->player_turn == 1) {
                    state->turn++;
                }
                continue;
            }
        }

        // Affichage des informations du tour
        printf("\n\033[1;34m====================================================\033[0m\n");
        printf("\033[1;32mTour %d\033[0m | ", state->turn + 1);
        if (state->mode == 2) {
            printf("\033[1;33mC'est au tour du Joueur %d\033[0m\n", state->player_turn);
        } else {
            printf("\033[1;32mMode Solo\033[0m | Score : %d tuiles posées\n", state->score1);
        }
        printf("\033[1;34m====================================================\033[0m\n");

        print_grid(state);
        print_tiles(state);

        printf("Actions possibles :\n");
        printf("1. Poser une pièce\n");
        printf("2. Abandonner la partie\n");
        printf("3. Sauvegarder la partie\n");
        printf("Votre choix : ");

        int action;
        if (!read_int(&action)) {
            printf("\033[1;31mSaisie incorrecte. Veuillez entrer 1, 2 ou 3.\033[0m\n");
            continue;
        }

        if (action == 1) {
            // Poser une pièce
            printf("Choisissez la tuile à poser (1 à 5) : ");
            int tile_choice;
            if (!read_int(&tile_choice) || tile_choice < 1 || tile_choice > 5) {
                printf("\033[1;31mNuméro de tuile invalide (choisir entre 1 et 5).\033[0m\n");
                continue;
            }

            Tile selected_tile = (state->player_turn == 1) ? state->player1_tiles[tile_choice - 1] : state->player2_tiles[tile_choice - 1];

            // Recherche des caractères présents dans la tuile
            char char_letters[2] = {0};
            int char_rows[2] = {0};
            int char_cols[2] = {0};
            int char_count = 0;

            for (int tr = 0; tr < 3; tr++) {
                for (int tc = 0; tc < 3; tc++) {
                    if (selected_tile.pattern[tr][tc].type == CELL_CHAR) {
                        char_letters[char_count] = selected_tile.pattern[tr][tc].letter;
                        char_rows[char_count] = tr;
                        char_cols[char_count] = tc;
                        char_count++;
                    }
                }
            }

            int selected_char_idx = 0;
            if (char_count > 1) {
                // Plus d'un caractère, demande à l'utilisateur lequel aligner
                char target_letter = 0;
                int match = 0;
                do {
                    printf("Votre tuile contient plusieurs caractères : ");
                    for (int i = 0; i < char_count; i++) {
                        printf("'%c' ", char_letters[i]);
                    }
                    printf("\nQuel caractère souhaitez-vous aligner sur le plateau ? : ");
                    read_char(&target_letter);

                    for (int i = 0; i < char_count; i++) {
                        if (char_letters[i] == target_letter) {
                            selected_char_idx = i;
                            match = 1;
                            break;
                        }
                    }
                    if (!match) {
                        printf("\033[1;31mLe caractère saisi ne fait pas partie de la tuile.\033[0m\n");
                    }
                } while (!match);
            }

            char align_char = char_letters[selected_char_idx];
            printf("À quelle ligne et à quelle colonne souhaitez-vous placer le caractère '%c' sur la grille ? (ex: 2 4) : ", align_char);
            int target_row, target_col;
            if (scanf("%d %d", &target_row, &target_col) != 2) {
                clear_input_buffer();
                printf("\033[1;31mCoordonnées incorrectes. Retour au menu du tour.\033[0m\n");
                continue;
            }
            clear_input_buffer();

            // Calcul du décalage (offset)
            int start_row = target_row - char_rows[selected_char_idx];
            int start_col = target_col - char_cols[selected_char_idx];

            if (place_tile(state, selected_tile, start_row, start_col, state->player_turn)) {
                printf("\033[1;32mTuile posée avec succès !\033[0m\n");
                
                // Remplacement de la tuile consommée par une nouvelle
                if (state->player_turn == 1) {
                    state->player1_tiles[tile_choice - 1] = generate_tile(state->difficulty, 1, state->mode);
                    if (state->mode == 1) {
                        state->score1++; // En solo, le score est le nombre de tuiles posées
                    }
                } else {
                    state->player2_tiles[tile_choice - 1] = generate_tile(state->difficulty, 2, state->mode);
                }

                // Changement de tour
                if (state->mode == 2) {
                    state->player_turn = (state->player_turn == 1) ? 2 : 1;
                    if (state->player_turn == 1) {
                        state->turn++;
                    }
                } else {
                    state->turn++;
                }
            } else {
                printf("\033[1;31mPlacement INVALIDE selon les règles de placement ! Retour au menu.\033[0m\n");
            }
        } else if (action == 2) {
            // Abandonner
            printf("Êtes-vous sûr de vouloir abandonner ? (o/n) : ");
            char confirm;
            read_char(&confirm);
            if (confirm == 'o' || confirm == 'O' || confirm == 'y' || confirm == 'Y') {
                if (state->mode == 1) {
                    state->player1_abandoned = 1;
                } else {
                    if (state->player_turn == 1) {
                        state->player1_abandoned = 1;
                        printf("\033[1;33mLe Joueur 1 a déclaré forfait.\033[0m\n");
                    } else {
                        state->player2_abandoned = 1;
                        printf("\033[1;33mLe Joueur 2 a déclaré forfait.\033[0m\n");
                    }
                    // Changement de joueur
                    state->player_turn = (state->player_turn == 1) ? 2 : 1;
                    if (state->player_turn == 1) {
                        state->turn++;
                    }
                }
            }
        } else if (action == 3) {
            // Sauvegarder
            if (save_game(state, "savegame.csv")) {
                printf("\033[1;32mLa partie a été sauvegardée avec succès dans 'savegame.csv' !\033[0m\n");
            } else {
                printf("\033[1;31mErreur lors de la sauvegarde du fichier.\033[0m\n");
            }
        } else {
            printf("\033[1;31mAction incorrecte.\033[0m\n");
        }
    }

    // Fin de la partie, calcul des résultats
    printf("\n\033[1;31m====================================================\033[0m\n");
    printf("\033[1;31m                  FIN DE LA PARTIE                  \033[0m\n");
    printf("\033[1;31m====================================================\033[0m\n");
    print_grid(state);

    if (state->mode == 1) {
        printf("\n\033[1;32mPartie terminée en mode Solo !\033[0m\n");
        printf("Score final : \033[1;33m%d tuiles posées\033[0m en \033[1;33m%d tours\033[0m.\n", state->score1, state->turn);
    } else {
        printf("\n\033[1;32mPartie terminée en mode Duo !\033[0m\n");
        
        // Comptage des caractères de chaque joueur présents sur la grille
        int count1 = 0;
        int count2 = 0;
        for (int r = 0; r < state->rows; r++) {
            for (int c = 0; c < state->cols; c++) {
                if (state->grid[r][c].type == CELL_CHAR) {
                    char letter = state->grid[r][c].letter;
                    if (letter == 'A' || letter == 'B') {
                        count1++;
                    } else if (letter == 'X' || letter == 'Y') {
                        count2++;
                    }
                }
            }
        }

        printf("Résultats :\n");
        printf("- Joueur 1 (Caractères A/B) : \033[1;36m%d cellules\033[0m\n", count1);
        printf("- Joueur 2 (Caractères X/Y) : \033[1;35m%d cellules\033[0m\n", count2);

        if (count1 > count2) {
            printf("\n\033[1;32mFélicitations au JOUEUR 1 qui remporte la partie !\033[0m\n");
        } else if (count2 > count1) {
            printf("\n\033[1;32mFélicitations au JOUEUR 2 qui remporte la partie !\033[0m\n");
        } else {
            printf("\n\033[1;33mMatch nul ! Les deux joueurs ont le même nombre de caractères.\033[0m\n");
        }
    }
}
