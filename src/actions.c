//
// Created by Ethan Le Neindre on 03/10/2025.
//

#include <stdio.h>
#include <conio.h>
#include "../settings/actions.h"
#include "../entities/cell.h"

Position find_player(Cell **labyrinth, int length, int width) {
    Position pos = {-1, -1};
    for (int i = 0; i < length; i++) {
        for (int j = 0; j < width; j++) {
            if (labyrinth[i][j].cell_content == PLAYER) {
                pos.x = j;
                pos.y = i;
                return pos;
            }
        }
    }
    return pos;
}

int move_player(Cell **labyrinth, int length, int width, Position *player_pos, char direction) {
    int new_x = player_pos->x;
    int new_y = player_pos->y;

    switch (direction) {
        case 'z':
        case 'Z':
            new_y--;
            break;
        case 's':
        case 'S':
            new_y++;
            break;
        case 'q':
        case 'Q':
            new_x--;
            break;
        case 'd':
        case 'D':
            new_x++;
            break;
        default:
            return 0;
    }

    if (new_x < 0 || new_x >= width || new_y < 0 || new_y >= length) {
        return 0;
    }

    Cell_Content content = labyrinth[new_y][new_x].cell_content;

    if (content == WALL) {
        return 0;
    }

    labyrinth[player_pos->y][player_pos->x].cell_content = VOID;
    labyrinth[new_y][new_x].cell_content = PLAYER;

    player_pos->x = new_x;
    player_pos->y = new_y;

    if (content == EXIT) {
        return 2;
    }

    return 1;
}

char get_input() {
    return getch();
}
