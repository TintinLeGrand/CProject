//
// Created by Ethan Le Neindre on 16/10/2025.
//

#ifndef CPROJECT_GAME_H
#define CPROJECT_GAME_H

#include "../entities/cell.h"
#include "../entities/user.h"

#define TREASURE_POINTS 10
#define TRAP_POINTS -5

void launcher();
void open_lab(Cell ***labyrinth, int *length, int *width);
void free_lab(Cell **labyrinth, int length);
void save_labyrinth(Cell **labyrinth, int length, int width, char *filename, char *player_name);
int load_labyrinth(Cell ***labyrinth, int *length, int *width, char *filename, char *player_name);
void play(Cell **labyrinth, int length, int width, char *player_name, char *filename);
void contact();
void view_scores(char *filename);
void save_score(char *filename, char *player_name, int score);
void place_objects(Cell **labyrinth, int length, int width);

#endif //CPROJECT_GAME_H