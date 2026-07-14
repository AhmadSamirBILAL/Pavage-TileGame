#include "game.h"
#include <stdlib.h>
#include <time.h>

int main() {
    // Initialisation du générateur de nombres aléatoires
    srand((unsigned int)time(NULL));

    // Exécution du menu de démarrage
    run_menu();

    return 0;
}
