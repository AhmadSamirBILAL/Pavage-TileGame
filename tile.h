#ifndef TILE_H
#define TILE_H

#include "types.h"

/**
 * @brief Génère une tuile 3x3 aléatoire pour un joueur donné.
 * 
 * En mode Facile : 1 caractère, entre 1 et 3 chiffres.
 * En mode Difficile : 2 caractères, entre 2 et 4 chiffres.
 * 
 * Pour le joueur 1 (ou mode 1 joueur) :
 * - Les chiffres sont positifs (+1 à +3).
 * - En mode 1J (mode == 1), les lettres sont aléatoires et distinctes.
 * - En mode 2J (mode == 2), les lettres sont 'A' (et 'B' en difficile).
 * 
 * Pour le joueur 2 (mode 2 joueurs) :
 * - Les chiffres sont négatifs (-1 à -3).
 * - Les lettres sont 'X' (et 'Y' en difficile).
 * 
 * @param difficulty 1 pour Facile, 2 pour Difficile
 * @param player 1 pour Joueur 1, 2 pour Joueur 2
 * @param mode 1 pour 1 Joueur, 2 pour 2 Joueurs
 * @return Tile La tuile générée
 */
Tile generate_tile(int difficulty, int player, int mode);

/**
 * @brief Affiche les 5 tuiles disponibles pour le joueur actif côte à côte.
 * 
 * L'affichage est en couleurs ANSI pour mettre en valeur les différents éléments
 * (Bleu/Cyan pour le Joueur 1, Rouge/Magenta pour le Joueur 2).
 * 
 * @param state Pointeur vers l'état du jeu GameState
 */
void print_tiles(const GameState *state);

#endif // TILE_H
