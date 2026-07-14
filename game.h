#ifndef GAME_H
#define GAME_H

#include "types.h"

/**
 * @brief Lance le menu principal du jeu de Pavage.
 * 
 * Affiche le choix entre démarrer une nouvelle partie, reprendre une sauvegarde
 * ou quitter le jeu.
 */
void run_menu();

/**
 * @brief Configure et démarre une nouvelle partie de jeu.
 * 
 * Demande au joueur le mode de jeu (1 ou 2 joueurs), la difficulté (Facile ou Difficile)
 * et les dimensions de la grille (lignes >= 3, colonnes >= 6).
 * Génère ensuite les tuiles initiales et effectue le tirage au sort si nécessaire.
 * 
 * @param state Pointeur vers la structure GameState à initialiser
 */
void start_new_game(GameState *state);

/**
 * @brief Charge une partie à partir du fichier de sauvegarde et lance la boucle de jeu.
 * 
 * @param state Pointeur vers la structure GameState à charger
 */
void resume_saved_game(GameState *state);

/**
 * @brief Lance la boucle de jeu principale gérant les tours des joueurs.
 * 
 * Gère l'affichage de la grille, des tuiles, la saisie des choix d'actions (poser,
 * abandonner, sauvegarder) et contrôle la validité des coups.
 * 
 * @param state Pointeur vers l'état actuel de la partie
 */
void play_game(GameState *state);

/**
 * @brief Vérifie si la partie est terminée.
 * 
 * @param state Pointeur vers l'état du jeu
 * @return int 1 si le jeu est terminé, 0 sinon
 */
int check_game_over(const GameState *state);

/**
 * @brief Vérifie si un joueur possède encore au moins un coup valide sur la grille.
 * 
 * Utile pour savoir s'il est bloqué sans avoir besoin d'abandonner manuellement.
 * 
 * @param state Pointeur vers l'état du jeu
 * @param player Numéro du joueur à tester (1 ou 2)
 * @return int 1 si le joueur a au moins un coup possible, 0 s'il est bloqué
 */
int player_has_valid_moves(const GameState *state, int player);

#endif // GAME_H
