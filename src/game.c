//
// Created by Ethan Le Neindre on 15/10/2025.
//

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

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
    char filename[100];
    char player_name[50];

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

            printf("Enter filename to save (without .cfg): ");
            scanf("%s", filename);
            printf("Enter player name: ");
            scanf("%s", player_name);
            save_labyrinth(labyrinth, length, width, filename, player_name);
            break;
        case '2':
            if (labyrinth != NULL)
                free_lab(labyrinth, length);
            printf("Enter filename to load (without .cfg): ");
            scanf("%s", filename);
            if (load_labyrinth(&labyrinth, &length, &width, filename, player_name)) {
                display(labyrinth, length, width);
            } else {
                labyrinth = NULL;
            }
            break;
        case '3':
            if (labyrinth == NULL) {
                printf("No labyrinth available. Create or load one first.\n");
            } else {
                play(labyrinth, length, width);
            }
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

void save_labyrinth(Cell **labyrinth, int length, int width, char *filename, char *player_name) {
    char path[256];
    sprintf(path, "storage/%s.cfg", filename);

    FILE *file = fopen(path, "w");
    if (file == NULL) {
        printf("Error: Cannot create file %s\n", path);
        return;
    }

    fprintf(file, "%d %d\n", length, width);
    fprintf(file, "%s\n", player_name);

    for (int i = 0; i < length; i++) {
        for (int j = 0; j < width; j++) {
            fprintf(file, "%c", labyrinth[i][j].cell_content);
        }
        fprintf(file, "\n");
    }

    fclose(file);
    printf("Labyrinth saved successfully as %s.cfg\n", filename);
}

int load_labyrinth(Cell ***labyrinth, int *length, int *width, char *filename, char *player_name) {
    char path[256];
    sprintf(path, "storage/%s.cfg", filename);

    FILE *file = fopen(path, "r");
    if (file == NULL) {
        printf("Error: Cannot open file %s\n", path);
        return 0;
    }

    if (fscanf(file, "%d %d", length, width) != 2) {
        printf("Error: Invalid file format\n");
        fclose(file);
        return 0;
    }

    fscanf(file, "%s", player_name);

    *labyrinth = malloc(*length * sizeof(Cell *));
    if (*labyrinth == NULL) {
        printf("Error: Memory allocation failed\n");
        fclose(file);
        return 0;
    }

    for (int i = 0; i < *length; i++) {
        (*labyrinth)[i] = malloc(*width * sizeof(Cell));
        if ((*labyrinth)[i] == NULL) {
            printf("Error: Memory allocation failed\n");
            for (int j = 0; j < i; j++) {
                free((*labyrinth)[j]);
            }
            free(*labyrinth);
            fclose(file);
            return 0;
        }
    }

    char line[1024];
    fgets(line, sizeof(line), file);

    for (int i = 0; i < *length; i++) {
        if (fgets(line, sizeof(line), file) == NULL) {
            printf("Error: Incomplete file\n");
            free_lab(*labyrinth, *length);
            fclose(file);
            return 0;
        }

        for (int j = 0; j < *width && j < strlen(line); j++) {
            (*labyrinth)[i][j].cell_content = line[j];
            (*labyrinth)[i][j].visited = 0;
            (*labyrinth)[i][j].point = 0;
        }
    }

    fclose(file);
    printf("Labyrinth loaded successfully from %s.cfg\n", filename);
    printf("Player: %s\n", player_name);
    return 1;
}
