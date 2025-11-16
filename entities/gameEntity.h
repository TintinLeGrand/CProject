//
// Created by Ethan Le Neindre on 22/10/2025.
//

#ifndef CPROJECT_GAME_ENTITY_H
#define CPROJECT_GAME_ENTITY_H

#include <SDL2/SDL.h>
#include <SDL_render.h>
#include <SDL_video.h>

#include "cellEntity.h"

typedef struct Game {
    Cell **labyrinth;
    SDL_Window *window;
    SDL_Renderer *renderer;
    int finished;
} Game;

#endif //CPROJECT_GAME_ENTITY_H