#ifndef REST_PERIOD_CONSTRAINT_H
#define REST_PERIOD_CONSTRAINT_H

#include "Constraint.h"

// Binary: a doctor on a Night shift cannot work the next morning's Day shift.
class RestPeriodConstraint : public Constraint {
public:
    RestPeriodConstraint(int nightVar, int nextDayVar)
        : Constraint({nightVar, nextDayVar}), night_(nightVar), day_(nextDayVar) {}

    bool isSatisfied(const std::vector<int>& a) const override {
        if (a[night_] == -1 || a[day_] == -1) return true;
        return a[night_] != a[day_];
    }

private:
    int night_;
    int day_;
};

#endif