#pragma once
#include "board.hpp"
#include "renderer.hpp"

struct SolverStats
{
    int recursiveCalls = 0;
    int backtracks = 0;
};

bool solveNaive(Board &board, SolverStats &stats, bool animate = false, int delayMs = 10)
{
    stats.recursiveCalls++;

    // Loop r from 0..8 and c from 0..8. The moment you hit a 0, save r and c
    // and STOP searching
    int r = -1;
    int c = -1;
    for (int i = 0; i < 9; i++)
    {
        for (int j = 0; j < 9; j++)
        {
            if (board.grid[i][j] == 0)
            {
                r = i, c = j;
                break;
            }
        }

        if (r != -1)
        {
            break;
        }
    }

    // If you scanned the whole board and found NO empty cells, the puzzle is solved!
    if (r == -1 && c == -1)
    {
        return true;
    }

    // Inside the loop, if board.canPlace(row, col, digit) is true:
    //   1. CHOOSE:   Put `digit` into board.grid[row][col].
    //   2. EXPLORE:  Call solveNaive(board, stats).
    //                If that recursive call returns true, immediately return true!
    //   3. UN-CHOOSE: If it returned false, that digit led to a dead end.
    //                 Reset board.grid[row][col] back to 0 and increment stats.backtracks.
    for (int i = 1; i <= 9; i++)
    {
        if (board.canPlace(r, c, i))
        {
            board.grid[r][c] = i;
            if (animate == true)
            {
                draw(board, r, c, false, stats.recursiveCalls, stats.backtracks, delayMs);
            }
            if (solveNaive(board, stats, animate, delayMs))
            {
                return true;
            }
            else
            {
                board.grid[r][c] = 0;
                if (animate == true)
                {
                    draw(board, r, c, true, stats.recursiveCalls, stats.backtracks, delayMs);
                }
                stats.backtracks++;
            }
        }
    }

    // If the loop finishes all digits 1..9 and none of them worked,
    // tell the previous call to backtrack by returning false.
    return false;
}