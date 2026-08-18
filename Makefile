CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -O2
SRC = src/main.c src/utils.c src/snake.c src/tictactoe.c src/hangman.c src/guess_number.c src/rps.c
TARGET = c_game_arcade

ifeq ($(OS),Windows_NT)
    TARGET := $(TARGET).exe
    RM = del /Q /F
else
    RM = rm -f
endif

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

clean:
	$(RM) $(TARGET)

run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run
