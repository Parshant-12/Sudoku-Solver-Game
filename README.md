# 🧩 C++ Sudoku Master

A feature-rich, console-based Sudoku game written in C++. This project demonstrates the application of data structures (Doubly Linked Lists), algorithms (Backtracking), and file handling to create an interactive gaming experience.

## 🚀 Features

* **Difficulty Levels:** Choose between Easy, Medium, and Hard modes.
* **Undo/Redo System:** Mistakes happen! Navigate through your move history using a custom Doubly Linked List implementation.
* **Persistent Leaderboard:** Your fastest times are saved to `leaderboard.txt` and ranked automatically.
* **Intelligent Hint System:** Stuck? Use one of your 5 hints to reveal the correct number for the next empty cell (adds a time penalty!).
* **Real-time Validation:** The game prevents you from overriding starting numbers and warns you if a move violates Sudoku rules.
* **Backtracking Solver:** Includes a recursive algorithm to validate and solve boards.

## 🛠️ Technical Overview

### Data Structures & Algorithms
* **Doubly Linked List:** Used in the `HistoryManager` class to track `Move` objects, allowing $O(1)$ Undo and Redo operations.
* **Backtracking:** The `solve` function uses a recursive depth-first search (DFS) to find the solution for the board.
* **Bubble Sort:** Used to rank players on the leaderboard by their completion time.



## 🎮 How to Play

1.  **Compile the code:**
    ```bash
    g++ -o sudoku main.cpp
    ```
2.  **Run the executable:**
    ```bash
    ./sudoku
    ```
3.  **Controls:**
    * **Enter Move:** Type `Row` `Col` `Value` (e.g., `1 2 5` to place a 5 at Row 1, Column 2).
    * **Hint:** Type `77` to get help.
    * **Undo:** Type `88` to revert your last move.
    * **Redo:** Type `99` to restore an undone move.
    * **Exit:** Type `0` to quit.

## 📁 Project Structure

* `main.cpp`: Contains the core game logic, `HistoryManager` class, and `Player` struct.
* `leaderboard.txt`: A text file generated at runtime to store player rankings.

## 📝 Rules & Scoring
* The timer starts as soon as the game begins.
* **Penalty:** Each hint used adds **120 seconds** to your final time.
* You cannot change the numbers provided at the start of the game (the "fixed" cells).

---
Developed with ❤️ in C++.
