#pragma once

#include <vector>
#include <string>
#include <fstream>
#include <cstdlib>

using Clause = std::vector<int>;
using CNF = std::vector<Clause>;

inline bool Propagate(const CNF& cnf, std::vector<int>& assignment) {
    bool changed = true;
    while (changed) {
        changed = false;
        for (const auto& clause : cnf) {
            int unassigned = 0;
            int last_literal = 0;
            bool satisfied = false;

            for (int literal : clause) {
                int variable = std::abs(literal);
                int value = assignment[variable];
                if (value == -1) {
                    ++unassigned;
                    last_literal = literal;
                } else if ((literal > 0 && value == 1) || (literal < 0 && value == 0)) {
                    satisfied = true;
                    break;
                }
            }

            if (satisfied) {
                continue;
            }
            if (unassigned == 0) {
                return false;
            }
            if (unassigned == 1) {
                int variable = std::abs(last_literal);
                assignment[variable] = last_literal > 0 ? 1 : 0;
                changed = true;
            }
        }
    }
    return true;
}

inline bool Dpll(const CNF& cnf, std::vector<int>& assignment) {
    if (!Propagate(cnf, assignment)) {
        return false;
    }

    int variable_count = static_cast<int>(assignment.size()) - 1;
    int variable = 0;
    for (int i = 1; i <= variable_count; ++i) {
        if (assignment[i] == -1) {
            variable = i;
            break;
        }
    }

    if (variable == 0) {
        return true;
    }

    for (int value = 0; value <= 1; ++value) {
        std::vector<int> next_assignment = assignment;
        next_assignment[variable] = value;

        if (Dpll(cnf, next_assignment)) {
            assignment = next_assignment;
            return true;
        }
    }
    return false;
}

inline bool Solve(const CNF& cnf, int variable_count, std::vector<int>& model) {
    model.assign(variable_count + 1, -1);
    return Dpll(cnf, model);
}

inline void SaveDimacs(const std::string& path, const CNF& cnf, int variable_count) {
    std::ofstream file(path);
    file << "p cnf " << variable_count << " " << cnf.size() << "\n";
    for (const auto& clause : cnf) {
        for (int literal : clause) {
            file << literal << " ";
        }
        file << "0\n";
    }
}
