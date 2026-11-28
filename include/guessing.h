#ifndef GUESSING_H
#define GUESSING_H

#include "game_types.h"

typedef enum {
    GUESS_INVALID = 0,
    GUESS_REPEAT,
    GUESS_CORRECT,
    GUESS_WRONG
} GuessResult;

void initialize_masked_word(
    const char* secret_word,
    char* masked_word,
    size_t capacity
);

GuessResult process_guess(
    const char* secret_word,
    char* masked_word,
    char* guessed_letters,
    char letter,
    int* wrong_guesses,
    int max_wrong
);

bool is_word_complete(const char* masked_word);

#endif