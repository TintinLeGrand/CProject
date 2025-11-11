//
// Created by Ethan Le Neindre on 16/10/2025.
//

#ifndef CPROJECT_SDL_DISPLAY_H
#define CPROJECT_SDL_DISPLAY_H

#include "../entities/cellEntity.h"
#include "../entities/gameEntity.h"

void init_sdl(Game *game);
void draw_game(Game* game, Cell** labyrinth, int length, int width);

#endif //CPROJECT_SDL_DISPLAY_H
