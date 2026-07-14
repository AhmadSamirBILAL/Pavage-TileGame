cmake_minimum_required(VERSION 3.20)
project(TileGame C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Liste des fichiers sources du projet
set(SOURCES
    main.c
    game.c
    game.h
    grid.c
    grid.h
    tile.c
    tile.h
    save.c
    save.h
    types.h
)

# Création de la cible exécutable
add_executable(TileGame ${SOURCES})
