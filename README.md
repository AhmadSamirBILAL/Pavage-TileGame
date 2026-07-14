# Jeu de Pavage en C (TileGame)

[English Version Below](#english-version)

## Description (Français)

Ce projet est une implémentation moderne, modulaire et colorée en langage **C** d'un jeu de pavage 2D. Conçu à l'origine à l'UTBM (Université de Technologie de Belfort-Montbéliard) pour le cours **IF2B**, ce dépôt présente une version entièrement refactorisée, corrigée de ses bogues historiques, et optimisée avec des fonctionnalités avancées pour le console.

### Règles du Jeu
Le but du jeu est de remplir une grille en 2D à l'aide de tuiles aléatoires de dimension 3x3.
- **Modes** : Se joue en mode **1 joueur** (Solo, poser un maximum de tuiles) ou **2 joueurs** (Duel, poser plus de tuiles que son adversaire).
- **Difficulté** :
  - **Facile** : Chaque tuile générée contient 1 lettre et 1 à 3 chiffres.
  - **Difficile** : Chaque tuile générée contient 2 lettres et 2 à 4 chiffres.
- **Mécanique de placement** :
  - La première tuile de chaque joueur peut être placée librement sur la grille.
  - Par la suite, les lettres des tuiles ne peuvent être placées **que sur des cases contenant déjà des numéros**. Les tuiles peuvent déborder de la grille (les parties extérieures sont ignorées).
  - Les lettres écrasent et remplacent les chiffres de la grille.
  - Les chiffres s'additionnent entre eux.
- **Spécificités du mode Duel (2 joueurs)** :
  - Le Joueur 1 possède des chiffres positifs (+1 à +3) et les lettres A/B.
  - Le Joueur 2 possède des chiffres négatifs (-1 à -3) et les lettres X/Y.
  - Si la somme des chiffres sur une case atteint **0**, cette case devient neutre (valeur 0) et **aucun joueur ne peut plus y poser de lettre**.
  - Si un joueur est bloqué ou abandonne, l'autre joueur continue de jouer. La partie se termine quand les deux joueurs sont bloqués ou déclarent forfait. Le vainqueur est celui qui possède le plus grand nombre de ses lettres sur la grille.

### Fonctionnalités
- **Architecture modulaire** en C11.
- **Interface console enrichie** avec des couleurs ANSI dynamiques et cadres Unicode pour une lisibilité parfaite.
- **Sauvegarde et chargement** complets et robustes au format CSV.
- **Détection intelligente de fin de partie** calculant à chaque tour si au moins un mouvement valide est possible avec le jeu de tuiles en main.
- **Gestion des saisies sécurisée** évitant les boucles infinies ou plantages en cas de saisie incorrecte.

---

## English Version

This project is a modern, modular, and colored **C** implementation of a 2D tile-matching puzzle game, refactored from an original undergraduate project at UTBM.

### Game Rules
The goal is to pave a 2D grid using 3x3 tiles.
- **Modes**: Play in **1-player** mode (Solo, place as many tiles as possible) or **2-player** mode (Duel, place more tiles than the opponent).
- **Difficulty**:
  - **Easy**: Tiles contain 1 letter and 1 to 3 numbers.
  - **Difficult**: Tiles contain 2 letters and 2 to 4 numbers.
- **Tile Placement**:
  - The first tile of each player can be placed anywhere.
  - Subsequent tiles' letters must land **only on grid cells containing numbers**.
  - Letters replace numbers. Numbers add up.
- **Duel Mode Specifics (2 players)**:
  - Player 1 uses positive numbers (+1 to +3) and letters A/B.
  - Player 2 uses negative numbers (-1 to -3) and letters X/Y.
  - If a cell's number sum reaches **0**, it becomes blocked: **no player can place a character on it**.
  - If a player is blocked, the other can continue playing. The game ends when both players are blocked or forfeit. The winner is the player with the most characters on the grid.

### Features
- **Modular Architecture** in C11.
- **Rich Console Interface** using dynamic ANSI colors and clean Unicode frames.
- **Robust Persistence**: Full game saving and loading via structured CSV format.
- **Smart End-Game Detection**: Computes valid possible placements at each turn.
- **Safe Inputs**: Secure validation preventing loops/crashes on malformed inputs.

---

## Structure du Code / Project Architecture

- [types.h](types.h) : Structures de données communes (`Cell`, `Tile`, `GameState`).
- [tile.h](tile.h) / [tile.c](tile.c) : Génération de tuiles et affichage horizontal.
- [grid.h](grid.h) / [grid.c](grid.c) : Allocation de grille, affichage ANSI, et règles de validation de placement.
- [save.h](save.h) / [save.c](save.c) : Enregistrement et chargement CSV.
- [game.h](game.c) / [game.c](game.c) : Boucle de jeu, menu principal et logique des tours.
- [main.c](main.c) : Point d'entrée.

---

## Compilation

### Prérequis / Prerequisites
- Un compilateur C (GCC, Clang, MSVC)
- CMake (version 3.20 ou supérieure)

### Instructions
```bash
# 1. Créer le répertoire de compilation
mkdir build
cd build

# 2. Configurer le projet avec CMake
cmake ..

# 3. Compiler le projet
# Sous Windows (avec MinGW) :
mingw32-make
# Sous Linux / macOS :
make
```

Exécutez ensuite l'exécutable généré `TileGame` pour lancer le jeu !
