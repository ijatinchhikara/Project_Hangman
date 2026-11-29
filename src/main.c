#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "game_types.h"
#include "words.h"
#include "guessing.h"
#include "display.h"
#include "stats.h"

/* Function declarations */
static void play_game(GameStats *stats);
static void show_statistics(const GameStats *stats);
static int get_menu_choice(void);

int main(void)
{
    GameStats stats;

    initialize_stats(&stats);

    int choice;

    printf("\n");
    printf("=================================\n");
    printf("       HANGMAN GAME IN C\n");
    printf("=================================\n");

    do
    {
        display_main_menu();

        choice = get_menu_choice();

        switch (choice)
        {
            case 1:
                play_game(&stats);
                break;

            case 2:
                display_instructions();
                break;

            case 3:
                show_statistics(&stats);
                break;

            case 4:
                display_goodbye();
                break;

            default:
                printf("\nInvalid choice. Please try again.\n");
        }

    } while (choice != 4);

    return 0;
}

/* Read and validate menu input */
static int get_menu_choice(void)
{
    int choice;

    printf("\nEnter your choice: ");

    if (scanf("%d", &choice) != 1)
    {
        int ch;

        while ((ch = getchar()) != '\n' && ch != EOF)
        {
            /* Clear invalid input */
        }

        return -1;
    }

    return choice;
}

/* Display player statistics */
static void show_statistics(const GameStats *stats)
{
    display_stats(stats);
}

/* Game logic will be implemented in the next stage */
static void play_game(GameStats *stats)
{
    (void)stats;

    printf("\nGame module integration is in progress.\n");
}
