//
// Created by GitHub Copilot on 16/11/2025.
//

#ifndef CPROJECT_ACTIONS_H
#define CPROJECT_ACTIONS_H

#include "../entities/cell.h"
#include "../entities/user.h"

typedef struct {
    int x;
    int y;
} Position;

Position find_player(Cell **labyrinth, int length, int width);
int move_player(Cell **labyrinth, int length, int width, Position *player_pos, char direction, Player *player);
char get_input();

#endif //CPROJECT_ACTIONS_H
