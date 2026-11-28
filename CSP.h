#ifndef CSP_H
#define CSP_H

#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "Constraint.h"

// Domains[v] = list of values still allowed for variable v
using Domains = std::vector<std::vector<int>>;

// Holds the variables, the domain values, and the constraints.
class CSP {
public:
    CSP(std::vector<std::string> varNames, std::vector<std::string> valueNames)
        : varNames_(std::move(varNames)), valueNames_(std::move(valueNames)) {}

    void addConstraint(std::unique_ptr<Constraint> c) {
        constraints_.push_back(std::move(c));
    }

    int numVars() const { return static_cast<int>(varNames_.size()); }
    int numValues() const { return static_cast<int>(valueNames_.size()); }
    const std::string& varName(int v) const { return varNames_[v]; }
    const std::string& valueName(int x) const { return valueNames_[x]; }

    const std::vector<std::unique_ptr<Constraint>>& constraints() const {
        return constraints_;
    }

    // Every value is allowed for every variable at the start
    Domains initialDomains() const {
        Domains d(numVars());
        for (int v = 0; v < numVars(); v++)
            for (int x = 0; x < numValues(); x++)
                d[v].push_back(x);
        return d;
    }

    // All constraints that mention a given variable
    std::vector<const Constraint*> constraintsOn(int var) const {
        std::vector<const Constraint*> result;
        for (const auto& c : constraints_)
            if (c->involves(var)) result.push_back(c.get());
        return result;
    }

    bool isConsistent(const std::vector<int>& assign) const {
        for (const auto& c : constraints_)
            if (!c->isSatisfied(assign)) return false;
        return true;
    }

private:
    std::vector<std::string> varNames_;
    std::vector<std::string> valueNames_;
    std::vector<std::unique_ptr<Constraint>> constraints_;
};

#endif