#ifndef TYPES_H
#define TYPES_H

/**
 * @brief Type de cellule sur la grille ou dans une tuile.
 */
typedef enum {
    CELL_EMPTY,   ///< Cellule vide (représentée par '.')
    CELL_NUMBER,  ///< Cellule contenant un numéro (positif, négatif ou zéro)
    CELL_CHAR     ///< Cellule contenant un caractère alphabétique
} CellType;

/**
 * @brief Structure modélisant une cellule.
 */
typedef struct {
    CellType type;
    int value;    ///< Valeur numérique si type == CELL_NUMBER
    char letter;  ///< Caractère si type == CELL_CHAR
} Cell;

/**
 * @brief Structure modélisant une tuile 3x3.
 */
typedef struct {
    Cell pattern[3][3];
} Tile;

/**
 * @brief Structure modélisant l'état complet du jeu.
 */
typedef struct {
    Cell **grid;              ///< Grille dynamique 2D de cellules
    int rows;                 ///< Nombre de lignes de la grille
    int cols;                 ///< Nombre de colonnes de la grille
    Tile player1_tiles[5];    ///< Les 5 tuiles disponibles pour le joueur 1
    Tile player2_tiles[5];    ///< Les 5 tuiles disponibles pour le joueur 2
    int turn;                 ///< Compteur de tours complets du jeu
    int mode;                 ///< Mode de jeu : 1 pour 1 joueur, 2 pour 2 joueurs
    int difficulty;           ///< Difficulté : 1 pour Facile, 2 pour Difficile
    int player_turn;          ///< Joueur dont c'est le tour (1 ou 2)
    int score1;               ///< Nombre de tuiles posées (mode 1J) ou caractères restants (mode 2J)
    int score2;               ///< Caractères restants du joueur 2 (mode 2J)
    int player1_first_tile;   ///< Booléen (1/0) indiquant s'il s'agit du premier coup du Joueur 1
    int player2_first_tile;   ///< Booléen (1/0) indiquant s'il s'agit du premier coup du Joueur 2
    int player1_abandoned;    ///< Booléen (1/0) indiquant si le Joueur 1 a abandonné
    int player2_abandoned;    ///< Booléen (1/0) indiquant si le Joueur 2 a abandonné
} GameState;

#endif // TYPES_H
