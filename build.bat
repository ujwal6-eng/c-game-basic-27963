@echo off
echo ========================================================
echo   Building C Game Arcade (c-game-basic-27963)
echo ========================================================

gcc --version >nul 2>&1
if %errorlevel% equ 0 (
    echo [INFO] Found GCC. Compiling...
    gcc -Wall -Wextra -std=c99 -O2 src\main.c src\utils.c src\snake.c src\tictactoe.c src\hangman.c src\guess_number.c src\rps.c -o c_game_arcade.exe
    if %errorlevel% equ 0 (
        echo [SUCCESS] Compilation successful! Output: c_game_arcade.exe
        echo Running game...
        c_game_arcade.exe
    ) else (
        echo [ERROR] Compilation failed!
    )
    goto end
)

clang --version >nul 2>&1
if %errorlevel% equ 0 (
    echo [INFO] Found Clang. Compiling...
    clang -Wall -Wextra -std=c99 -O2 src\main.c src\utils.c src\snake.c src\tictactoe.c src\hangman.c src\guess_number.c src\rps.c -o c_game_arcade.exe
    if %errorlevel% equ 0 (
        echo [SUCCESS] Compilation successful! Output: c_game_arcade.exe
        echo Running game...
        c_game_arcade.exe
    ) else (
        echo [ERROR] Compilation failed!
    )
    goto end
)

echo [WARNING] No GCC or Clang compiler found in PATH.
echo Please install MinGW-w64, Clang, or Visual Studio C++ build tools.

:end
pause
