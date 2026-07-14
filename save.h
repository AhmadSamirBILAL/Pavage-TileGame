#ifndef SAVE_H
#define SAVE_H

#include "types.h"

/**
 * @brief Sauvegarde l'état actuel de la partie dans un fichier CSV.
 * 
 * Écrit de manière lisible la taille de grille, les scores, le joueur courant,
 * la grille complète (cases séparées par des virgules) et les 5 tuiles de chaque joueur.
 * 
 * @param state Pointeur vers l'état du jeu GameState
 * @param filename Nom du fichier de sauvegarde (ex: "savegame.csv")
 * @return int 1 si la sauvegarde a réussi, 0 sinon
 */
int save_game(const GameState *state, const char *filename);

/**
 * @brief Charge une partie sauvegardée depuis un fichier CSV.
 * 
 * Reconstruit la grille en allouant dynamiquement la mémoire nécessaire
 * et recharge toutes les données du jeu.
 * 
 * @param state Pointeur vers l'état du jeu à remplir
 * @param filename Nom du fichier de sauvegarde
 * @return int 1 si le chargement a réussi, 0 sinon (fichier introuvable ou invalide)
 */
int load_game(GameState *state, const char *filename);

/**
 * @brief Libère la mémoire allouée dynamiquement pour la grille.
 * 
 * @param state Pointeur vers l'état du jeu GameState
 */
void free_grid(GameState *state);

#endif // SAVE_H
