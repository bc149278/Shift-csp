#include <chrono>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

#include "Constraint.h"
#include "RestPeriodConstraint.h"
#include "SpecialtyConstraint.h"
#include "FairnessConstraint.h"
#include "CSP.h"
#include "BacktrackSolver.h"

using namespace std;

// ============================================================
//  BUILD A PROBLEM INSTANCE
// ============================================================

CSP buildSchedule(bool withFairness, bool conflictingSpecialty) {
    vector<string> doctors = {"Adams", "Baker", "Clark"};
    vector<string> shifts  = {"Fri-Day", "Fri-Night", "Sat-Day",
                              "Sat-Night", "Sun-Day", "Sun-Night"};

    const int FRI_DAY = 0, FRI_NIGHT = 1, SAT_DAY = 2;
    const int SAT_NIGHT = 3, SUN_DAY = 4, SUN_NIGHT = 5;
    const int ADAMS = 0, BAKER = 1;

    CSP csp(shifts, doctors);
    csp.addConstraint(make_unique<RestPeriodConstraint>(FRI_NIGHT, SAT_DAY));
    csp.addConstraint(make_unique<RestPeriodConstraint>(SAT_NIGHT, SUN_DAY));
    csp.addConstraint(make_unique<SpecialtyConstraint>(SAT_NIGHT, ADAMS));

    if (conflictingSpecialty)
        csp.addConstraint(make_unique<SpecialtyConstraint>(SAT_NIGHT, BAKER));

    if (withFairness)
        csp.addConstraint(make_unique<FairnessConstraint>(csp.numVars(), csp.numValues()));

    return csp;
}

// ============================================================
//  RUN ONE SOLVER AND MEASURE TIME
// ============================================================

struct RunResult {
    bool found;
    long long nodes;
    long long backtracks;
    long long microseconds;
};

RunResult timedRun(const CSP& csp, bool mrv, bool fc) {
    BacktrackSolver solver(csp, mrv, fc);
    vector<int> solution;

    auto start = chrono::steady_clock::now();
    bool found = solver.solve(solution);
    auto end = chrono::steady_clock::now();

    RunResult r;
    r.found = found;
    r.nodes = solver.stats().nodes;
    r.backtracks = solver.stats().backtracks;
    r.microseconds = chrono::duration_cast<chrono::microseconds>(end - start).count();
    return r;
}

void printRun(const string& label, const RunResult& r) {
    cout << "  " << label << "\n"
         << "    Result:      " << (r.found ? "solution found" : "no solution") << "\n"
         << "    Nodes:       " << r.nodes << "\n"
         << "    Backtracks:  " << r.backtracks << "\n"
         << "    Time:        " << r.microseconds << " microseconds\n";
}

// ============================================================
//  MAIN
// ============================================================

int main() {
    struct Scenario {
        string name;
        bool withFairness;
        bool conflictingSpecialty;
    };

    vector<Scenario> scenarios = {
        {"S1: all constraints",       true,  false},
        {"S2: without Fairness",      false, false},
        {"S3: conflicting Specialty", true,  true},
    };

    for (const auto& s : scenarios) {
        CSP csp = buildSchedule(s.withFairness, s.conflictingSpecialty);

        cout << "=== " << s.name << " ===\n";
        printRun("Baseline (naive)",       timedRun(csp, false, false));
        printRun("MRV + Forward Checking", timedRun(csp, true,  true));
        cout << "\n";
    }

    cin.get();   // keeps the console open in Code::Blocks
    return 0;
}