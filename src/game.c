//
// Created by Ethan Le Neindre on 15/10/2025.
//

#include <stdio.h>
#include <stdlib.h>
#include <conio.h> // Pour kbhit() et getch() sur Windows
#ifdef __linux__
#include <termios.h>
#include <unistd.h>
#include <fcntl.h>
#endif

#include "game.h"
#include "matrix.h"
#include "cellEntity.h"
#include "gameEntity.h"
#include "fireworks.h"
#include "terminal_display.h"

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
                case VOID:
                default:
                    printf(" ");
                    break;
            }
        }
        printf("\n");
    }
    printf("\nLégende: @ = Joueur, E = Sortie, █ = Mur\n");
}
void launcher() {
    printf("Launcher started!\n");
    fflush(stdout);
    char choice;
    int is_playing = 1;
    int height, width;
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
            display(labyrinth, height, width);
            break;
        case '2':
            // TODO Charger un labyrinthe
            break;
        case '3':
            if (labyrinth == NULL)
                open_lab(&labyrinth, &height, &width);
            init(labyrinth, height, width);
            play(labyrinth, height, width);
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

void play(Cell **labyrinth, int height, int width)
{
    Game game = {
        .labyrinth = labyrinth,
        .height = height,
        .width = width,
        .finished = 0
    };

    // Trouver la position initiale du joueur
    int player_i = -1, player_j = -1;
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            if (labyrinth[i][j].cell_content == PLAYER) {
                player_i = i;
                player_j = j;
                break;
            }
        }
        if (player_i != -1) break;
    }

    game.player_x = player_j;
    game.player_y = player_i;

    int game_won = 0;
    char input;

    while (!game.finished) {
        // Afficher le labyrinthe
        display_labyrinth(labyrinth, height, width);

        // Lire l'entrée utilisateur
        printf("Votre mouvement (z/q/s/d/x pour quitter): ");
        scanf(" %c", &input);

        int next_i = player_i;
        int next_j = player_j;

        switch(input) {
            case 'z': case 'Z': // Haut
                next_i--;
                break;
            case 's': case 'S': // Bas
                next_i++;
                break;
            case 'q': case 'Q': // Gauche
                next_j--;
                break;
            case 'd': case 'D': // Droite
                next_j++;
                break;
            case 'x': case 'X': // Quitter
                game.finished = 1;
                break;
            default:
                continue; // Mouvement invalide, recommencer
        }

        // Vérifier si le mouvement est valide
        if (next_i >= 0 && next_i < height && next_j >= 0 && next_j < width &&
            labyrinth[next_i][next_j].cell_content != WALL) {

            // Vérifier si on a atteint la sortie
            if (labyrinth[next_i][next_j].cell_content == EXIT) {
                game_won = 1;
                game.finished = 1;
            }

            // Déplacer le joueur
            labyrinth[player_i][player_j].cell_content = VOID;
            player_i = next_i;
            player_j = next_j;
            labyrinth[player_i][player_j].cell_content = PLAYER;

            game.player_x = player_j;
            game.player_y = player_i;
        } else if (input != 'x' && input != 'X') {
            printf("Mouvement invalide! Appuyez sur Entrée pour continuer...");
            getchar(); // Consommer le \n restant
            getchar(); // Attendre l'entrée utilisateur
        }
    }

    if (game_won) {
        clear_screen();
        printf("🎉 FÉLICITATIONS! Vous avez trouvé la sortie! 🎉\n");
        show_fireworks(&game, labyrinth, height, width);
    } else {
        printf("Merci d'avoir joué!\n");
    }
}

void contact()
{
    printf("Contactez le développeur à: ethan.leneindre@example.com\n");
}
