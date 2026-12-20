#include "tseytin.h"

#include <iostream>

int main() {
    CNF cnf = BuildMiter();
    SaveDimacs("miter.cnf", cnf, 12);
    std::vector<int> model;
    if (!Solve(cnf, 12, model)) {
        std::cout << "UNSAT\n";
        return 0;
    }

    std::cout << "SAT\n";
    std::cout << "x = ";

    for (int i = 4; i >= 1; --i) {
        std::cout << model[i];
    }
    std::cout << "\nshifted = ";
    for (int i = 3; i >= 1; --i) {
        std::cout << model[i];
    }
    std::cout << "0\n";
    return 0;
}
