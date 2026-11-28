#ifndef CONSTRAINT_H
#define CONSTRAINT_H

#include <utility>
#include <vector>

// Abstract base class: every constraint knows its scope
// (the variables it involves) and whether the assignment satisfies it.
// -1 means "not assigned yet", so an undecided constraint passes.
class Constraint {
public:
    explicit Constraint(std::vector<int> scope) : scope_(std::move(scope)) {}
    virtual ~Constraint() = default;

    virtual bool isSatisfied(const std::vector<int>& assign) const = 0;

    const std::vector<int>& scope() const { return scope_; }

    bool involves(int var) const {
        for (int v : scope_)
            if (v == var) return true;
        return false;
    }

private:
    std::vector<int> scope_;
};

#endif