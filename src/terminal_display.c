//
// Created by Ethan Le Neindre on 16/11/2025.
//

#include <stdio.h>
#include <stdlib.h>
#include "terminal_display.h"
#include "../entities/cellEntity.h"

// Fonction pour effacer l'écran de manière multiplateforme
void clear_screen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// Fonction pour afficher le labyrinthe en terminal
void display_labyrinth(Cell **labyrinth, int height, int width) {
    clear_screen();
    printf("=== LABYRINTH GAME ===\n");
    printf("Utilisez ZQSD pour vous déplacer, 'x' pour quitter\n\n");

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            switch (labyrinth[i][j].cell_content) {
                case WALL:
                    printf("█");
                    break;
                case PLAYER:
                    printf("@");
                    break;
                case EXIT:
                    printf("E");
                    break;
                case EMPTY:
                default:
                    printf(" ");
                    break;
            }
        }
        printf("\n");
    }
    printf("\nLégende: @ = Joueur, E = Sortie, █ = Mur\n");
}
