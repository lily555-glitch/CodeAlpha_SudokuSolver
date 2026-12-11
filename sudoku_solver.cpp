/*
 * Sudoku Solver (backtracking)
 * ----------------------------
 * - The grid is a 2D array: int grid[9][9]. 0 means an empty cell.
 * - isValid() checks the row, column and 3x3 box before a number is placed.
 * - solve() fills the first empty cell with each candidate 1-9, then calls
 *   itself on the rest of the grid. If that path fails, it undoes the number
 *   (backtracks) and tries the next candidate.
 *
 * Build:
 *   g++ -std=c++11 -Wall -Wextra -o sudoku sudoku_solver.cpp
 */

#include <chrono>
#include <cstdlib>
#include <iostream>
#include <string>

using namespace std;

const int N = 9;     // grid size
const int BOX = 3;   // size of one sub-grid (box)

typedef int Grid[N][N];

long long placements = 0;  // how many numbers the solver tried to place

// ============================================================================
// Rule checking
// ============================================================================

// Returns true if num can go at (row, col) without breaking any rule.
bool isValid(const Grid g, int row, int col, int num) {
    for (int i = 0; i < N; ++i) {
        if (g[row][i] == num) return false;  // same row
        if (g[i][col] == num) return false;  // same column
    }

    // Top-left corner of the 3x3 box that contains (row, col)
    int boxRow = row - row % BOX;
    int boxCol = col - col % BOX;
    for (int r = 0; r < BOX; ++r)
        for (int c = 0; c < BOX; ++c)
            if (g[boxRow + r][boxCol + c] == num) return false;

    return true;
}

// Finds the next empty cell. Returns false if the grid is full.
bool findEmpty(const Grid g, int &row, int &col) {
    for (row = 0; row < N; ++row)
        for (col = 0; col < N; ++col)
            if (g[row][col] == 0) return true;
    return false;
}

// Checks that the puzzle's given numbers don't already break a rule.
bool givensAreValid(Grid g) {
    for (int r = 0; r < N; ++r) {
        for (int c = 0; c < N; ++c) {
            if (g[r][c] == 0) continue;
            int value = g[r][c];
            g[r][c] = 0;  // temporarily remove it, then check it against the rest
            bool ok = isValid(g, r, c, value);
            g[r][c] = value;
            if (!ok) {
                cout << "Error: the number " << value << " at row " << r + 1
                     << ", column " << c + 1 << " conflicts with another number.\n";
                return false;
            }
        }
    }
    return true;
}

// ============================================================================
// Backtracking solver
// ============================================================================
bool solve(Grid g) {
    int row, col;
    if (!findEmpty(g, row, col)) return true;  // no empty cells left: solved

    for (int num = 1; num <= 9; ++num) {
        if (isValid(g, row, col, num)) {
            g[row][col] = num;  // try this number
            ++placements;

            if (solve(g)) return true;  // the rest of the grid worked out

            g[row][col] = 0;  // dead end: undo and try the next number
        }
    }
    return false;  // no number fits here, so the caller must backtrack
}

// ============================================================================
// Input and output
// ============================================================================
string readLine(const string &prompt) {
    cout << prompt;
    string s;
    if (!getline(cin, s)) {
        cout << "\nInput ended. Exiting.\n";
        exit(0);
    }
    if (!s.empty() && s.back() == '\r') s.pop_back();
    return s;
}

// Reads 9 rows. Each row is 9 characters: 1-9 for a number, 0 or . for empty.
// Spaces are ignored, so "5 3 . . 7 . . . ." works too.
void readPuzzle(Grid g) {
    cout << "Enter the puzzle row by row. Use 1-9 for known numbers and 0 or . for empty cells.\n";
    cout << "Example: 53..7....  (one row, 9 characters)\n";

    for (int r = 0; r < N; ++r) {
        while (true) {
            string raw = readLine("Row " + to_string(r + 1) + ": ");
            string line;
            for (char ch : raw)
                if (ch != ' ') line += ch;

            bool ok = (line.size() == (size_t)N);
            for (size_t c = 0; ok && c < line.size(); ++c) {
                char ch = line[c];
                if (ch == '.' || ch == '0') g[r][c] = 0;
                else if (ch >= '1' && ch <= '9') g[r][c] = ch - '0';
                else ok = false;
            }

            if (ok) break;
            cout << "  Invalid row. Enter exactly 9 characters using 1-9, 0 or '.'.\n";
        }
    }
}

// Loads a sample puzzle from one 81-character string.
void loadSample(Grid g) {
    const string SAMPLE =
        "53..7...." "6..195..." ".98....6." "8...6...3" "4..8.3..1"
        "7...2...6" ".6....28." "...419..5" "....8..79";
    for (int i = 0; i < 81; ++i) {
        char ch = SAMPLE[i];
        g[i / N][i % N] = (ch == '.') ? 0 : ch - '0';
    }
}

void printGrid(const Grid g) {
    const string LINE = "+-------+-------+-------+";
    for (int r = 0; r < N; ++r) {
        if (r % BOX == 0) cout << LINE << "\n";
        for (int c = 0; c < N; ++c) {
            if (c % BOX == 0) cout << "| ";
            if (g[r][c] == 0) cout << ". ";
            else cout << g[r][c] << " ";
        }
        cout << "|\n";
    }
    cout << LINE << "\n";
}

// ============================================================================
// Main
// ============================================================================
int main() {
    cout << "====================================\n";
    cout << "            SUDOKU SOLVER           \n";
    cout << "====================================\n";

    while (true) {
        Grid grid;
        string useSample = readLine("\nUse the built-in sample puzzle? (y/n): ");
        if (useSample == "y" || useSample == "Y") {
            loadSample(grid);
        } else {
            readPuzzle(grid);
        }

        cout << "\nPuzzle:\n";
        printGrid(grid);

        if (!givensAreValid(grid)) {
            cout << "The puzzle cannot be solved because its numbers already conflict.\n";
        } else {
            placements = 0;
            auto start = chrono::steady_clock::now();
            bool solved = solve(grid);
            auto end = chrono::steady_clock::now();
            long long ms = chrono::duration_cast<chrono::milliseconds>(end - start).count();

            if (solved) {
                cout << "\nSolution:\n";
                printGrid(grid);
                cout << "Numbers tried: " << placements << ", time: " << ms << " ms\n";
            } else {
                cout << "\nNo solution exists for this puzzle.\n";
            }
        }

        string again = readLine("\nSolve another puzzle? (y/n): ");
        if (again != "y" && again != "Y") break;
    }

    cout << "Goodbye!\n";
    return 0;
}