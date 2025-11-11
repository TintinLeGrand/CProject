//
// Created by Ethan Le Neindre on 12/11/2025.
//

#include <math.h>
#include "fireworks.h"
#include "cellEntity.h"
#include <stdlib.h>
#include <time.h>
#include "sdl_display.h"

typedef struct {
    float x, y;
    float vx, vy;
    int r, g, b;
    int lifetime;
} Particle;

void show_fireworks(Game *game, Cell **labyrinth, int length, int width) {
    const int num_particles = 300;
    Particle particles[num_particles];
    srand(time(NULL));

    for (int i = 0; i < num_particles; i++) {
        particles[i].x = 400;
        particles[i].y = 300;
        float angle = (rand() % 360) * 3.14159 / 180;
        float speed = 2 + (rand() % 4);
        particles[i].vx = cos(angle) * speed;
        particles[i].vy = sin(angle) * speed;
        particles[i].r = rand() % 256;
        particles[i].g = rand() % 256;
        particles[i].b = rand() % 256;
        particles[i].lifetime = 60 + (rand() % 60);
    }

    for (int frame = 0; frame < 180; frame++) {
        draw_game(game, labyrinth, length, width);

        for (int i = 0; i < num_particles; i++) {
            if (particles[i].lifetime > 0) {
                particles[i].x += particles[i].vx;
                particles[i].y += particles[i].vy;
                particles[i].vy += 0.1; // Gravité
                particles[i].lifetime--;

                SDL_SetRenderDrawColor(game->renderer, particles[i].r, particles[i].g, particles[i].b, 255);
                SDL_RenderDrawPoint(game->renderer, particles[i].x, particles[i].y);
            }
        }
        SDL_RenderPresent(game->renderer);
        SDL_Delay(16);
    }
}

