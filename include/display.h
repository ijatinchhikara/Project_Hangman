#ifndef DISPLAY_H
#define DISPLAY_H

#include "game_types.h"

void display_main_menu(void);

void display_instructions(void);

void display_categories(void);

void display_difficulties(void);

void display_game_state(
    const char* masked_word,
    const char* guessed_letters,
    int wrong_guesses,
    int max_wrong,
    WordCategory category
);

void display_game_result(
    bool won,
    const char* secret_word
);

void display_goodbye(void);

#endif