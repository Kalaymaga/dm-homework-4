#pragma once

#include "../common/sat.h"

#include <map>
#include <vector>
#include <algorithm>
#include <cstdlib>

inline int CellId(int row, int column) {
    return row * 4 + column + 1;
}

inline void AddCombinations(const std::vector<int>& variables, int target, int index, Clause& current,
                            CNF& cnf, int sign) {
    if (static_cast<int>(current.size()) == target) {
        cnf.push_back(current);
        return;
    }
    for (int i = index; i < static_cast<int>(variables.size()); ++i) {
        current.push_back(sign * variables[i]);
        AddCombinations(variables, target, i + 1, current, cnf, sign);
        current.pop_back();
    }
}

inline void AddExactly(const std::vector<int>& variables, int count, CNF& cnf) {
    int size = static_cast<int>(variables.size());
    if (count < 0 || count > size) {
        cnf.push_back({});
        return;
    }
    if (count < size) {
        Clause current;
        AddCombinations(variables, count + 1, 0, current, cnf, -1);
    }
    if (count > 0) {
        Clause current;
        AddCombinations(variables, size - count + 1, 0, current, cnf, 1);
    }
}

inline CNF BuildBoard(const std::map<int, int>& numbers) {
    CNF cnf;
    for (const auto& [cell, count] : numbers) {
        cnf.push_back({-cell});
    }

    for (const auto& [cell, count] : numbers) {
        int row = (cell - 1) / 4;
        int column = (cell - 1) % 4;
        std::vector<int> neighbours;
        for (int dr = -1; dr <= 1; ++dr) {
            for (int dc = -1; dc <= 1; ++dc) {
                if (dr == 0 && dc == 0) {
                    continue;
                }

                int next_row = row + dr;
                int next_column = column + dc;
                if (next_row < 0 || next_row >= 4 || next_column < 0 || next_column >= 4) {
                    continue;
                }

                int neighbour = CellId(next_row, next_column);
                if (!numbers.count(neighbour)) {
                    neighbours.push_back(neighbour);
                }
            }
        }
        AddExactly(neighbours, count, cnf);
    }
    return cnf;
}

inline bool IsSatisfiable(const std::map<int, int>& numbers) {
    CNF cnf = BuildBoard(numbers);
    std::vector<int> model;
    return Solve(cnf, 16, model);
}

inline std::vector<std::vector<int>> MinimalConflicts(
    const std::map<int, int>& numbers) {
    std::vector<int> cells;
    for (const auto& [cell, count] : numbers) {
        cells.push_back(cell);
    }

    std::vector<std::vector<int>> conflicts;
    int size = static_cast<int>(cells.size());
    for (int mask = 1; mask < (1 << size); ++mask) {
        std::vector<int> subset;
        std::map<int, int> selected;
        for (int i = 0; i < size; ++i) {
            if (mask & (1 << i)) {
                subset.push_back(cells[i]);
                selected[cells[i]] = numbers.at(cells[i]);
            }
        }
        if (IsSatisfiable(selected)) {
            continue;
        }

        bool minimal = true;
        for (int cell : subset) {
            std::map<int, int> smaller = selected;
            smaller.erase(cell);
            if (!IsSatisfiable(smaller)) {
                minimal = false;
                break;
            }
        }
        if (minimal) {
            conflicts.push_back(subset);
        }
    }
    return conflicts;
}
