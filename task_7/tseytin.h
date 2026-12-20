#pragma once

#include "../common/sat.h"

inline void AddXor(CNF& cnf, int a, int b, int result) {
    cnf.push_back({a, b, -result});
    cnf.push_back({a, -b, result});
    cnf.push_back({-a, b, result});
    cnf.push_back({-a, -b, -result});
}

inline void AddOr(CNF& cnf, int a, int b, int result) {
    cnf.push_back({-a, result});
    cnf.push_back({-b, result});
    cnf.push_back({a, b, -result});
}

inline CNF BuildMiter() {
    CNF cnf;
    cnf.push_back({-5});

    AddXor(cnf, 1, 1, 6);
    AddXor(cnf, 2, 2, 7);
    AddXor(cnf, 3, 3, 8);
    AddXor(cnf, 5, 4, 9);

    AddOr(cnf, 6, 7, 10);
    AddOr(cnf, 10, 8, 11);
    AddOr(cnf, 11, 9, 12);

    cnf.push_back({12});
    return cnf;
}
