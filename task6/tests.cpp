#include "resolution.h"

#include <cassert>

int main() {
    std::vector<ResolutionClause> formula = {
        {1, 2},
        {-1, 3},
        {-2, 3},
        {-3}
    };

    std::vector<ResolutionStep> steps = {
        {2, 4, 3, {-1}},
        {3, 4, 3, {-2}},
        {1, 5, 1, {2}},
        {7, 6, 2, {}}
    };

    assert(CheckProof(formula, steps));
    ResolutionStep wrong_step = {2, 4, 3, {1}};
    assert(!CheckStep(formula, wrong_step));
    ResolutionStep missing_parent = {2, 10, 3, {-1}};
    assert(!CheckStep(formula, missing_parent));
    std::vector<ResolutionStep> unfinished = {
        {2, 4, 3, {-1}}
    };

    assert(!CheckProof(formula, unfinished));
    std::vector<ResolutionStep> wrong_proof = steps;
    wrong_proof[0].result = {1};
    assert(!CheckProof(formula, wrong_proof));
    return 0;
}
