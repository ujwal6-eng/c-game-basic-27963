#include <stdio.h>
#include <stdlib.h>
#include "tictactoe.h"
#include "utils.h"

#define PLAYER_X 'X'
#define PLAYER_O 'O'
#define EMPTY_CELL ' '

static char board[3][3];

static void reset_board(void) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = EMPTY_CELL;
        }
    }
}

static void print_board(void) {
    clear_screen();
    print_banner("TIC-TAC-TOE CHAMPIONSHIP");
    
    printf(COLOR_CYAN "       Columns:  1   2   3\n" COLOR_RESET);
    printf("               -------------\n");
    for (int i = 0; i < 3; i++) {
        printf(COLOR_CYAN "     Row %d   | " COLOR_RESET, i + 1);
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == PLAYER_X) {
                printf(COLOR_RED "%c" COLOR_RESET " | ", board[i][j]);
            } else if (board[i][j] == PLAYER_O) {
                printf(COLOR_GREEN "%c" COLOR_RESET " | ", board[i][j]);
            } else {
                printf("  | ");
            }
        }
        printf("\n               -------------\n");
    }
    printf("\n");
}

static int check_winner(char p) {
    // Check rows & columns
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == p && board[i][1] == p && board[i][2] == p) return 1;
        if (board[0][i] == p && board[1][i] == p && board[2][i] == p) return 1;
    }
    // Check diagonals
    if (board[0][0] == p && board[1][1] == p && board[2][2] == p) return 1;
    if (board[0][2] == p && board[1][1] == p && board[2][0] == p) return 1;

    return 0;
}

static int is_board_full(void) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == EMPTY_CELL) return 0;
        }
    }
    return 1;
}

static int minimax(int depth, int isMaximizing) {
    if (check_winner(PLAYER_O)) return 10 - depth;
    if (check_winner(PLAYER_X)) return depth - 10;
    if (is_board_full()) return 0;

    if (isMaximizing) {
        int bestScore = -1000;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == EMPTY_CELL) {
                    board[i][j] = PLAYER_O;
                    int score = minimax(depth + 1, 0);
                    board[i][j] = EMPTY_CELL;
                    if (score > bestScore) bestScore = score;
                }
            }
        }
        return bestScore;
    } else {
        int bestScore = 1000;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == EMPTY_CELL) {
                    board[i][j] = PLAYER_X;
                    int score = minimax(depth + 1, 1);
                    board[i][j] = EMPTY_CELL;
                    if (score < bestScore) bestScore = score;
                }
            }
        }
        return bestScore;
    }
}

static void ai_best_move(int* bestRow, int* bestCol) {
    int bestScore = -1000;
    *bestRow = -1;
    *bestCol = -1;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == EMPTY_CELL) {
                board[i][j] = PLAYER_O;
                int score = minimax(0, 0);
                board[i][j] = EMPTY_CELL;
                if (score > bestScore) {
                    bestScore = score;
                    *bestRow = i;
                    *bestCol = j;
                }
            }
        }
    }
}

void play_tictactoe_game(void) {
    int choice = 0;
    while (1) {
        clear_screen();
        print_banner("TIC-TAC-TOE MODE SELECT");
        printf(COLOR_GREEN "  [1] Single Player (vs Smart AI)\n" COLOR_RESET);
        printf(COLOR_CYAN  "  [2] Two Players (PvP Local)\n" COLOR_RESET);
        printf(COLOR_RED   "  [3] Back to Main Menu\n\n" COLOR_RESET);
        printf(COLOR_YELLOW "Enter your choice (1-3): " COLOR_RESET);
        
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            continue;
        }

        if (choice == 3) break;
        if (choice < 1 || choice > 3) continue;

        reset_board();
        char currentPlayer = PLAYER_X;
        int gameEnded = 0;

        while (!gameEnded) {
            print_board();
            int r = -1, c = -1;

            if (choice == 1 && currentPlayer == PLAYER_O) {
                printf(COLOR_YELLOW "AI is thinking...\n" COLOR_RESET);
                sleep_ms(600);
                ai_best_move(&r, &c);
                board[r][c] = PLAYER_O;
            } else {
                printf(COLOR_WHITE "Player %c's Turn! Enter Row (1-3) and Column (1-3): " COLOR_RESET, currentPlayer);
                if (scanf("%d %d", &r, &c) != 2) {
                    while (getchar() != '\n');
                    continue;
                }
                r--; c--; // Convert to 0-index

                if (r < 0 || r > 2 || c < 0 || c > 2 || board[r][c] != EMPTY_CELL) {
                    printf(COLOR_RED "Invalid move! Spot is already occupied or out of range. Try again.\n" COLOR_RESET);
                    sleep_ms(1200);
                    continue;
                }
                board[r][c] = currentPlayer;
            }

            if (check_winner(currentPlayer)) {
                print_board();
                if (choice == 1 && currentPlayer == PLAYER_O) {
                    printf(COLOR_RED "🤖 AI (O) won the match! Better luck next time!\n" COLOR_RESET);
                } else {
                    printf(COLOR_GREEN "🎉 Player %c WINS THE MATCH! Congratulations!\n" COLOR_RESET, currentPlayer);
                }
                gameEnded = 1;
            } else if (is_board_full()) {
                print_board();
                printf(COLOR_YELLOW "🤝 It's a DRAW! Well played both!\n" COLOR_RESET);
                gameEnded = 1;
            }

            // Switch turn
            currentPlayer = (currentPlayer == PLAYER_X) ? PLAYER_O : PLAYER_X;
        }

        printf(COLOR_WHITE "\nPress any key to continue..." COLOR_RESET);
        custom_getch();
    }
}
