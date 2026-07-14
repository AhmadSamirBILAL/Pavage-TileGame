# Pavage Tile Game - SDL2 Graphical Implementation

A polished, fully interactive 2D graphical C implementation of a tile-matching puzzle game using the **SDL2** library. Originally conceived as a coursework project at UTBM (Belfort-Montbéliard University of Technology, France) for the **IF2B** course, this repository showcases a refactored, robust, and production-grade implementation tailored for engineering portfolios.

---

## Game Rules

The goal of the game is to pave a 2D board using 3x3 tiles.
* **Game Modes**: Play in **Solo** mode (place as many tiles as possible) or **Duel** mode (2 players, place more letters than your opponent).
* **Difficulty Modes**:
  * **Easy**: Tiles contain 1 letter and 1 to 3 numbers.
  * **Difficult**: Tiles contain 2 letters and 2 to 4 numbers.
* **Placement Constraints**:
  * The first tile of each player can be placed anywhere.
  * Subsequent tiles must be placed such that their letters land **only on grid cells that already contain numbers**.
  * Letters replace numbers on the grid. Numbers from the tile add up to numbers on the grid.
* **Duel Mode Specifics (2 players)**:
  * Player 1 uses positive numbers (+1 to +3) and letters A/B.
  * Player 2 uses negative numbers (-1 to -3) and letters X/Y.
  * If a cell's number sum reaches **exactly 0**, it is neutralized and **blocked** (neither player can place characters on it).
  * If a player is blocked, their turn is skipped. The game ends when both players are blocked or forfeit. The player with the most characters on the board wins.

---

## Features

* **English-based UI**: Fully translated interface, menus, notifications, and code comments to match international professional standards.
* **Visual How-to-Play Guide**: A dedicated tutorial screen displaying visual C-rendered diagrams illustrating tile definitions, valid/invalid placements, and blocked-cell arithmetic.
* **Mouse-driven Gameplay**: Full mouse integration (click tiles to select/configure, hover to project previews, click board to place).
* **Smart Hover Preview**: A translucent color-coded overlay mask (green for valid, red for invalid) showing tile validation in real-time as you hover over the grid.
* **Multiple Save Slots**: Support for 3 distinct save file slots (Slot 1, Slot 2, Slot 3) to manage multiple concurrent game sessions.
* **Active Player Glow Cards**: Distinct status panels showing scores, with a prominent yellow glowing outline highlighting the active player's profile card in Duel mode.
* **Self-Contained Font Engine**: Uses a lightweight, CPU-driven 5x7 matrix font renderer. No external `SDL_ttf` DLL dependencies are required, preventing DLL conflicts and ensuring instant compilation.
* **Portable Local Build**: Bundles the 64-bit MinGW SDL2 package. The `CMakeLists.txt` automatically configures search paths and copies the `SDL2.dll` to your build output folder.

---

## Repository Structure

* [types.h](types.h) : Shared game structures (`Cell`, `Tile`, `GameState`).
* [font.h](font.h) : 5x7 GLCD bitmap font data array.
* [gui.h](gui.h) / [gui.c](gui.c) : Core 2D drawing engine (grids, buttons, cards, visual rules, and custom text rendering).
* [grid.h](grid.h) / [grid.c](grid.c) : Validation logic, placement rules, and grid allocations.
* [tile.h](tile.h) / [tile.c](tile.c) : Tile generation for easy/hard difficulty and player color codes.
* [save.h](save.h) / [save.c](save.c) : CSV serialization and deserialization parsing.
* [game.h](game.h) / [game.c](game.c) : SDL2 event loop, screen state machine, and mouse coordinate click handlers.
* [main.c](main.c) : Entry point initializing the SDL window/renderer.
* [CMakeLists.txt](CMakeLists.txt) : Build settings.
* [.gitignore](.gitignore) : Ignores local DLLs, builds, and settings.

---

## Building and Running

### Prerequisites
* A C compiler (GCC/MinGW, Clang, or MSVC)
* CMake (version 3.20 or higher)

### Build Instructions
```bash
# 1. Create a build directory
mkdir build
cd build

# 2. Configure the project with CMake
cmake ..

# 3. Compile the executable
# On Windows (with MinGW):
mingw32-make
# On Linux / macOS:
make
```

Run the generated `TileGame` executable to play!
