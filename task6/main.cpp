#include "resolution.h"

#include <iostream>
#include <fstream>

int main() {
    std::ifstream file("task6/input.txt");
    if (!file) {
        file.open("input.txt");
    }

    if (!file) {
        return 1;
    }
    int variable_count;
    int clause_count;
    file >> variable_count >> clause_count;
    std::vector<ResolutionClause> formula;

    for (int i = 0; i < clause_count; ++i) {
        int size;
        file >> size;
        ResolutionClause clause;
        for (int j = 0; j < size; ++j) {
            int literal;
            file >> literal;
            clause.insert(literal);
        }
        formula.push_back(clause);
    }

    int step_count;
    file >> step_count;
    std::vector<ResolutionStep> steps;
    for (int i = 0; i < step_count; ++i) {
        ResolutionStep step;
        int size;

        file >> step.first_parent
             >> step.second_parent
             >> step.pivot
             >> size;

        for (int j = 0; j < size; ++j) {
            int literal;
            file >> literal;
            step.result.insert(literal);
        }
        steps.push_back(step);
    }

    std::vector<ResolutionClause> clauses = formula;

    for (const auto& step : steps) {
        bool valid = CheckStep(clauses, step);
        std::cout << (valid ? "OK" : "ERROR") << "\n";
        if (!valid) {
            return 0;
        }
        clauses.push_back(step.result);
    }
    std::cout << (CheckProof(formula, steps) ? "PROOF OK" : "PROOF ERROR")
              << "\n";
    return 0;
}
