#ifndef GRID_H
#define GRID_H

#include "types.h"

/**
 * @brief Initialise la grille de jeu dynamiquement.
 * 
 * Alloue la mémoire pour un tableau 2D de cellules de taille rows x cols
 * et initialise toutes les cellules à CELL_EMPTY.
 * 
 * @param state Pointeur vers l'état du jeu GameState
 */
void initialize_grid(GameState *state);

/**
 * @brief Affiche la grille de jeu dans la console.
 * 
 * L'affichage comprend :
 * - Un cadre dessiné avec des caractères de bordure Unicode (ex. ┌ ─ ┐ │ └ ┘)
 * - Des indices de lignes à gauche et de colonnes en bas pour faciliter la visée
 * - Des couleurs ANSI (Cyan pour Joueur 1/positifs, Magenta pour Joueur 2/négatifs, 
 *   Jaune pour la valeur 0, Gris pour le vide).
 * 
 * @param state Pointeur vers l'état du jeu GameState
 */
void print_grid(const GameState *state);

/**
 * @brief Vérifie si le placement d'une tuile à une coordonnée cible de coin supérieur gauche est valide.
 * 
 * @param state Pointeur vers l'état du jeu
 * @param tile La tuile à poser
 * @param start_row Ligne supérieure gauche sur la grille
 * @param start_col Colonne supérieure gauche sur la grille
 * @param player Numéro du joueur qui pose (1 ou 2)
 * @return int 1 si le placement est valide, 0 sinon
 */
int is_valid_placement(const GameState *state, Tile tile, int start_row, int start_col, int player);

/**
 * @brief Tente de poser une tuile sur la grille si le coup est autorisé.
 * 
 * Si le placement est valide :
 * - Les caractères de la tuile remplacent les cellules de la grille.
 * - Les nombres de la tuile s'additionnent aux nombres existants sur la grille (ou s'écrivent si vide).
 * - Les parties qui dépassent de la grille sont ignorées.
 * - Le drapeau "premier coup" du joueur est désactivé.
 * 
 * @param state Pointeur vers l'état du jeu
 * @param tile La tuile à poser
 * @param start_row Ligne supérieure gauche sur la grille
 * @param start_col Colonne supérieure gauche sur la grille
 * @param player Numéro du joueur qui pose (1 ou 2)
 * @return int 1 si posé avec succès, 0 si placement invalide
 */
int place_tile(GameState *state, Tile tile, int start_row, int start_col, int player);

#endif // GRID_H
