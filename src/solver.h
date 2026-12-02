// The Refrigerator Puzzle Solver, program to solve a refrigerator puzzle
// Copyright (C) 2008-2026 Richel Bilderbeek
// Licensed under the GNU General Public License, version 3 or later.
#ifndef SOLVER_H
#define SOLVER_H

#include "puzzle_piece.h"

#include <functional>
#include <vector>

/// Optional hooks to follow, and cancel, the search
struct solver_callbacks
{
  /// Called for every partial placement tried, in row-major order.
  /// Return false to cancel the search.
  std::function<bool(const std::vector<puzzle_piece>&)> on_try;

  /// Called when the search moves to a new top-left piece and orientation.
  /// 'done' runs from 0 to 'total'.
  std::function<void(int done, int total)> on_progress;
};

/// Solve the 3x3 puzzle by backtracking over all placements and rotations.
/// Returns the nine pieces in row-major order,
/// or an empty vector if there is no solution or the search was cancelled.
std::vector<puzzle_piece> solve(
  const std::vector<puzzle_piece>& pieces,
  const solver_callbacks& callbacks = {}
);

/// Count all solutions, including those that are rotations of each other
int count_solutions(const std::vector<puzzle_piece>& pieces);

#endif // SOLVER_H
