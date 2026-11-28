# Assignment 4: Constraint Satisfaction Problems (CSPs)

## Overview

This project models a hospital shift scheduling problem as a Constraint Satisfaction Problem (CSP) and solves it with two backtracking solvers:

- **Baseline:** naive backtracking, with no heuristics and no forward checking.
- **MRV + Forward Checking:** backtracking with the Minimum Remaining Values heuristic and forward checking.

The problem is Option A from the assignment: 3 doctors (Adams, Baker, Clark) must cover 6 shifts over a holiday weekend (Fri-Day, Fri-Night, Sat-Day, Sat-Night, Sun-Day, Sun-Night).

No third-party CSP libraries are used. All components are implemented from scratch in C++17.

## Files

- `Constraint.h`: the abstract base class for all constraints.
- `RestPeriodConstraint.h`: binary constraint (a doctor on a night shift cannot work the next morning's day shift).
- `SpecialtyConstraint.h`: unary constraint (Dr. Adams must cover Sat-Night).
- `FairnessConstraint.h`: global constraint (every doctor works at least one shift).
- `CSP.h`: stores variables, domains, and constraints.
- `BacktrackSolver.h`: backtracking search with MRV and forward checking.
- `main.cpp`: builds the three scenarios, measures time, and prints results.
- `README.md`: this file.

## Requirements

- A C++17 compiler, such as `g++` (version 7 or newer) or MSVC.
- No external libraries.

## Compile and Run

### Linux / macOS / MinGW (terminal)

From inside the project folder:

```bash
g++ -std=c++17 -O2 main.cpp -o shift_csp
./shift_csp
```

On Windows, run `shift_csp.exe` instead of `./shift_csp`.

### Windows (Code::Blocks)

1. Create a new Console Application project (C++).
2. Copy all the `.h` files and `main.cpp` into the project folder and add them to the project.
3. Press **Build and Run** (F9).

## Expected Output

The program runs three scenarios, and each one runs both solvers:

- **S1: all constraints.** Both solvers find a valid schedule.
- **S2: without Fairness.** Both solvers find a valid schedule.
- **S3: conflicting Specialty.** Sat-Night is required to be both Adams and Baker, so no solution exists.

For each run, the program prints the result, the number of nodes explored, the number of backtracks, and the elapsed time in microseconds. Node and backtrack counts are stable across runs; timing values vary.

## Changing the Constraints

Constraints are defined in `buildSchedule` inside `main.cpp`. To experiment:

- Remove or add a `RestPeriodConstraint` to change the rest rules.
- Change the target of `SpecialtyConstraint` to change which doctor covers a shift.
- Set `withFairness` to `false` in the scenario list to disable the fairness constraint.