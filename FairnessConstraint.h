#ifndef FAIRNESS_CONSTRAINT_H
#define FAIRNESS_CONSTRAINT_H

#include "Constraint.h"

// Global: every doctor must work at least one shift.
// Can only be decided once all shifts are filled.
class FairnessConstraint : public Constraint {
public:
    FairnessConstraint(int numVars, int numDoctors)
        : Constraint(allVars(numVars)), numDoctors_(numDoctors) {}

    bool isSatisfied(const std::vector<int>& a) const override {
        for (int x : a)
            if (x == -1) return true;      // wait until all shifts are filled

        std::vector<bool> worked(numDoctors_, false);
        for (int x : a) worked[x] = true;
        for (bool w : worked)
            if (!w) return false;
        return true;
    }

private:
    static std::vector<int> allVars(int n) {
        std::vector<int> s;
        for (int i = 0; i < n; i++) s.push_back(i);
        return s;
    }

    int numDoctors_;
};

#endif