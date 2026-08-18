#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "snake.h"
#include "utils.h"

#define WIDTH 30
#define HEIGHT 18
#define MAX_TAIL 200

typedef enum {
    STOP = 0,
    LEFT,
    RIGHT,
    UP,
    DOWN
} eDirection;

static int gameOver;
static int x, y, fruitX, fruitY, bonusFruitX, bonusFruitY, bonusTimer;
static int score, highScore = 0;
static int tailX[MAX_TAIL], tailY[MAX_TAIL];
static int nTail;
static eDirection dir;

static void setup_snake(void) {
    gameOver = 0;
    dir = STOP;
    x = WIDTH / 2;
    y = HEIGHT / 2;
    
    fruitX = (rand() % (WIDTH - 2)) + 1;
    fruitY = (rand() % (HEIGHT - 2)) + 1;
    
    bonusFruitX = -1;
    bonusFruitY = -1;
    bonusTimer = 0;
    
    score = 0;
    nTail = 0;
}

static void draw_snake(void) {
    clear_screen();
    
    printf(COLOR_CYAN "====================================================\n" COLOR_RESET);
    printf(COLOR_YELLOW "             RETRO SNAKE GAME CLASSIC\n" COLOR_RESET);
    printf(COLOR_CYAN "====================================================\n" COLOR_RESET);
    printf(COLOR_WHITE " Score: " COLOR_GREEN "%d" COLOR_WHITE "  |  High Score: " COLOR_MAGENTA "%d" COLOR_WHITE "  |  Controls: W/A/S/D or X to exit\n\n" COLOR_RESET, score, highScore);

    for (int i = 0; i < WIDTH + 2; i++) {
        printf(COLOR_BLUE "#" COLOR_RESET);
    }
    printf("\n");

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (j == 0) {
                printf(COLOR_BLUE "#" COLOR_RESET);
            }

            if (i == y && j == x) {
                printf(COLOR_GREEN "O" COLOR_RESET); // Snake Head
            } else if (i == fruitY && j == fruitX) {
                printf(COLOR_RED "@" COLOR_RESET); // Regular Food
            } else if (i == bonusFruitY && j == bonusFruitX) {
                printf(COLOR_YELLOW "$" COLOR_RESET); // Golden Bonus Fruit
            } else {
                int isTail = 0;
                for (int k = 0; k < nTail; k++) {
                    if (tailX[k] == j && tailY[k] == i) {
                        printf(COLOR_GREEN "o" COLOR_RESET); // Snake Body
                        isTail = 1;
                        break;
                    }
                }
                if (!isTail) {
                    printf(" ");
                }
            }

            if (j == WIDTH - 1) {
                printf(COLOR_BLUE "#" COLOR_RESET);
            }
        }
        printf("\n");
    }

    for (int i = 0; i < WIDTH + 2; i++) {
        printf(COLOR_BLUE "#" COLOR_RESET);
    }
    printf("\n");
}

static void input_snake(void) {
    if (custom_kbhit()) {
        int key = custom_getch();
        switch (key) {
            case 'a':
            case 'A':
                if (dir != RIGHT || nTail == 0) dir = LEFT;
                break;
            case 'd':
            case 'D':
                if (dir != LEFT || nTail == 0) dir = RIGHT;
                break;
            case 'w':
            case 'W':
                if (dir != DOWN || nTail == 0) dir = UP;
                break;
            case 's':
            case 'S':
                if (dir != UP || nTail == 0) dir = DOWN;
                break;
            case 'x':
            case 'X':
            case 27: // ESC
                gameOver = 1;
                break;
        }
    }
}

static void logic_snake(void) {
    if (dir == STOP) return;

    int prevX = tailX[0];
    int prevY = tailY[0];
    int prev2X, prev2Y;
    tailX[0] = x;
    tailY[0] = y;

    for (int i = 1; i < nTail; i++) {
        prev2X = tailX[i];
        prev2Y = tailY[i];
        tailX[i] = prevX;
        tailY[i] = prevY;
        prevX = prev2X;
        prevY = prev2Y;
    }

    switch (dir) {
        case LEFT:
            x--;
            break;
        case RIGHT:
            x++;
            break;
        case UP:
            y--;
            break;
        case DOWN:
            y++;
            break;
        default:
            break;
    }

    // Border Collision
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
        gameOver = 1;
        return;
    }

    // Tail Collision
    for (int i = 0; i < nTail; i++) {
        if (tailX[i] == x && tailY[i] == y) {
            gameOver = 1;
            return;
        }
    }

    // Eating Normal Food
    if (x == fruitX && y == fruitY) {
        score += 10;
        if (nTail < MAX_TAIL - 1) {
            nTail++;
        }
        fruitX = (rand() % (WIDTH - 2)) + 1;
        fruitY = (rand() % (HEIGHT - 2)) + 1;

        // Chance to spawn golden bonus fruit ($)
        if (rand() % 4 == 0 && bonusFruitX == -1) {
            bonusFruitX = (rand() % (WIDTH - 2)) + 1;
            bonusFruitY = (rand() % (HEIGHT - 2)) + 1;
            bonusTimer = 40; // frames
        }
    }

    // Eating Bonus Fruit
    if (x == bonusFruitX && y == bonusFruitY) {
        score += 50;
        bonusFruitX = -1;
        bonusFruitY = -1;
        bonusTimer = 0;
    }

    // Bonus fruit timer decrement
    if (bonusTimer > 0) {
        bonusTimer--;
        if (bonusTimer == 0) {
            bonusFruitX = -1;
            bonusFruitY = -1;
        }
    }

    if (score > highScore) {
        highScore = score;
    }
}

void play_snake_game(void) {
    hide_cursor();
    setup_snake();

    while (!gameOver) {
        draw_snake();
        input_snake();
        logic_snake();
        
        // Speed calculation (faster as score increases)
        int speed = 110 - (score / 30) * 10;
        if (speed < 40) speed = 40;
        sleep_ms(speed);
    }

    show_cursor();
    clear_screen();
    print_banner("GAME OVER");
    printf(COLOR_RED "   OOF! The snake crashed!\n" COLOR_RESET);
    printf(COLOR_YELLOW "   Final Score: %d\n" COLOR_RESET, score);
    printf(COLOR_GREEN  "   High Score : %d\n\n" COLOR_RESET, highScore);
    
    printf(COLOR_WHITE "Press any key to return to Main Menu..." COLOR_RESET);
    custom_getch();
}
