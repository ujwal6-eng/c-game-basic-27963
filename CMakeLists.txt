cmake_minimum_required(VERSION 3.10)
project(c_game_basic C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(SOURCES
    src/main.c
    src/utils.c
    src/snake.c
    src/tictactoe.c
    src/hangman.c
    src/guess_number.c
    src/rps.c
)

add_executable(c_game_arcade ${SOURCES})

target_include_directories(c_game_arcade PRIVATE src)
