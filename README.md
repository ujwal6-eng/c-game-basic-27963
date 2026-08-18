# 🎮 C Game Arcade (`c-game-basic-27963`)

A complete, feature-rich retro console game arcade written in **Standard C (C99)** with cross-platform support for **Windows, Linux, and macOS**.

---

## 🕹️ Included Games

1. **🐍 Retro Snake Classic**
   - Real-time smooth snake movement.
   - Normal food (`@`) and golden bonus fruits (`$`).
   - Dynamic difficulty (speed increases as score increases).
   - High score tracking and collision physics.

2. **⭕ Tic-Tac-Toe Championship**
   - **Single Player vs Smart AI**: Powered by the **Minimax algorithm** (unbeatable challenge!).
   - **Two Player Local (PvP)**: Play head-to-head with a friend.

3. **🔤 Hangman Word Challenge**
   - 3 Categories: Computer Science / Programming, Animals, and World Countries.
   - Dynamic ASCII gallows rendering with 6 difficulty attempts.

4. **🔢 Guess The Secret Number**
   - 3 Difficulty Levels: Easy (1-50), Medium (1-100), Hard (1-500).
   - Dynamic feedback with "Hot / Warm / Cold" proximity indicators and score tracking.

5. **✊ Rock Paper Scissors**
   - Classic quick arcade hand game against AI.
   - Live win/loss/draw streak tracking.

---

## 📂 Project Structure

```
c-game-basic-27963/
├── src/
│   ├── main.c           # Entry point and interactive arcade menu
│   ├── utils.h / .c     # Cross-platform console helpers (colors, input, timer)
│   ├── snake.h / .c     # Real-time Snake game engine
│   ├── tictactoe.h / .c # Tic Tac Toe with Minimax AI and 2-Player mode
│   ├── hangman.h / .c   # Hangman word game with ASCII visuals
│   ├── guess_number.h / .c # Number guessing game
│   └── rps.h / .c       # Rock-Paper-Scissors game
├── build.bat            # Windows 1-click build & run script
├── Makefile             # GNU Make build configuration
├── CMakeLists.txt       # CMake project definition
└── README.md            # Documentation and instructions
```

---

## 🚀 How to Build & Run

### Method 1: Using GCC / Clang (Terminal)

```bash
# Compile all source files
gcc -Wall -Wextra -std=c99 -O2 src/*.c -o c_game_arcade

# Run the game
# On Windows:
c_game_arcade.exe

# On Linux / macOS:
./c_game_arcade
```

### Method 2: Using Make

```bash
make
make run
```

### Method 3: Using CMake

```bash
mkdir build && cd build
cmake ..
cmake --build .
```

### Method 4: Windows 1-Click Batch Script

Double-click `build.bat` or run in CMD:
```cmd
build.bat
```

---

## 🎮 Controls

- **Arcade Menu**: Enter number `1-7` and press `[Enter]`.
- **Snake**: `W` (Up), `A` (Left), `S` (Down), `D` (Right), `X` (Quit to menu).
- **Tic-Tac-Toe**: Enter `Row (1-3)` and `Column (1-3)`.
- **Hangman**: Enter any letter `A-Z`.
- **Guess Number**: Enter integer guess.
- **Rock Paper Scissors**: Select `1` (Rock), `2` (Paper), `3` (Scissors).

---

## 📜 License

This project is open-source under the MIT License.
