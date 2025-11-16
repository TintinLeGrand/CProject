//
// Created by Ethan Le Neindre on 16/11/2025.
//

#ifndef CPROJECT_TERMINAL_DISPLAY_H
#define CPROJECT_TERMINAL_DISPLAY_H

#include "../entities/cellEntity.h"
#include "../entities/gameEntity.h"

void clear_screen();
void display_labyrinth(Cell **labyrinth, int height, int width);

#endif //CPROJECT_TERMINAL_DISPLAY_H
