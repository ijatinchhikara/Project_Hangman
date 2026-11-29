#include <stdio.h>
#include "stats.h"

void initialize_stats(GameStats *stats)
{
    if (stats == NULL)
        return;

    stats->games_played = 0;
    stats->wins = 0;
    stats->losses = 0;
    stats->current_streak = 0;
    stats->best_streak = 0;
    stats->total_score = 0;
}

unsigned int calculate_score(bool won, int remaining_attempts,
                             Difficulty difficulty)
{
    if (!won)
        return 0;

    unsigned int base_points = 0;

    switch (difficulty)
    {
        case DIFFICULTY_EASY:
            base_points = 100;
            break;

        case DIFFICULTY_MEDIUM:
            base_points = 125;
            break;

        case DIFFICULTY_HARD:
            base_points = 150;
            break;

        default:
            return 0;
    }

    if (remaining_attempts < 0)
        remaining_attempts = 0;

    return base_points + (10 * remaining_attempts);
}

void record_game(GameStats *stats, bool won, unsigned int points)
{
    if (stats == NULL)
        return;

    stats->games_played++;

    if (won)
    {
        stats->wins++;
        stats->current_streak++;

        if (stats->current_streak > stats->best_streak)
            stats->best_streak = stats->current_streak;
    }
    else
    {
        stats->losses++;
        stats->current_streak = 0;
    }

    stats->total_score += points;
}

void display_stats(const GameStats *stats)
{
    if (stats == NULL)
        return;

    printf("\n===== GAME STATISTICS =====\n");
    printf("Games Played: %u\n", stats->games_played);
    printf("Wins: %u\n", stats->wins);
    printf("Losses: %u\n", stats->losses);
    printf("Current Streak: %u\n", stats->current_streak);
    printf("Best Streak: %u\n", stats->best_streak);
    printf("Total Score: %u\n", stats->total_score);
    printf("===========================\n");
}

bool save_stats(const GameStats *stats, const char *filename)
{
    if (stats == NULL || filename == NULL)
        return false;

    FILE *file = fopen(filename, "w");

    if (file == NULL)
        return false;

    int result = fprintf(file, "%u %u %u %u %u %u\n",
                         stats->games_played,
                         stats->wins,
                         stats->losses,
                         stats->current_streak,
                         stats->best_streak,
                         stats->total_score);

    if (result < 0)
    {
        fclose(file);
        return false;
    }

    return fclose(file) == 0;
}

bool load_stats(GameStats *stats, const char *filename)
{
    if (stats == NULL || filename == NULL)
        return false;

    FILE *file = fopen(filename, "r");

    if (file == NULL)
        return false;

    GameStats temp;

    int result = fscanf(file, "%u %u %u %u %u %u",
                        &temp.games_played,
                        &temp.wins,
                        &temp.losses,
                        &temp.current_streak,
                        &temp.best_streak,
                        &temp.total_score);

    int close_result = fclose(file);

    if (result != 6 || close_result != 0)
        return false;

    *stats = temp;

    return true;
}