#pragma once

#include <cstdint>
#include <iostream>
#include <string>
#include <cmath>

struct Board
{
    int grid[9][9] = {};
    bool fixed[9][9] = {};

    void load(const std::string &puzzle)
    {

        if (puzzle.size() != 81)
            return;
        for (int i = 0; i < 81; i++)
        {
            int row = i / 9;
            int col = i % 9;

            // puzzle[i] is char 0 to 9
            // puzzle[i] - '0' => '5' - '0' => 53-48 = 5;
            grid[row][col] = puzzle[i] - '0';
            if (grid[row][col] != 0) {
                fixed[row][col] = true;
            }
            else {
                fixed[row][col] = false;
            }
        }
    }

    void print() const
    {
        for (int i = 0; i < 81; i++)
        {
            int row = i / 9;
            int col = i % 9;
            if (grid[row][col] != 0)
            {
                printf("%d ", grid[row][col]);
            }
            else
            {
                printf(". ");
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

        printf("\n");
    }

    bool canPlace(int row, int col, int digit) const
    {
        for (int i = 0; i < 9; i++)
        {
            if (grid[row][i] == digit)
            {
                return false;
            }
            if (grid[i][col] == digit)
            {
                return false;
            }
        }

        int startRow = (row / 3) * 3;
        int startCol = (col / 3) * 3;

        for (int i = startRow; i < startRow + 3; i++)
        {
            for (int j = startCol; j < startCol + 3; j++)
            {
                if (grid[i][j] == digit)
                {
                    return false;
                }
            }
        }
        return true;
    }
};