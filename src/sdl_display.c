//
// Created by Ethan Le Neindre on 16/10/2025.
//

#include <SDL2/SDL.h>
#include <stdio.h>

#include "sdl_display.h"

#define CELL_SIZE 30
#define WINDOW_PADDING 50

/* SDL_Window *init_windows() {
    return SDL_CreateWindow("Labyrinth", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 920, 440,
                            SDL_WINDOW_FULLSCREEN);
} */

int init_sdl(Game *game) {
    if (SDL_Init(SDL_INIT_VIDEO)) {
        printf("SDL could not initialize! SDL_Error: %s\n", SDL_GetError());
        return 0;
    }
    return 1;
}