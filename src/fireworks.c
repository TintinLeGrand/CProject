//
// Created by Ethan Le Neindre on 12/11/2025.
//

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif
#include "fireworks.h"
#include "cellEntity.h"

// Fonction pour faire une pause multiplateforme
void sleep_ms(int ms) {
#ifdef _WIN32
    Sleep(ms);
#else
    usleep(ms * 1000);
#endif
}

// Fonction pour effacer l'écran de manière multiplateforme
void clear_screen_fireworks() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void show_fireworks(Game *game, Cell **labyrinth, int height, int width) {
    const char* firework_frames[] = {
        "       *       ",
        "      ***      ",
        "     *****     ",
        "    *******    ",
        "   *********   ",
        "  ***********  ",
        " ************* ",
        "***************",
        " ************* ",
        "  ***********  ",
        "   *********   ",
        "    *******    ",
        "     *****     ",
        "      ***      ",
        "       *       "
    };

    int num_frames = sizeof(firework_frames) / sizeof(firework_frames[0]);

    printf("\n🎆 FÉLICITATIONS! VOUS AVEZ GAGNÉ! 🎆\n\n");

    // Animation des feux d'artifice
    for (int cycle = 0; cycle < 3; cycle++) {
        for (int frame = 0; frame < num_frames; frame++) {
            clear_screen_fireworks();

            printf("🎉 VICTOIRE! 🎉\n\n");

            // Afficher plusieurs feux d'artifice
            printf("        %s\n", firework_frames[frame]);
            printf("   %s        %s\n",
                   firework_frames[(frame + 5) % num_frames],
                   firework_frames[(frame + 10) % num_frames]);
            printf("        %s\n", firework_frames[(frame + 3) % num_frames]);

            printf("\n🌟 Vous avez terminé le labyrinthe! 🌟\n");
            printf("✨ Bien joué! ✨\n");

            sleep_ms(200);
        }
    }

    // Affichage final
    clear_screen_fireworks();
    printf("🏆 GAME COMPLETED! 🏆\n");
    printf("═══════════════════════\n");
    printf("Merci d'avoir joué!\n");
    printf("Appuyez sur Entrée pour continuer...");
    getchar();
}

