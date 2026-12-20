#include "minesweeper.h"

#include <cassert>
#include <algorithm>

int main() {
    std::map<int, int> numbers = {
        {6, 3}, {7, 1}, {8, 1},
        {10, 1}, {11, 0}, {12, 0},
        {14, 1}, {15, 0}, {16, 0}
    };

    CNF cnf = BuildBoard(numbers);
    assert(cnf.size() == 36);

    std::vector<int> model;
    assert(Solve(cnf, 16, model));
    assert(model[1] == 1);
    assert(model[3] == 1);
    assert(model[9] == 1);

    CNF blocked = cnf;
    Clause blocking_clause;
    for (int i = 1; i <= 16; ++i) {
        blocking_clause.push_back(model[i] == 1 ? -i : i);
    }

    blocked.push_back(blocking_clause);
    std::vector<int> second_model;
    assert(!Solve(blocked, 16, second_model));

    std::map<int, int> changed = numbers;
    changed[10] = 0;
    assert(!IsSatisfiable(changed));
    auto conflicts = MinimalConflicts(changed);
    std::vector<std::vector<int>> expected = {
        {10, 14},
        {6, 7, 10}
    };

    std::sort(conflicts.begin(), conflicts.end());
    std::sort(expected.begin(), expected.end());
    assert(conflicts == expected);
    return 0;
}
