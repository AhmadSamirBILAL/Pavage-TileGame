#ifndef GAME_H
#define GAME_H

#include "types.h"

// Définition des différents écrans du jeu
typedef enum {
    SCREEN_MENU,       // Écran d'accueil
    SCREEN_SETUP,      // Configuration (lignes, colonnes, difficulté, mode)
    SCREEN_GAMEPLAY,   // Partie en cours
    SCREEN_RULES,      // Règles du jeu
    SCREEN_GAMEOVER    // Fin de partie (gagnant, scores)
} ScreenState;

/**
 * @brief Structure regroupant toutes les données de l'application graphique.
 */
typedef struct {
    GameState state;                ///< État logique du jeu
    ScreenState screen;             ///< Écran actuellement affiché
    int selected_tile_idx;          ///< Index de la tuile sélectionnée (0-4) ou -1
    int align_char_r;               ///< Ligne du caractère de la tuile à aligner (0-2)
    int align_char_c;               ///< Colonne du caractère de la tuile à aligner (0-2)

    // Variables de configuration temporaires
    int setup_mode;                 ///< 1 (Solo) ou 2 (Duel)
    int setup_difficulty;           ///< 1 (Facile) ou 2 (Difficile)
    int setup_rows;                 ///< Nombre de lignes choisi
    int setup_cols;                 ///< Nombre de colonnes choisi

    // Système de notification temporaire
    char status_message[64];        ///< Message affiché à l'écran (ex: "Partie sauvegardée !")
    unsigned int status_message_timer; ///< Temps (ms) de disparition du message
    
    int running;                    ///< Booléen (1/0) contrôlant la boucle événementielle
} AppState;

/**
 * @brief Fonction principale lançant la GUI SDL2.
 * 
 * Initialise la SDL, crée la fenêtre, le renderer et lance la boucle de messages.
 * 
 * @return int 0 si succès, 1 si erreur d'initialisation
 */
int run_game_gui();

/**
 * @brief Teste si un joueur a encore des coups possibles.
 * 
 * Même signature que la version console.
 */
int player_has_valid_moves(const GameState *state, int player);

/**
 * @brief Teste si la partie est terminée.
 */
int check_game_over(const GameState *state);

#endif // GAME_H
