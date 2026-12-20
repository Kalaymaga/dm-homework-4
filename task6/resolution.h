#pragma once

#include <vector>
#include <set>

using ResolutionClause = std::set<int>;

struct ResolutionStep {
    int first_parent;
    int second_parent;
    int pivot;
    ResolutionClause result;
};

inline bool Resolve(const ResolutionClause& first, const ResolutionClause& second,
                    int pivot, ResolutionClause& result) {
    if (!first.count(pivot) || !second.count(-pivot)) {
        return false;
    }
    result.clear();
    for (int literal : first) {
        if (literal != pivot) {
            result.insert(literal);
        }
    }
    for (int literal : second) {
        if (literal != -pivot) {
            result.insert(literal);
        }
    }
    return true;
}

inline bool CheckStep(const std::vector<ResolutionClause>& clauses, const ResolutionStep& step) {
    int first = step.first_parent;
    int second = step.second_parent;
    if (first < 1 || second < 1 || first > static_cast<int>(clauses.size()) ||
        second > static_cast<int>(clauses.size())) {
        return false;
    }

    ResolutionClause result;

    if (!Resolve(clauses[first - 1], clauses[second - 1],
                 step.pivot, result)) {
        return false;
    }
    return result == step.result;
}

inline bool CheckProof(const std::vector<ResolutionClause>& formula, const std::vector<ResolutionStep>& steps) {
    std::vector<ResolutionClause> clauses = formula;
    for (const auto& step : steps) {
        if (!CheckStep(clauses, step)) {
            return false;
        }
        clauses.push_back(step.result);
    }
    return !clauses.empty() && clauses.back().empty();
}
