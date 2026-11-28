#ifndef SPECIALTY_CONSTRAINT_H
#define SPECIALTY_CONSTRAINT_H

#include "Constraint.h"

// Unary: a specific shift must be covered by a specific doctor.
class SpecialtyConstraint : public Constraint {
public:
    SpecialtyConstraint(int var, int doctor)
        : Constraint({var}), var_(var), doctor_(doctor) {}

    bool isSatisfied(const std::vector<int>& a) const override {
        if (a[var_] == -1) return true;
        return a[var_] == doctor_;
    }

private:
    int var_;
    int doctor_;
};

#endif