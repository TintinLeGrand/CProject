//
// Created by Ethan Le Neindre on 16/10/2025.
//

#ifndef CPROJECT_GAME_H
#define CPROJECT_GAME_H

#include "../entities/cell.h"

void launcher();

void open_lab(Cell ***labyrinth, int *length, int *width);

void free_lab(Cell **labyrinth, int length);

void save_labyrinth(Cell **labyrinth, int length, int width, char *filename, char *player_name);

int load_labyrinth(Cell ***labyrinth, int *length, int *width, char *filename, char *player_name);

void play(Cell **labyrinth, int length, int width);

void contact();

#endif //CPROJECT_GAME_H