#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "utils.h"
#include "snake.h"
#include "tictactoe.h"
#include "hangman.h"
#include "guess_number.h"
#include "rps.h"

static void show_instructions(void) {
    clear_screen();
    print_banner("GAME INSTRUCTIONS & RULES");
    printf(COLOR_CYAN "1. Retro Snake Classic:\n" COLOR_RESET);
    printf("   - Use W (Up), A (Left), S (Down), D (Right) to move the snake.\n");
    printf("   - Eat '@' to grow and gain +10 points.\n");
    printf("   - Eat golden fruit '$' for bonus +50 points before it vanishes!\n");
    printf("   - Avoid crashing into borders '#' or your own tail.\n\n");

    printf(COLOR_CYAN "2. Tic-Tac-Toe Championship:\n" COLOR_RESET);
    printf("   - Play against an unbeatable Minimax AI or 1v1 against a friend.\n");
    printf("   - Enter row and column (1-3) to place your marker.\n\n");

    printf(COLOR_CYAN "3. Hangman Word Challenge:\n" COLOR_RESET);
    printf("   - Choose a category and guess the hidden word one letter at a time.\n");
    printf("   - You have 6 incorrect attempts before the hangman is complete.\n\n");

    printf(COLOR_CYAN "4. Guess The Number:\n" COLOR_RESET);
    printf("   - Guess the randomly generated number with dynamic hot/cold hints.\n\n");

    printf(COLOR_CYAN "5. Rock Paper Scissors:\n" COLOR_RESET);
    printf("   - Classic hand game against computer with real-time score tracker.\n\n");

    printf(COLOR_WHITE "Press any key to return to Main Menu..." COLOR_RESET);
    custom_getch();
}

static void display_menu(void) {
    clear_screen();
    printf(COLOR_CYAN "╔══════════════════════════════════════════════════════╗\n" COLOR_RESET);
    printf(COLOR_CYAN "║" COLOR_YELLOW "               C - GAME - B A S I C                   " COLOR_CYAN "║\n" COLOR_RESET);
    printf(COLOR_CYAN "║" COLOR_WHITE  "         Classic Terminal Game Arcade in C            " COLOR_CYAN "║\n" COLOR_RESET);
    printf(COLOR_CYAN "╚══════════════════════════════════════════════════════╝\n\n" COLOR_RESET);

    printf(COLOR_GREEN   "  [1] 🐍 Retro Snake Classic\n" COLOR_RESET);
    printf(COLOR_GREEN   "  [2] ⭕ Tic-Tac-Toe Championship (vs AI / PvP)\n" COLOR_RESET);
    printf(COLOR_GREEN   "  [3] 🔤 Hangman Word Challenge\n" COLOR_RESET);
    printf(COLOR_GREEN   "  [4] 🔢 Guess The Secret Number\n" COLOR_RESET);
    printf(COLOR_GREEN   "  [5] ✊ Rock Paper Scissors\n" COLOR_RESET);
    printf(COLOR_CYAN    "  [6] ℹ️  How to Play / Instructions\n" COLOR_RESET);
    printf(COLOR_RED     "  [7] 🚪 Exit Arcade\n\n" COLOR_RESET);
    printf(COLOR_YELLOW  "Select an option (1-7): " COLOR_RESET);
}

int main(void) {
    srand((unsigned int)time(NULL));
    int choice = 0;

    while (1) {
        display_menu();

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            continue;
        }

        switch (choice) {
            case 1:
                play_snake_game();
                break;
            case 2:
                play_tictactoe_game();
                break;
            case 3:
                play_hangman_game();
                break;
            case 4:
                play_guess_number_game();
                break;
            case 5:
                play_rps_game();
                break;
            case 6:
                show_instructions();
                break;
            case 7:
                clear_screen();
                printf(COLOR_GREEN "\nThank you for playing C-Game-Basic! Have a great day!\n\n" COLOR_RESET);
                return 0;
            default:
                break;
        }
    }

    return 0;
}
