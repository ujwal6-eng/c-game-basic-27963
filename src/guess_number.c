#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "guess_number.h"
#include "utils.h"

void play_guess_number_game(void) {
    int diff = 0;
    while (1) {
        clear_screen();
        print_banner("GUESS THE SECRET NUMBER");
        printf(COLOR_GREEN "  Select Difficulty Level:\n" COLOR_RESET);
        printf("  [1] Easy   (Range 1 - 50,  10 Attempts)\n");
        printf("  [2] Medium (Range 1 - 100, 7 Attempts)\n");
        printf("  [3] Hard   (Range 1 - 500, 7 Attempts)\n");
        printf(COLOR_RED "  [4] Back to Main Menu\n\n" COLOR_RESET);
        printf(COLOR_YELLOW "Enter choice (1-4): " COLOR_RESET);

        if (scanf("%d", &diff) != 1) {
            while (getchar() != '\n');
            continue;
        }

        if (diff == 4) break;
        if (diff < 1 || diff > 3) continue;

        int max_range = (diff == 1) ? 50 : ((diff == 2) ? 100 : 500);
        int max_attempts = (diff == 1) ? 10 : 7;
        int secret = (rand() % max_range) + 1;
        int attempts = 0;
        int won = 0;

        clear_screen();
        print_banner("GUESS THE SECRET NUMBER");
        printf(COLOR_CYAN "I have picked a secret number between 1 and %d.\n" COLOR_RESET, max_range);
        printf(COLOR_YELLOW "You have %d attempts. Good luck!\n\n" COLOR_RESET, max_attempts);

        while (attempts < max_attempts) {
            int guess;
            printf(COLOR_WHITE "[Attempt %d/%d] Enter your guess: " COLOR_RESET, attempts + 1, max_attempts);
            if (scanf("%d", &guess) != 1) {
                while (getchar() != '\n');
                printf(COLOR_RED "Invalid input! Please enter a valid integer.\n" COLOR_RESET);
                continue;
            }

            attempts++;

            if (guess == secret) {
                won = 1;
                break;
            }

            int diff_val = abs(secret - guess);
            if (guess < secret) {
                printf(COLOR_BLUE "📈 HIGHER! " COLOR_RESET);
            } else {
                printf(COLOR_MAGENTA "📉 LOWER! " COLOR_RESET);
            }

            if (diff_val <= 3) {
                printf(COLOR_RED "🔥 (Burning Hot! You are super close!)\n" COLOR_RESET);
            } else if (diff_val <= 10) {
                printf(COLOR_YELLOW "☀️ (Warm! Very close)\n" COLOR_RESET);
            } else {
                printf(COLOR_CYAN "❄️ (Cold! Far away)\n" COLOR_RESET);
            }
            printf("\n");
        }

        printf("\n====================================================\n");
        if (won) {
            int score = (max_attempts - attempts + 1) * 100;
            printf(COLOR_GREEN "🎉 BINGO! You found the secret number %d in %d attempts!\n" COLOR_RESET, secret, attempts);
            printf(COLOR_YELLOW "⭐ Your Score: %d points\n" COLOR_RESET, score);
        } else {
            printf(COLOR_RED "❌ Out of attempts! The secret number was: %d\n" COLOR_RESET, secret);
        }
        printf("====================================================\n");

        printf(COLOR_WHITE "\nPress any key to continue..." COLOR_RESET);
        custom_getch();
    }
}
