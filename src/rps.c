#include <stdio.h>
#include <stdlib.h>
#include "rps.h"
#include "utils.h"

static const char* choices[] = {"Rock", "Paper", "Scissors"};

void play_rps_game(void) {
    int userWins = 0, compWins = 0, draws = 0;
    
    while (1) {
        clear_screen();
        print_banner("ROCK - PAPER - SCISSORS");
        printf(COLOR_CYAN "  [Scores] Player: " COLOR_GREEN "%d" COLOR_CYAN "  |  Computer: " COLOR_RED "%d" COLOR_CYAN "  |  Draws: " COLOR_YELLOW "%d\n\n" COLOR_RESET, userWins, compWins, draws);
        printf(COLOR_WHITE "  Choose your move:\n" COLOR_RESET);
        printf(COLOR_GREEN "  [1] ✊ Rock\n" COLOR_RESET);
        printf(COLOR_GREEN "  [2] ✋ Paper\n" COLOR_RESET);
        printf(COLOR_GREEN "  [3] ✌️  Scissors\n" COLOR_RESET);
        printf(COLOR_RED   "  [4] Back to Main Menu\n\n" COLOR_RESET);
        printf(COLOR_YELLOW "Enter choice (1-4): " COLOR_RESET);

        int userChoice = 0;
        if (scanf("%d", &userChoice) != 1) {
            while (getchar() != '\n');
            continue;
        }

        if (userChoice == 4) break;
        if (userChoice < 1 || userChoice > 3) continue;

        int compChoice = (rand() % 3) + 1;

        printf("\n");
        printf(COLOR_CYAN "  You chose: %s\n" COLOR_RESET, choices[userChoice - 1]);
        printf(COLOR_MAGENTA "  Computer chose: %s\n\n" COLOR_RESET, choices[compChoice - 1]);

        if (userChoice == compChoice) {
            printf(COLOR_YELLOW "  🤝 It's a DRAW!\n" COLOR_RESET);
            draws++;
        } else if ((userChoice == 1 && compChoice == 3) ||
                   (userChoice == 2 && compChoice == 1) ||
                   (userChoice == 3 && compChoice == 2)) {
            printf(COLOR_GREEN "  🎉 YOU WIN THIS ROUND!\n" COLOR_RESET);
            userWins++;
        } else {
            printf(COLOR_RED "  🤖 COMPUTER WINS THIS ROUND!\n" COLOR_RESET);
            compWins++;
        }

        printf(COLOR_WHITE "\nPress any key to play another round..." COLOR_RESET);
        custom_getch();
    }
}
