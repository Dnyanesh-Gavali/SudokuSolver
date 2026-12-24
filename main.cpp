#include <iostream>
#include "board.hpp"
#include "solver.hpp"

int main()
{
    std::string sample =
        "530070000"
        "600195000"
        "098000060"
        "800060003"
        "400803001"
        "700020006"
        "060000280"
        "000419005"
        "000080079";

    Board board;

    board.load(sample);
    board.print();
    SolverStats ss;
    
    clearScreen();
    enterAltScreen();
    hideCursor();
    bool solved = solveNaive(board, ss, true, 5);
    showCursor();
    exitAltScreen();

    if (solved) {
        std::cout << "Solved!\n\n";
        board.print();
        std::cout << "Recursive calls: " << ss.recursiveCalls << "\n";
        std::cout << "Backtracks:      " << ss.backtracks << "\n";
    }
    else {
        std::cout << "No solution found.\n";
    }

    return 0;
}