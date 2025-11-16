//
// Created by Ethan Le Neindre on 15/10/2025.
//

#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "matrix.h"
#include "cell.h"
#include "actions.h"

void launcher()
{
    char choice;
    int game = 1;
    int length, width;
    Cell **labyrinth = NULL;

    do
    {
        printf(
            "What do you want to do?\n-> 1: Create a labyrinth\n-> 2: Load a labyrinth\n-> 3: Play\n-> 4: Contact the developper\n-> ~: Exit\n");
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
            // TODO Load a labyrinth
            break;
        case '3':
            if (labyrinth == NULL)
                open_lab(&labyrinth, &length, &width);
            init(labyrinth, length, width);
            play(labyrinth, length, width);
            break;
        case '4':
            // TODO Contact the creator
            break;
        default:
            game = 0;
        }
    } while (game == 1);

    if (labyrinth != NULL)
        free_lab(labyrinth, length);
}

void open_lab(Cell ***labyrinth, int *length, int *width)
{
    printf("Please type the labyrinth's height: ");
    scanf("%d", length);
    printf("Please type the labyrinth's width: ");
    scanf("%d", width);

    *labyrinth = malloc(*length * sizeof(Cell *));
    if (*labyrinth == NULL)
        exit(EXIT_FAILURE);

    for (int i = 0; i < *length; i++)
    {
        (*labyrinth)[i] = malloc(*width * sizeof(Cell));
        if ((*labyrinth)[i] == NULL)
            exit(EXIT_FAILURE);
    }
}

void free_lab(Cell **labyrinth, int length)
{
    for (int i = 0; i < length; i++)
    {
        free(labyrinth[i]);
    }
    free(labyrinth);
}

void play(Cell **labyrinth, int length, int width)
{
    Position player_pos = find_player(labyrinth, length, width);

    if (player_pos.x == -1 || player_pos.y == -1) {
        printf("Error: Player not found in the labyrinth!\n");
        return;
    }

    int game_running = 1;
    char input;

    printf("Press 'x' to quit.\n\n");

    display(labyrinth, length, width);

    while (game_running) {
        input = get_input();

        if (input == 'x' || input == 'X') {
            printf("\nGame quit!\n");
            break;
        }

        int move_result = move_player(labyrinth, length, width, &player_pos, input);

        system("cls");

        switch (move_result) {
            case 0:
                printf("Invalid move! Try another direction.\n");
                break;
            case 1:
                printf("You move...\n");
                break;
            case 2:
                printf("=== CONGRATULATIONS! ===\n");
                printf("You reached the exit and won the game!\n");
                game_running = 0;
                break;
        }

        printf("\n=== LABYRINTH ===\n");
        printf("Position: (%d, %d)\n", player_pos.x, player_pos.y);
        printf("W = Up, S = Down, A = Left, D = Right, X = Quit\n\n");
        display(labyrinth, length, width);
    }

    if (game_running == 0) {
        printf("\nPress any key to continue...\n");
        get_input();
    }
}

void contact()
{
    // TODO
}
