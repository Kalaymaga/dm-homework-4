#include "minesweeper.h"

#include <iostream>

int main() {
    std::map<int, int> numbers = {
        {6, 3}, {7, 1}, {8, 1},
        {10, 1}, {11, 0}, {12, 0},
        {14, 1}, {15, 0}, {16, 0}
    };

    CNF cnf = BuildBoard(numbers);
    SaveDimacs("field.cnf", cnf, 16);

    std::vector<int> model;
    if (!Solve(cnf, 16, model)) {
        std::cout << "UNSAT\n";
        return 0;
    }

    std::cout << "SAT\n";

    for (int i = 1; i <= 16; ++i) {
        if (model[i] == 1) {
            std::cout << i << " ";
        }
    }
    std::cout << "\n";
    return 0;
}
