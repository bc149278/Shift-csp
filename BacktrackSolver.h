#ifndef BACKTRACK_SOLVER_H
#define BACKTRACK_SOLVER_H

#include <vector>

#include "CSP.h"

struct SolverStats {
    long long nodes = 0;       // recursive calls
    long long backtracks = 0;  // values tried and then abandoned
};

// useMRV = true -> choose the variable with fewest remaining values
// useFC  = true -> forward checking after every assignment
class BacktrackSolver {
public:
    BacktrackSolver(const CSP& csp, bool useMRV, bool useFC)
        : csp_(csp), useMRV_(useMRV), useFC_(useFC) {}

    bool solve(std::vector<int>& solution) {
        stats_ = SolverStats{};
        std::vector<int> assign(csp_.numVars(), -1);
        Domains domains = csp_.initialDomains();

        if (useFC_ && !prefilterUnary(assign, domains)) return false;
        return search(assign, domains, solution);
    }

    const SolverStats& stats() const { return stats_; }

private:
    const CSP& csp_;
    bool useMRV_;
    bool useFC_;
    SolverStats stats_;

    // Remove values that already break a unary constraint
    bool prefilterUnary(std::vector<int>& assign, Domains& domains) {
        for (const auto& c : csp_.constraints()) {
            if (c->scope().size() != 1) continue;
            int v = c->scope()[0];

            std::vector<int> kept;
            for (int value : domains[v]) {
                assign[v] = value;
                if (c->isSatisfied(assign)) kept.push_back(value);
            }
            assign[v] = -1;

            domains[v] = kept;
            if (kept.empty()) return false;
        }
        return true;
    }

    // Pick the next variable to assign
    int selectVariable(const std::vector<int>& assign, const Domains& domains) const {
        int best = -1;
        for (int v = 0; v < csp_.numVars(); v++) {
            if (assign[v] != -1) continue;
            if (!useMRV_) return v;                       // naive: in order
            if (best == -1 || domains[v].size() < domains[best].size())
                best = v;                                 // MRV
        }
        return best;
    }

    // After var is assigned, shrink the domains of unassigned neighbors.
    // If any domain becomes empty, this branch is a dead end.
    bool forwardCheck(int var, std::vector<int>& assign, Domains& domains) {
        for (const Constraint* c : csp_.constraintsOn(var)) {
            if (!c->isSatisfied(assign)) return false;

            for (int other : c->scope()) {
                if (other == var || assign[other] != -1) continue;

                std::vector<int> kept;
                for (int value : domains[other]) {
                    assign[other] = value;
                    if (c->isSatisfied(assign)) kept.push_back(value);
                    assign[other] = -1;
                }
                domains[other] = kept;
                if (kept.empty()) return false;
            }
        }
        return true;
    }

    bool search(std::vector<int>& assign, const Domains& domains,
                std::vector<int>& solution) {
        stats_.nodes++;

        int var = selectVariable(assign, domains);
        if (var == -1) {                       // everything assigned
            if (csp_.isConsistent(assign)) {
                solution = assign;
                return true;
            }
            return false;
        }

        for (int value : domains[var]) {
            assign[var] = value;

            Domains next = domains;
            next[var] = {value};

            bool ok = useFC_ ? forwardCheck(var, assign, next)
                             : csp_.isConsistent(assign);

            if (ok && search(assign, next, solution)) return true;

            stats_.backtracks++;
            assign[var] = -1;
        }
        return false;
    }
};

#endif
