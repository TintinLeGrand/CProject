//
// Created by Ethan Le Neindre on 22/10/2025.
//

#ifndef CPROJECT_GAME_ENTITY_H
#define CPROJECT_GAME_ENTITY_H

#include "cellEntity.h"

typedef struct Game {
    Cell **labyrinth;
    int height;
    int width;
    int player_x;
    int player_y;
    int finished;
} Game;

#endif //CPROJECT_GAME_ENTITY_H