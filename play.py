import os
import sys
import subprocess
import time
import random

COLOR_RESET   = "\033[0m"
COLOR_RED     = "\033[1;31m"
COLOR_GREEN   = "\033[1;32m"
COLOR_YELLOW  = "\033[1;33m"
COLOR_BLUE    = "\033[1;34m"
COLOR_MAGENTA = "\033[1;35m"
COLOR_CYAN    = "\033[1;36m"
COLOR_WHITE   = "\033[1;37m"

def clear_screen():
    os.system('cls' if os.name == 'nt' else 'clear')

def print_banner(title):
    print(f"{COLOR_CYAN}===================================================={COLOR_RESET}")
    print(f"{COLOR_YELLOW}               {title}{COLOR_RESET}")
    print(f"{COLOR_CYAN}====================================================\n{COLOR_RESET}")

def wait_enter():
    input(f"{COLOR_WHITE}\nPress [ENTER] to continue...{COLOR_RESET}")

# 1. Snake Game
def play_snake():
    clear_screen()
    print_banner("RETRO SNAKE GAME")
    width, height = 25, 12
    x, y = width // 2, height // 2
    fx, fy = random.randint(1, width - 2), random.randint(1, height - 2)
    score = 0
    tail = []
    
    print(f"{COLOR_GREEN}Snake game simulation mode. Enter moves (w=up, s=down, a=left, d=right, q=quit):{COLOR_RESET}")
    while True:
        clear_screen()
        print(f"{COLOR_CYAN}Score: {COLOR_GREEN}{score}{COLOR_CYAN} | Press 'q' to return to menu{COLOR_RESET}\n")
        
        for i in range(width + 2):
            print(f"{COLOR_BLUE}#{COLOR_RESET}", end="")
        print()
        
        for r in range(height):
            for c in range(width):
                if c == 0:
                    print(f"{COLOR_BLUE}#{COLOR_RESET}", end="")
                if r == y and c == x:
                    print(f"{COLOR_GREEN}O{COLOR_RESET}", end="")
                elif r == fy and c == fx:
                    print(f"{COLOR_RED}@{COLOR_RESET}", end="")
                elif (c, r) in tail:
                    print(f"{COLOR_GREEN}o{COLOR_RESET}", end="")
                else:
                    print(" ", end="")
                if c == width - 1:
                    print(f"{COLOR_BLUE}#{COLOR_RESET}", end="")
            print()
            
        for i in range(width + 2):
            print(f"{COLOR_BLUE}#{COLOR_RESET}", end="")
        print()
        
        move = input(f"{COLOR_YELLOW}Enter move (w/a/s/d or q): {COLOR_RESET}").lower().strip()
        if move == 'q':
            break
        if move not in ['w', 'a', 's', 'd']:
            continue
            
        tail.insert(0, (x, y))
        if move == 'w': y -= 1
        elif move == 's': y += 1
        elif move == 'a': x -= 1
        elif move == 'd': x += 1
        
        if x < 0 or x >= width or y < 0 or y >= height or (x, y) in tail:
            print(f"{COLOR_RED}\n💥 Game Over! Final Score: {score}{COLOR_RESET}")
            wait_enter()
            break
            
        if x == fx and y == fy:
            score += 10
            fx, fy = random.randint(1, width - 2), random.randint(1, height - 2)
        else:
            if tail:
                tail.pop()

# 2. Tic-Tac-Toe
def play_tictactoe():
    board = [[' ']*3 for _ in range(3)]
    
    def check_win(p):
        for i in range(3):
            if board[i][0] == board[i][1] == board[i][2] == p: return True
            if board[0][i] == board[1][i] == board[2][i] == p: return True
        if board[0][0] == board[1][1] == board[2][2] == p: return True
        if board[0][2] == board[1][1] == board[2][0] == p: return True
        return False
        
    def print_b():
        clear_screen()
        print_banner("TIC-TAC-TOE CHAMPIONSHIP")
        print(f"{COLOR_CYAN}       Columns:  1   2   3{COLOR_RESET}")
        print("               -------------")
        for i in range(3):
            print(f"{COLOR_CYAN}     Row {i+1}   | {COLOR_RESET}", end="")
            for j in range(3):
                col = COLOR_RED if board[i][j] == 'X' else COLOR_GREEN
                print(f"{col}{board[i][j]}{COLOR_RESET} | ", end="")
            print("\n               -------------")
            
    p = 'X'
    while True:
        print_b()
        try:
            inp = input(f"{COLOR_WHITE}Player {p}'s Turn! Enter Row (1-3) & Col (1-3) e.g. '1 2': {COLOR_RESET}").split()
            if len(inp) != 2: continue
            r, c = int(inp[0]) - 1, int(inp[1]) - 1
            if not (0 <= r <= 2 and 0 <= c <= 2) or board[r][c] != ' ':
                print(f"{COLOR_RED}Invalid move! Spot occupied or out of bounds.{COLOR_RESET}")
                time.sleep(1)
                continue
            board[r][c] = p
            if check_win(p):
                print_b()
                print(f"{COLOR_GREEN}\n🎉 Player {p} WINS THE MATCH!{COLOR_RESET}")
                wait_enter()
                break
            if all(cell != ' ' for row in board for cell in row):
                print_b()
                print(f"{COLOR_YELLOW}\n🤝 It's a DRAW!{COLOR_RESET}")
                wait_enter()
                break
            p = 'O' if p == 'X' else 'X'
        except Exception:
            continue

# 3. Hangman
def play_hangman():
    words = ["POINTER", "COMPILER", "ALGORITHM", "VARIABLE", "FUNCTION", "PYTHON", "DEVELOPER"]
    target = random.choice(words)
    guessed = set()
    tries = 6
    while tries > 0:
        clear_screen()
        print_banner("HANGMAN WORD CHALLENGE")
        print(f"Tries Remaining: {COLOR_YELLOW}{tries}{COLOR_RESET}")
        print(f"Guessed: {COLOR_CYAN}{' '.join(sorted(guessed))}{COLOR_RESET}\n")
        
        display = " ".join([ch if ch in guessed else "_" for ch in target])
        print(f"Word: {COLOR_GREEN}{display}{COLOR_RESET}\n")
        
        if "_" not in display:
            print(f"{COLOR_GREEN}🏆 CONGRATULATIONS! You solved the word '{target}'!{COLOR_RESET}")
            wait_enter()
            return
            
        g = input("Guess a letter: ").upper().strip()
        if not g or len(g) != 1 or not g.isalpha():
            continue
        if g in guessed:
            print(f"Already guessed {g}")
            time.sleep(1)
            continue
        guessed.add(g)
        if g not in target:
            tries -= 1
            
    clear_screen()
    print_banner("HANGMAN RESULT")
    print(f"{COLOR_RED}💀 Game Over! The word was: {target}{COLOR_RESET}")
    wait_enter()

# 4. Guess Number
def play_guess():
    secret = random.randint(1, 100)
    attempts = 0
    max_attempts = 7
    clear_screen()
    print_banner("GUESS THE NUMBER (1-100)")
    while attempts < max_attempts:
        try:
            guess = int(input(f"[Attempt {attempts+1}/{max_attempts}] Enter guess: "))
            attempts += 1
            if guess == secret:
                print(f"{COLOR_GREEN}🎉 BINGO! You guessed {secret} in {attempts} attempts!{COLOR_RESET}")
                wait_enter()
                return
            diff = abs(secret - guess)
            hint = "Higher 📈" if guess < secret else "Lower 📉"
            temp = "🔥 (Burning Hot!)" if diff <= 3 else ("☀️ (Warm)" if diff <= 10 else "❄️ (Cold)")
            print(f"{COLOR_YELLOW}{hint} {temp}{COLOR_RESET}\n")
        except ValueError:
            print("Please enter a valid number!")
    print(f"{COLOR_RED}❌ Out of attempts! Secret was {secret}{COLOR_RESET}")
    wait_enter()

# 5. RPS
def play_rps():
    choices = ["Rock", "Paper", "Scissors"]
    p_score, c_score = 0, 0
    while True:
        clear_screen()
        print_banner("ROCK - PAPER - SCISSORS")
        print(f"{COLOR_CYAN}Score: Player {p_score} | Computer {c_score}{COLOR_RESET}\n")
        print("[1] ✊ Rock\n[2] ✋ Paper\n[3] ✌️  Scissors\n[4] Exit\n")
        c = input("Choose (1-4): ").strip()
        if c == '4': break
        if c not in ['1', '2', '3']: continue
        user = int(c) - 1
        comp = random.randint(0, 2)
        print(f"\nYou chose: {choices[user]} | Computer chose: {choices[comp]}")
        if user == comp:
            print(f"{COLOR_YELLOW}🤝 It's a draw!{COLOR_RESET}")
        elif (user == 0 and comp == 2) or (user == 1 and comp == 0) or (user == 2 and comp == 1):
            print(f"{COLOR_GREEN}🎉 You win this round!{COLOR_RESET}")
            p_score += 1
        else:
            print(f"{COLOR_RED}🤖 Computer wins this round!{COLOR_RESET}")
            c_score += 1
        wait_enter()

def main():
    # If compiled executable exists, give option to run it
    if os.path.exists("c_game_arcade.exe"):
        print("[INFO] Found compiled c_game_arcade.exe! Launching native binary...")
        subprocess.run(["c_game_arcade.exe"])
        return
        
    while True:
        clear_screen()
        print(f"{COLOR_CYAN}╔══════════════════════════════════════════════════════╗{COLOR_RESET}")
        print(f"{COLOR_CYAN}║{COLOR_YELLOW}               C - GAME - B A S I C                   {COLOR_CYAN}║{COLOR_RESET}")
        print(f"{COLOR_CYAN}║{COLOR_WHITE}         Classic Terminal Game Arcade                 {COLOR_CYAN}║{COLOR_RESET}")
        print(f"{COLOR_CYAN}╚══════════════════════════════════════════════════════╝\n{COLOR_RESET}")
        print(f"{COLOR_GREEN}  [1] 🐍 Retro Snake Classic{COLOR_RESET}")
        print(f"{COLOR_GREEN}  [2] ⭕ Tic-Tac-Toe Championship{COLOR_RESET}")
        print(f"{COLOR_GREEN}  [3] 🔤 Hangman Word Challenge{COLOR_RESET}")
        print(f"{COLOR_GREEN}  [4] 🔢 Guess The Secret Number{COLOR_RESET}")
        print(f"{COLOR_GREEN}  [5] ✊ Rock Paper Scissors{COLOR_RESET}")
        print(f"{COLOR_RED}  [6] 🚪 Exit{COLOR_RESET}\n")
        
        choice = input(f"{COLOR_YELLOW}Select an option (1-6): {COLOR_RESET}").strip()
        if choice == '1': play_snake()
        elif choice == '2': play_tictactoe()
        elif choice == '3': play_hangman()
        elif choice == '4': play_guess()
        elif choice == '5': play_rps()
        elif choice == '6':
            print(f"{COLOR_GREEN}\nThanks for playing! Goodbye!{COLOR_RESET}")
            break

if __name__ == '__main__':
    main()
