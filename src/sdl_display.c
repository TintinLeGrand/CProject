//
// Created by Ethan Le Neindre on 16/10/2025.
//

#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdlib.h>

#include "sdl_display.h"
#include "cellEntity.h"


#define CELL_SIZE 30
#define WINDOW_PADDING 50

/* SDL_Window *init_windows() {
    return SDL_CreateWindow("Labyrinth", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 920, 440,
                            SDL_WINDOW_FULLSCREEN);
} */

void init_sdl(Game *game) {
    if (SDL_Init(SDL_INIT_VIDEO)) {
        printf("SDL could not initialize! SDL_Error: %s\n", SDL_GetError());
        exit(EXIT_FAILURE);
    }

    game->window = SDL_CreateWindow("Labyrinth",
                                    SDL_WINDOWPOS_CENTERED,
                                    SDL_WINDOWPOS_CENTERED,
                                    800, 600,
                                    SDL_WINDOW_SHOWN);

    if (!game->window) {
        printf("Window could not be created! SDL_Error: %s\n", SDL_GetError());
        SDL_Quit();
        exit(EXIT_FAILURE);
    }

    game->renderer = SDL_CreateRenderer(game->window, -1, SDL_RENDERER_ACCELERATED);
    if (!game->renderer) {
        printf("Renderer could not be created! SDL_Error: %s\n", SDL_GetError());
        SDL_DestroyWindow(game->window);
        SDL_Quit();
        exit(EXIT_FAILURE);
    }
}

void draw_game(Game* game, Cell** labyrinth, int height, int width) {
    SDL_SetRenderDrawColor(game->renderer, 0, 0, 0, 255);
    SDL_RenderClear(game->renderer);

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            SDL_Rect rect = { j * CELL_SIZE + WINDOW_PADDING, i * CELL_SIZE + WINDOW_PADDING, CELL_SIZE, CELL_SIZE };
            switch (labyrinth[i][j].cell_content) {
                case WALL:
                    SDL_SetRenderDrawColor(game->renderer, 128, 128, 128, 255); // Gray
                    break;
                case PLAYER:
                    SDL_SetRenderDrawColor(game->renderer, 0, 0, 255, 255); // Blue
                    break;
                case EXIT:
                    SDL_SetRenderDrawColor(game->renderer, 255, 0, 0, 255); // Red
                    break;
                case VOID:
                default:
                    SDL_SetRenderDrawColor(game->renderer, 255, 255, 255, 255); // White
                    break;
            }
            SDL_RenderFillRect(game->renderer, &rect);
        }
    }
    SDL_RenderPresent(game->renderer);
}



