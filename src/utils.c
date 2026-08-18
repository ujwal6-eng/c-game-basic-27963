#include "utils.h"

void clear_screen(void) {
#ifdef _WIN32
    system("cls");
#else
    printf("\033[H\033[J");
    fflush(stdout);
#endif
}

void sleep_ms(int milliseconds) {
#ifdef _WIN32
    Sleep(milliseconds);
#else
    usleep(milliseconds * 1000);
#endif
}

#ifndef _WIN32
static struct termios orig_termios;
static int raw_mode_active = 0;

static void disable_raw_mode(void) {
    if (raw_mode_active) {
        tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios);
        raw_mode_active = 0;
    }
}

static void enable_raw_mode(void) {
    if (!raw_mode_active) {
        tcgetattr(STDIN_FILENO, &orig_termios);
        atexit(disable_raw_mode);
        struct termios raw = orig_termios;
        raw.c_lflag &= ~(ECHO | ICANON);
        tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
        raw_mode_active = 1;
    }
}
#endif

int custom_kbhit(void) {
#ifdef _WIN32
    return _kbhit();
#else
    struct timeval tv = {0, 0};
    fd_set fds;
    FD_ZERO(&fds);
    FD_SET(STDIN_FILENO, &fds);
    return select(STDIN_FILENO + 1, &fds, NULL, NULL, &tv) == 1;
#endif
}

int custom_getch(void) {
#ifdef _WIN32
    return _getch();
#else
    enable_raw_mode();
    int ch = getchar();
    return ch;
#endif
}

void hide_cursor(void) {
#ifdef _WIN32
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(consoleHandle, &info);
#else
    printf("\033[?25l");
    fflush(stdout);
#endif
}

void show_cursor(void) {
#ifdef _WIN32
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 20;
    info.bVisible = TRUE;
    SetConsoleCursorInfo(consoleHandle, &info);
#else
    printf("\033[?25h");
    fflush(stdout);
#endif
}

void print_banner(const char* title) {
    printf(COLOR_CYAN "====================================================\n" COLOR_RESET);
    printf(COLOR_YELLOW "               %s\n" COLOR_RESET, title);
    printf(COLOR_CYAN "====================================================\n\n" COLOR_RESET);
}

void wait_for_enter(void) {
    printf(COLOR_WHITE "\nPress [ENTER] to continue..." COLOR_RESET);
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}
