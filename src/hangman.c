#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "hangman.h"
#include "utils.h"

#define MAX_TRIES 6

static const char* word_bank_prog[] = {"POINTER", "COMPILER", "VARIABLE", "FUNCTION", "ALGORITHM", "RECURSION", "BINARY", "STRUCTURE", "DYNAMIC"};
static const char* word_bank_animals[] = {"ELEPHANT", "GIRAFFE", "KANGAROO", "PENGUIN", "DOLPHIN", "CHEETAH", "OCTOPUS", "CROCODILE"};
static const char* word_bank_countries[] = {"INDIA", "GERMANY", "BRAZIL", "JAPAN", "CANADA", "AUSTRALIA", "FRANCE", "SINGAPORE"};

static const char* gallows_stages[] = {
    "  +---+\n"
    "  |   |\n"
    "      |\n"
    "      |\n"
    "      |\n"
    "      |\n"
    "=========",

    "  +---+\n"
    "  |   |\n"
    "  O   |\n"
    "      |\n"
    "      |\n"
    "      |\n"
    "=========",

    "  +---+\n"
    "  |   |\n"
    "  O   |\n"
    "  |   |\n"
    "      |\n"
    "      |\n"
    "=========",

    "  +---+\n"
    "  |   |\n"
    "  O   |\n"
    " /|   |\n"
    "      |\n"
    "      |\n"
    "=========",

    "  +---+\n"
    "  |   |\n"
    "  O   |\n"
    " /|\\  |\n"
    "      |\n"
    "      |\n"
    "=========",

    "  +---+\n"
    "  |   |\n"
    "  O   |\n"
    " /|\\  |\n"
    " /    |\n"
    "      |\n"
    "=========",

    "  +---+\n"
    "  |   |\n"
    "  O   |\n"
    " /|\\  |\n"
    " / \\  |\n"
    "      |\n"
    "========="
};

void play_hangman_game(void) {
    int category = 0;
    while (1) {
        clear_screen();
        print_banner("HANGMAN WORD CHALLENGE");
        printf(COLOR_GREEN "  Select Word Category:\n" COLOR_RESET);
        printf("  [1] Computer Science / Programming\n");
        printf("  [2] Wild Animals\n");
        printf("  [3] Countries of the World\n");
        printf(COLOR_RED "  [4] Back to Main Menu\n\n" COLOR_RESET);
        printf(COLOR_YELLOW "Enter choice (1-4): " COLOR_RESET);

        if (scanf("%d", &category) != 1) {
            while (getchar() != '\n');
            continue;
        }

        if (category == 4) break;
        if (category < 1 || category > 3) continue;

        const char* target_word = NULL;
        int word_count = 0;

        if (category == 1) {
            word_count = sizeof(word_bank_prog) / sizeof(word_bank_prog[0]);
            target_word = word_bank_prog[rand() % word_count];
        } else if (category == 2) {
            word_count = sizeof(word_bank_animals) / sizeof(word_bank_animals[0]);
            target_word = word_bank_animals[rand() % word_count];
        } else {
            word_count = sizeof(word_bank_countries) / sizeof(word_bank_countries[0]);
            target_word = word_bank_countries[rand() % word_count];
        }

        int word_len = (int)strlen(target_word);
        char guessed_letters[26] = {0};
        int guessed_count = 0;
        int wrong_guesses = 0;
        int word_solved = 0;

        while (wrong_guesses < MAX_TRIES && !word_solved) {
            clear_screen();
            print_banner("HANGMAN WORD CHALLENGE");
            
            printf(COLOR_RED "%s\n\n" COLOR_RESET, gallows_stages[wrong_guesses]);
            printf(COLOR_WHITE "Tries Remaining: " COLOR_YELLOW "%d / %d\n" COLOR_RESET, MAX_TRIES - wrong_guesses, MAX_TRIES);
            
            // Display guessed letters
            printf(COLOR_CYAN "Guessed Letters: " COLOR_RESET);
            for (int i = 0; i < guessed_count; i++) {
                printf("%c ", guessed_letters[i]);
            }
            printf("\n\n");

            // Display word with blanks
            printf(COLOR_GREEN "Word: " COLOR_RESET);
            word_solved = 1;
            for (int i = 0; i < word_len; i++) {
                char ch = target_word[i];
                int found = 0;
                for (int j = 0; j < guessed_count; j++) {
                    if (guessed_letters[j] == ch) {
                        found = 1;
                        break;
                    }
                }
                if (found) {
                    printf(COLOR_YELLOW "%c " COLOR_RESET, ch);
                } else {
                    printf("_ ");
                    word_solved = 0;
                }
            }
            printf("\n\n");

            if (word_solved) break;

            printf(COLOR_WHITE "Enter a letter to guess: " COLOR_RESET);
            char input_ch;
            if (scanf(" %c", &input_ch) != 1) {
                while (getchar() != '\n');
                continue;
            }
            input_ch = (char)toupper((unsigned char)input_ch);

            if (input_ch < 'A' || input_ch > 'Z') {
                printf(COLOR_RED "Please enter a valid alphabet letter (A-Z).\n" COLOR_RESET);
                sleep_ms(1000);
                continue;
            }

            int already = 0;
            for (int i = 0; i < guessed_count; i++) {
                if (guessed_letters[i] == input_ch) {
                    already = 1;
                    break;
                }
            }
            if (already) {
                printf(COLOR_YELLOW "You already guessed '%c'!\n" COLOR_RESET, input_ch);
                sleep_ms(1000);
                continue;
            }

            guessed_letters[guessed_count++] = input_ch;

            // Check if letter in word
            int in_word = 0;
            for (int i = 0; i < word_len; i++) {
                if (target_word[i] == input_ch) {
                    in_word = 1;
                    break;
                }
            }

            if (!in_word) {
                wrong_guesses++;
            }
        }

        clear_screen();
        print_banner("HANGMAN RESULT");
        printf(COLOR_RED "%s\n\n" COLOR_RESET, gallows_stages[wrong_guesses]);

        if (word_solved) {
            printf(COLOR_GREEN "🏆 CONGRATULATIONS! YOU SAVED THE HANGMAN!\n" COLOR_RESET);
            printf(COLOR_WHITE "The word was: " COLOR_YELLOW "%s\n\n" COLOR_RESET, target_word);
        } else {
            printf(COLOR_RED "💀 GAME OVER! The hangman was hanged!\n" COLOR_RESET);
            printf(COLOR_WHITE "The correct word was: " COLOR_YELLOW "%s\n\n" COLOR_RESET, target_word);
        }

        printf(COLOR_WHITE "Press any key to continue..." COLOR_RESET);
        custom_getch();
    }
}
