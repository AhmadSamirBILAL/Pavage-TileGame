cmake_minimum_required(VERSION 3.20)
project(TileGame C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Configuration de la recherche de la SDL2 dans notre répertoire local
set(SDL2_DIR "${CMAKE_SOURCE_DIR}/SDL2-2.30.5/x86_64-w64-mingw32/lib/cmake/SDL2")
find_package(SDL2 REQUIRED)
include_directories("${CMAKE_SOURCE_DIR}/SDL2-2.30.5/x86_64-w64-mingw32/include")

# Liste de tous les fichiers sources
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
    gui.c
    gui.h
    font.h
)

# Cible exécutable
add_executable(TileGame ${SOURCES})

# Liaison avec les cibles importées de la SDL2
target_link_libraries(TileGame PRIVATE SDL2::SDL2main SDL2::SDL2)

# Copie automatique de SDL2.dll vers le répertoire de sortie de l'exécutable (ex: build)
add_custom_command(TARGET TileGame POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    "${CMAKE_SOURCE_DIR}/SDL2-2.30.5/x86_64-w64-mingw32/bin/SDL2.dll"
    $<TARGET_FILE_DIR:TileGame>
)
