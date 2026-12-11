# CodeAlpha_SudokuSolver
# CodeAlpha_SudokuSolver

A console-based **Sudoku Solver** developed using C++.

The program solves a standard 9×9 Sudoku puzzle using the **Backtracking Algorithm**. It checks whether a number can be placed in a particular cell without violating Sudoku rules and systematically explores possible solutions until the puzzle is solved.

## Features

- Solves standard 9×9 Sudoku puzzles.
- Uses the Backtracking Algorithm to find solutions.
- Supports custom Sudoku puzzle input.
- Includes a built-in sample Sudoku puzzle.
- Accepts `0` or `.` to represent empty cells.
- Validates input to ensure each row contains exactly 9 characters.
- Checks row, column and 3×3 sub-grid constraints.
- Detects conflicts in the initially provided numbers.
- Displays the original puzzle and solved grid in a formatted layout.
- Reports the number of attempted placements.
- Measures and displays solving time in milliseconds.
- Allows users to solve multiple puzzles in one execution.
- Handles puzzles with no valid solution.

## How It Works

The program uses the **Backtracking Algorithm**, a recursive problem-solving technique.

The algorithm follows these steps:

1. Find the first empty cell in the Sudoku grid.
2. Try placing numbers from 1 to 9 in that cell.
3. Check whether the selected number is valid in its row, column and 3×3 box.
4. If the number is valid, place it and recursively solve the remaining grid.
5. If the selected number leads to an invalid solution, remove it and try the next number.
6. Continue until all empty cells are filled or no valid solution exists.

### Backtracking Algorithm Flow

```text
       Start
         |
         v
   Find Empty Cell
         |
         v
  Is the Grid Full?
      /       \
    Yes        No
     |          |
     v          v
  Solved    Try Numbers 1-9
                |
                v
          Is Number Valid?
             /      \
           Yes       No
            |         |
            v         |
       Place Number   |
            |         |
            v         |
      Recursive Solve |
            |         |
            v         |
       Solution Found?|
         /     \      |
       Yes      No    |
        |        |    |
        v        v    |
      Return   Backtrack
        |        |
        v        v
       End    Try Next Number
```

## Sudoku Rules

A valid Sudoku solution must satisfy these three conditions:

- **Row Rule:** Each row must contain numbers from 1 to 9 without repetition.
- **Column Rule:** Each column must contain numbers from 1 to 9 without repetition.
- **3×3 Box Rule:** Each 3×3 sub-grid must contain numbers from 1 to 9 without repetition.

## Technologies Used

- C++
- C++11
- Backtracking Algorithm
- Recursion
- 2D Arrays
- Input Validation
- File-free console-based execution
- Chrono Library for execution time measurement

## Build and Run

Requires a C++11-compatible compiler such as `g++`.

### Compile

```bash
g++ -std=c++11 -Wall -Wextra -o sudoku sudoku_solver.cpp
```

### Windows (PowerShell)

```powershell
.\sudoku.exe
```

### macOS / Linux

```bash
./sudoku
```

## Sample Input

The program includes a built-in sample Sudoku puzzle.

```text
53..7....
6..195...
.98....6.
8...6...3
4..8.3..1
7...2...6
.6....28.
...419..5
....8..79
```

## Sample Output

```text
====================================
            SUDOKU SOLVER
====================================

Use the built-in sample puzzle? (y/n): y

Puzzle:
+-------+-------+-------+
| 5 3 . | . 7 . | . . . |
| 6 . . | 1 9 5 | . . . |
| . 9 8 | . . . | . 6 . |
+-------+-------+-------+
| 8 . . | . 6 . | . . 3 |
| 4 . . | 8 . 3 | . . 1 |
| 7 . . | . 2 . | . . 6 |
+-------+-------+-------+
| . 6 . | . . . | 2 8 . |
| . . . | 4 1 9 | . . 5 |
| . . . | . 8 . | . 7 9 |
+-------+-------+-------+

Solution:
+-------+-------+-------+
| 5 3 4 | 6 7 8 | 9 1 2 |
| 6 7 2 | 1 9 5 | 3 4 8 |
| 1 9 8 | 3 4 2 | 5 6 7 |
+-------+-------+-------+
| 8 5 9 | 7 6 1 | 4 2 3 |
| 4 2 6 | 8 5 3 | 7 9 1 |
| 7 1 3 | 9 2 4 | 8 5 6 |
+-------+-------+-------+
| 9 6 1 | 5 3 7 | 2 8 4 |
| 2 8 7 | 4 1 9 | 6 3 5 |
| 3 4 5 | 2 8 6 | 1 7 9 |
+-------+-------+-------+

Numbers tried: [calculated at runtime], time: [calculated at runtime] ms

Solve another puzzle? (y/n):
```

*Note: The number of attempted placements and execution time depend on the runtime environment.*

## Input Format

Users can enter a custom Sudoku puzzle row by row.

| Character | Meaning |
|---|---|
| `1-9` | Given Sudoku numbers |
| `0` | Empty cell |
| `.` | Empty cell |

Each row must contain exactly 9 characters. Spaces are ignored.

Example:

```text
Row 1: 53..7....
Row 2: 6..195...
Row 3: .98....6.
```

## Project Structure

```text
CodeAlpha_SudokuSolver/
│
├── sudoku_solver.cpp
└── README.md
```

## Algorithm Complexity

Let N represent the number of empty cells in the Sudoku puzzle.

- **Time Complexity:** Worst-case exponential, approximately O(9^N), since the algorithm may explore multiple candidate numbers for each empty cell.
- **Space Complexity:** O(N) recursion depth for the backtracking calls, with the 9×9 grid requiring constant space.

Actual performance depends on the puzzle and the number of possible combinations explored.

## Author

Smriti Nath

## Internship

CodeAlpha Internship Program
