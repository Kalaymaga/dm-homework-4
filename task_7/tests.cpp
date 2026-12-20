#include "tseytin.h"

#include <cassert>

bool EvaluateClause(const Clause& clause, const std::vector<int>& values) {
    for (int literal : clause) {
        int variable = std::abs(literal);
        if ((literal > 0 && values[variable] == 1) ||
            (literal < 0 && values[variable] == 0)) {
            return true;
        }
    }
    return false;
}

bool EvaluateCnf(const CNF& cnf, const std::vector<int>& values) {
    for (const auto& clause : cnf) {
        if (!EvaluateClause(clause, values)) {
            return false;
        }
    }
    return true;
}

int main() {
    for (int a = 0; a <= 1; ++a) {
        for (int b = 0; b <= 1; ++b) {
            for (int result = 0; result <= 1; ++result) {
                CNF xor_cnf;
                AddXor(xor_cnf, 1, 2, 3);
                std::vector<int> values(4, 0);
                values[1] = a;
                values[2] = b;
                values[3] = result;
                assert(EvaluateCnf(xor_cnf, values) == (result == (a ^ b)));
                CNF or_cnf;
                AddOr(or_cnf, 1, 2, 3);
                assert(EvaluateCnf(or_cnf, values) == (result == (a | b)));
            }
        }
    }

    CNF cnf = BuildMiter();
    assert(cnf.size() == 27);
    std::vector<int> model;
    assert(Solve(cnf, 12, model));
    assert(model[4] == 1);

    for (int i = 1; i <= 3; ++i) {
        assert(model[i] == 0);
    }
    for (int x = 0; x < 16; ++x) {
        int shifted = (x << 1) & 15;
        shifted >>= 1;
        bool different = shifted != x;
        if (different) {
            assert((x & 8) != 0);
        }
    }
    return 0;
}
