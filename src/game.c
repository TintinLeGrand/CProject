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
#include <time.h>
void launcher()
{
    char choice;
    int game = 1;
    int length, width;
    Cell **labyrinth = NULL;
    char filename[100] = "";
    char player_name[50];

    do
    {
        printf(
            "What do you want to do?\n-> 1: Create a labyrinth\n-> 2: Load a labyrinth\n-> 3: Play\n-> 4: View scores\n-> 5: Contact the developper\n-> ~: Exit\n");
        scanf(" %c", &choice);
        switch (choice)
        {
        case '1':
            if (labyrinth != NULL)
                free_lab(labyrinth, length);
            open_lab(&labyrinth, &length, &width);
            init(labyrinth, length, width);
            place_objects(labyrinth, length, width);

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
                filename[0] = '\0';
            }
            break;
        case '3':
            if (labyrinth == NULL) {
                printf("No labyrinth available. Create or load one first.\n");
            } else {
                play(labyrinth, length, width, player_name, filename);
            }
            break;
        case '4':
            if (filename[0] == '\0') {
                printf("No labyrinth loaded. Load a labyrinth first to see its scores.\n");
            } else {
                view_scores(filename);
            }
            break;
        case '5':
            contact();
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

void play(Cell **labyrinth, int length, int width, char *player_name, char *filename)
{
    Position player_pos = find_player(labyrinth, length, width);
    Player player;
    strcpy(player.name, player_name);
    player.score = 0;
    player.has_key = 0;
    player.moves = 0;

    if (player_pos.x == -1 || player_pos.y == -1) {
        printf("Error: Player not found in the labyrinth!\n");
        return;
    }

    int game_running = 1;
    char input;

    printf("Press 'x' to quit.\n\n");

    display(labyrinth, length, width);

    while (game_running) {
        printf("Score: %d | Moves: %d | Key: %s\n", player.score, player.moves, player.has_key ? "Yes" : "No");
        input = get_input();

        if (input == 'x' || input == 'X') {
            printf("\nGame quit!\n");
            break;
        }

        int move_result = move_player(labyrinth, length, width, &player_pos, input, &player);

        system("cls");

        switch (move_result) {
            case 0:
                printf("Invalid move! Try another direction.\n");
                break;
            case 1:
                printf("You move...\n");
                player.moves++;
                break;
            case 2:
                if (player.has_key) {
                    printf("=== CONGRATULATIONS! ===\n");
                    printf("You reached the exit and won the game!\n");
                    player.score -= player.moves;
                    save_score(filename, player.name, player.score);
                    game_running = 0;
                } else {
                    printf("The exit is locked! You need to find the key (K).\n");
                }
                break;
            case 3: // Found Key
                printf("You found the key!\n");
                player.has_key = 1;
                player.moves++;
                break;
            case 4: // Found Chest
                printf("You found a treasure! +%d points\n", TREASURE_POINTS);
                player.score += TREASURE_POINTS;
                player.moves++;
                break;
            case 5: // Found Trap
                printf("You fell into a trap! %d points\n", TRAP_POINTS);
                player.score += TRAP_POINTS;
                player.moves++;
                break;
        }

        printf("\n=== LABYRINTH ===\n");
        printf("Position: (%d, %d)\n", player_pos.x, player_pos.y);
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
    fgets(line, sizeof(line), file); // Consume the rest of the line after reading player_name

    for (int i = 0; i < *length; i++) {
        if (fgets(line, sizeof(line), file) == NULL) {
            printf("Error: Incomplete file\n");
            free_lab(*labyrinth, *length);
            fclose(file);
            return 0;
        }

        for (int j = 0; j < *width && j < strlen(line); j++) {
            switch (line[j]) {
                case WALL:
                    (*labyrinth)[i][j].cell_content = WALL;
                    break;
                case VOID:
                    (*labyrinth)[i][j].cell_content = VOID;
                    break;
                case PLAYER:
                    (*labyrinth)[i][j].cell_content = PLAYER;
                    break;
                case EXIT:
                    (*labyrinth)[i][j].cell_content = EXIT;
                    break;
                case KEY:
                    (*labyrinth)[i][j].cell_content = KEY;
                    break;
                case CHEST:
                    (*labyrinth)[i][j].cell_content = CHEST;
                    break;
                case TRAP:
                    (*labyrinth)[i][j].cell_content = TRAP;
                    break;
                case LOCKED_EXIT:
                    (*labyrinth)[i][j].cell_content = LOCKED_EXIT;
                    break;
                default:
                    (*labyrinth)[i][j].cell_content = VOID;
                    break;
            }
            (*labyrinth)[i][j].visited = 0;
            (*labyrinth)[i][j].point = 0;
        }
    }

    fclose(file);
    printf("Labyrinth loaded successfully from %s.cfg\n", filename);
    printf("Player: %s\n", player_name);
    return 1;
}

void place_objects(Cell **labyrinth, int length, int width) {
    int placed_key = 0;
    int placed_treasures = 0;
    int placed_traps = 0;
    int num_treasures = (length * width) / 40;
    int num_traps = (length * width) / 50;

    srand(time(NULL));

    while (!placed_key) {
        int r = rand() % length;
        int c = rand() % width;
        if (labyrinth[r][c].cell_content == VOID) {
            labyrinth[r][c].cell_content = KEY;
            placed_key = 1;
        }
    }

    while (placed_treasures < num_treasures) {
        int r = rand() % length;
        int c = rand() % width;
        if (labyrinth[r][c].cell_content == VOID) {
            labyrinth[r][c].cell_content = CHEST;
            placed_treasures++;
        }
    }

    while (placed_traps < num_traps) {
        int r = rand() % length;
        int c = rand() % width;
        if (labyrinth[r][c].cell_content == VOID) {
            labyrinth[r][c].cell_content = TRAP;
            placed_traps++;
        }
    }

    for (int i = 0; i < length; i++) {
        for (int j = 0; j < width; j++) {
            if (labyrinth[i][j].cell_content == EXIT) {
                labyrinth[i][j].cell_content = LOCKED_EXIT;
            }
        }
    }
}

void save_score(char *filename, char *player_name, int score) {
    char score_filename[260];
    sprintf(score_filename, "storage/%s.score", filename);

    FILE *file = fopen(score_filename, "a");
    if (file == NULL) {
        printf("Error: Cannot open score file %s\n", score_filename);
        return;
    }

    fprintf(file, "%s %d\n", player_name, score);
    fclose(file);
    printf("Score saved.\n");
}

void view_scores(char *filename) {
    char score_filename[260];
    sprintf(score_filename, "storage/%s.score", filename);

    FILE *file = fopen(score_filename, "r");
    if (file == NULL) {
        printf("No scores available for this labyrinth yet.\n");
        return;
    }

    printf("\n--- TOP 10 SCORES for %s ---\n", filename);
    char line[100];
    int count = 0;
    while (fgets(line, sizeof(line), file) != NULL && count < 10) {
        printf("%d. %s", count + 1, line);
        count++;
    }
    printf("---------------------------------\n\n");

    fclose(file);
}
