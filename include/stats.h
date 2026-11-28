#ifndef STATS_H
#define STATS_H

#include "game_types.h"

typedef struct {
    unsigned int games_played;
    unsigned int wins;
    unsigned int losses;
    unsigned int current_streak;
    unsigned int best_streak;
    unsigned int total_score;
} GameStats;

void initialize_stats(GameStats* stats);

unsigned int calculate_score(
    bool won,
    int remaining_attempts,
    Difficulty difficulty
);

void record_game(
    GameStats* stats,
    bool won,
    unsigned int points
);

void display_stats(const GameStats* stats);

bool save_stats(
    const GameStats* stats,
    const char* filename
);

bool load_stats(
    GameStats* stats,
    const char* filename
);

#endif