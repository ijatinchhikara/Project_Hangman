#ifndef WORDS_H
#define WORDS_H

#include "game_types.h"

void initialize_word_bank(void);

const char* select_random_word(
    Difficulty difficulty,
    WordCategory category,
    WordCategory* actual_category
);

size_t get_word_count(
    Difficulty difficulty,
    WordCategory category
);

#endif