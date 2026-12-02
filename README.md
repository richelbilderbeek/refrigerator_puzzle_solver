# refrigerator_puzzle_solver

[![Build and test](https://github.com/richelbilderbeek/refrigerator_puzzle_solver/actions/workflows/build_and_test.yaml/badge.svg?branch=main)](https://github.com/richelbilderbeek/refrigerator_puzzle_solver/actions/workflows/build_and_test.yaml)

[Go to the nicely rendered website](https://richelbilderbeek.github.io/refrigerator_puzzle_solver/).

Tool to solve a refrigerator (monkey) puzzle, written in C++ with Qt.

![Refrigerator Puzzle Solver](docs/screenshots/refrigerator_puzzle_solver_2_0.png)

## Build

```bash
qmake refrigerator_puzzle_solver.pro
make
./refrigerator_puzzle_solver
```

## Test

```bash
qmake refrigerator_puzzle_solver_test.pro
make
./refrigerator_puzzle_solver_test
```

## History

Written in 2008 using C++ Builder and the VCL library
(see the git history),
ported to C++17 and Qt 6 in 2026.
