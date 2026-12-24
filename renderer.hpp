#pragma once
#include "board.hpp"
#include <cstdio>
#ifdef _WIN32
#include <windows.h>
#else
#include <chrono>
#include <thread>
#endif

// ANSI terminal color codes 
namespace Color
{
    const char *RESET = "\033[0m";
    const char *BOLD_WHITE = "\033[1;37m"; // Original puzzle clues
    const char *CYAN = "\033[36m";         // Numbers placed by the solver
    const char *GREEN = "\033[1;32m";      // Cell currently being tried
    const char *RED = "\033[1;31m";        // Cell currently backtracking
    const char *GRAY = "\033[90m";         // Empty '.' cells
}

inline void clearScreen() { printf("\033[2J"); }
inline void hideCursor() { printf("\033[?25l"); }
inline void showCursor() { printf("\033[?25h"); }
inline void enterAltScreen() { printf("\033[?1049h\033[2J\033[H"); }
inline void exitAltScreen()  { printf("\033[?1049l"); }

inline void draw(const Board &board,
                 int activeRow, int activeCol,
                 bool isBacktracking,
                 int calls, int backtracks,
                 int delayMs)
{

    // overwrites the previous frame instead of scrolling down the screen.
    printf("\033[H");

    // Before printing each cell, pick a `const char* color` using an if / else-if chain:
    //   1. If this cell IS (activeRow, activeCol):
    //        use Color::RED if isBacktracking is true, else Color::GREEN
    //   2. Else if board.fixed[row][col] is true:
    //        use Color::BOLD_WHITE
    //   3. Else if board.grid[row][col] != 0:
    //        use Color::CYAN
    //   4. Else (empty cell):
    //        use Color::GRAY
    //
    // Print the cell wrapped in `color` and `Color::RESET` so the `|` walls stay normal:
    //   - Non-zero: printf("%s%d %s", color, board.grid[row][col], Color::RESET);
    //   - Zero:     printf("%s. %s",  color, Color::RESET);
    // Keep your exact `|` and `------+-------+------` divider checks from board.hpp.
    for (int i = 0; i < 81; i++)
    {
        int row = i / 9;
        int col = i % 9;
        const char *color = Color::RESET;

        if (row == activeRow && col == activeCol)
        {
            if (isBacktracking)
            {
                color = Color::RED;
            }
            else
            {
                color = Color::GREEN;
            }
        }
        else if (board.fixed[row][col] == true)
        {
            color = Color::BOLD_WHITE;
        }
        else if (board.grid[row][col] != 0)
        {
            color = Color::CYAN;
        }
        else
        {
            color = Color::GRAY;
        }

        if (board.grid[row][col] != 0)
        {
            printf("%s%d %s", color, board.grid[row][col], Color::RESET);
        }
        else
        {
            printf("%s. %s", color, Color::RESET);
        }

        if (col == 2 || col == 5)
        {
            printf("| ");
        }

        if (col == 8)
        {
            printf("\n");
            if (row == 2 || row == 5)
            {
                printf("------+-------+------\n");
            }
        }
    }

    //   - Print calls and backtracks (add a few trailing spaces after the number
    //     so shorter numbers never leave leftover digits on screen).
    //   - Call `fflush(stdout);` so the terminal updates immediately instead of buffering.
    //   - If `delayMs > 0`, sleep using:
    //     std::this_thread::sleep_for(std::chrono::milliseconds(delayMs));

    printf("\nTotal calls:      %s%d%s   ", Color::BOLD_WHITE, calls, Color::RESET);
    printf("Total backtracks: %s%d%s   ", Color::CYAN, backtracks, Color::RESET);
    fflush(stdout);
    if (delayMs > 0)
    {
        #ifdef _WIN32
            Sleep(delayMs);
        #else
            std::this_thread::sleep_for(std::chrono::milliseconds(delayMs));
        #endif
    }
}