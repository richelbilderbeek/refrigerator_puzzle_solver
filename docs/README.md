# Refrigerator Puzzle Solver

Solves a certain refrigerator puzzle:
nine square pieces, each showing halves of beetles and worms on its edges,
must be placed in a 3x3 grid so that all touching halves form complete animals.

Refrigerator Puzzle Solver is one of [Richèl Bilderbeek's tools](https://richelbilderbeek.github.io/tools/).

![Refrigerator Puzzle Solver](screenshots/refrigerator_puzzle_solver_2_0.png)

## Usage

- Click **Solve** to find a solution
- Tick **Display search** to watch every placement being tried
- Click **About** for the legend of abbreviations

Abbreviation|Full name
------------|-----------------
GH          |Green beetle head
GT          |Green beetle tail
BH          |Brown beetle head
BT          |Brown beetle tail
WS          |Worm short end
WL          |Worm long end
HH          |Hairy worm head
HT          |Hairy worm tail

## How it works

The solver uses backtracking:
it places pieces one by one, row by row,
trying every remaining piece in each of its four orientations,
and only continues when the new piece fits its neighbours
above and to the left.

## History

Version|Year|Description
-------|----|------------------------------------
1.0    |2008|Written in C++ Builder using the VCL
2.0    |2026|Ported to C++17 and Qt 6

## Links

- [Source code](https://github.com/richelbilderbeek/refrigerator_puzzle_solver)
- [Richèl Bilderbeek's tools](https://richelbilderbeek.github.io/tools/)
