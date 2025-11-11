//
// Created by Ethan Le Neindre on 15/10/2025.
//

#include <stdio.h>
#include <stdlib.h>
#include <SDL.h>
#include <SDL_events.h>

#include "game.h"
#include "matrix.h"
#include "cellEntity.h"
#include "gameEntity.h"
#include "fireworks.h"
#include "sdl_display.h"

void launcher() {
    printf("Launcher started!\n");
    fflush(stdout);
    char choice;
    int is_playing = 1;
    int length, width;
    Cell **labyrinth = NULL;

    do {
        printf(
            "What do you want to do?\n-> 1: Create a labyrinth\n-> 2: Load a labyrinth\n-> 3: Play\n-> 4: Contact the developper\n-> ~: Exit\n");
        fflush(stdout);
        scanf(" %c", &choice);
        switch (choice)
        {
        case '1':
            if (labyrinth != NULL)
                free_lab(labyrinth, length);
            open_lab(&labyrinth, &length, &width);
            init(labyrinth, length, width);
            display(labyrinth, length, width);
            break;
        case '2':
            // TODO Charger un labyrinthe
            break;
        case '3':
            if (labyrinth == NULL)
                open_lab(&labyrinth, &length, &width);
            init(labyrinth, length, width);
            play(labyrinth, length, width);
            break;
        case '4':
            // TODO Contacter le créateur
            break;
        default:
            is_playing = 0;
        }
    } while (is_playing == 1);

    if (labyrinth != NULL)
        free_lab(labyrinth, height);
}

void open_lab(Cell ***labyrinth, int *height, int *width)
{
    printf("Please type the labyrinth's height: ");
    scanf("%d", height);
    printf("Please type the labyrinth's width: ");
    scanf("%d", width);

    *labyrinth = malloc(*height * sizeof(Cell *));
    if (*labyrinth == NULL)
        exit(EXIT_FAILURE);

    for (int i = 0; i < *height; i++)
    {
        (*labyrinth)[i] = malloc(*width * sizeof(Cell));
        if ((*labyrinth)[i] == NULL)
            exit(EXIT_FAILURE);
    }
}

void free_lab(Cell **labyrinth, int height)
{
    for (int i = 0; i < height; i++)
    {
        free(labyrinth[i]);
    }
    free(labyrinth);
}

void play(Cell **labyrinth, int length, int width)
{
    SDL_Event event;
    Game game = {
        .window = NULL,
        .renderer = NULL,
        .finished = 0,
    };

    // Trouver la position initiale du joueur
    int player_i = -1, player_j = -1;
    for (int i = 0; i < length; i++) {
        for (int j = 0; j < width; j++) {
            if (labyrinth[i][j].cell_content == PLAYER) {
                player_i = i;
                player_j = j;
                break;
            }
        }
        if (player_i != -1) break;
    }

    init_sdl(&game);
    int game_won = 0;

    while (game.finished != 1) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                game.finished = 1;
            } else if (event.type == SDL_KEYDOWN) {
                int next_i = player_i;
                int next_j = player_j;

                switch(event.key.keysym.sym) {
                    case SDLK_z: // Z
                        next_i--;
                        break;
                    case SDLK_s: // S
                        next_i++;
                        break;
                    case SDLK_q: // Q
                        next_j--;
                        break;
                    case SDLK_d: // D
                        next_j++;
                        break;
                    case SDLK_ESCAPE:
                        game.finished = 1;
                        break;
                }

                if (next_i >= 0 && next_i < length && next_j >= 0 && next_j < width && labyrinth[next_i][next_j].cell_content != WALL) {
                    if (labyrinth[next_i][next_j].cell_content == EXIT) {
                        game_won = 1;
                        game.finished = 1;
                    }

                    labyrinth[player_i][player_j].cell_content = VOID;
                    player_i = next_i;
                    player_j = next_j;
                    labyrinth[player_i][player_j].cell_content = PLAYER;
                }
            }
        }

        draw_game(&game, labyrinth, length, width);
    }

    if (game_won) {
        show_fireworks(&game, labyrinth, length, width);
    }

    // Nettoyage SDL
    SDL_DestroyRenderer(game.renderer);
    SDL_DestroyWindow(game.window);
    SDL_Quit();
}

void contact()
{
    // TODO
}
