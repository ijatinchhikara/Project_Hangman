#ifndef GAME_TYPES_H
#define GAME_TYPES_H

#include <stdbool.h>
#include <stddef.h>

#define MAX_WORD_LENGTH 64
#define MAX_WRONG_GUESSES 6
#define MAX_GUESSED_LETTERS 27

typedef enum {
    DIFFICULTY_EASY = 1,
    DIFFICULTY_MEDIUM,
    DIFFICULTY_HARD
} Difficulty;

typedef enum {
    CATEGORY_ANY = 0,
    CATEGORY_CARS,
    CATEGORY_ANIMALS,
    CATEGORY_SPORTS,
    CATEGORY_TECHNOLOGY,
    CATEGORY_GENERAL
} WordCategory;

#endif