#include "../include/guessing.h"

#include <ctype.h>
#include <string.h>

void initialize_masked_word(
    const char *secret_word,
    char *masked_word,
    size_t capacity
) {
    if (secret_word == NULL || masked_word == NULL || capacity == 0) {
        return;
    }

    size_t length = strlen(secret_word);

    if (length >= capacity || length > MAX_WORD_LENGTH) {
        return;
    }

    for (size_t i = 0; i < length; i++) {
        masked_word[i] = '_';
    }

    masked_word[length] = '\0';
}

GuessResult process_guess(
    const char *secret_word,
    char *masked_word,
    char *guessed_letters,
    char letter,
    int *wrong_guesses,
    int max_wrong
) {
    if (secret_word == NULL ||
        masked_word == NULL ||
        guessed_letters == NULL ||
        wrong_guesses == NULL ||
        max_wrong < 0 ||
        max_wrong > MAX_WRONG_GUESSES ||
        *wrong_guesses < 0 ||
        *wrong_guesses > max_wrong) {
        return GUESS_INVALID;
    }

    if (!isalpha((unsigned char)letter)) {
        return GUESS_INVALID;
    }

    size_t guessed_length = 0;

    while (guessed_length < MAX_GUESSED_LETTERS &&
           guessed_letters[guessed_length] != '\0') {
        guessed_length++;
    }

    if (guessed_length >= MAX_GUESSED_LETTERS) {
        return GUESS_INVALID;
    }

    char lower_letter = (char)tolower((unsigned char)letter);

    for (size_t i = 0; i < guessed_length; i++) {
        if (tolower((unsigned char)guessed_letters[i]) == lower_letter) {
            return GUESS_REPEAT;
        }
    }

    size_t secret_length = strlen(secret_word);

    if (secret_length > MAX_WORD_LENGTH ||
        secret_length != strlen(masked_word)) {
        return GUESS_INVALID;
    }

    if (guessed_length + 1 >= MAX_GUESSED_LETTERS) {
        return GUESS_INVALID;
    }

    guessed_letters[guessed_length] = lower_letter;
    guessed_letters[guessed_length + 1] = '\0';

    bool found = false;

    for (size_t i = 0; i < secret_length; i++) {
        if (tolower((unsigned char)secret_word[i]) == lower_letter) {
            masked_word[i] = secret_word[i];
            found = true;
        }
    }

    if (found) {
        return GUESS_CORRECT;
    }

    if (*wrong_guesses < max_wrong) {
        (*wrong_guesses)++;
    }

    return GUESS_WRONG;
}

bool is_word_complete(const char *masked_word) {
    if (masked_word == NULL) {
        return false;
    }

    return strchr(masked_word, '_') == NULL;
}
