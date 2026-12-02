// The Refrigerator Puzzle Solver, program to solve a refrigerator puzzle
// Copyright (C) 2008-2026 Richel Bilderbeek
// Licensed under the GNU General Public License, version 3 or later.
#include "solver.h"

#include <cassert>
#include <stdexcept>

namespace {

/// Does the piece fit when appended to the row-major placement?
bool fits_next(const std::vector<puzzle_piece>& used, const puzzle_piece& p)
{
  const int index = static_cast<int>(used.size());
  if (index >= 3 && !does_fit(used[index - 3].get_bottom(), p.get_top()))
  {
    return false;
  }
  if (index % 3 != 0 && !does_fit(used[index - 1].get_right(), p.get_left()))
  {
    return false;
  }
  return true;
}

enum class search_result { solved, not_found, cancelled };

/// Backtracking search.
/// When 'solutions' is non-null, all solutions are collected
/// and the search does not stop at the first one.
search_result backtrack(
  std::vector<puzzle_piece>& used,
  std::vector<puzzle_piece>& left,
  const solver_callbacks& callbacks,
  std::vector<std::vector<puzzle_piece>>* solutions
)
{
  if (callbacks.on_try && !callbacks.on_try(used))
  {
    return search_result::cancelled;
  }
  if (left.empty())
  {
    if (solutions)
    {
      solutions->push_back(used);
      return search_result::not_found;
    }
    return search_result::solved;
  }
  const int n_left = static_cast<int>(left.size());
  for (int i = 0; i != n_left; ++i)
  {
    puzzle_piece candidate = left[i];
    for (int r = 0; r != 4; ++r, candidate.rotate())
    {
      if (used.empty() && callbacks.on_progress)
      {
        callbacks.on_progress((i * 4) + r, n_left * 4);
      }
      if (!fits_next(used, candidate)) continue;

      used.push_back(candidate);
      left.erase(left.begin() + i);
      const search_result result = backtrack(used, left, callbacks, solutions);
      if (result != search_result::not_found) return result;
      left.insert(left.begin() + i, used.back());
      used.pop_back();
    }
  }
  return search_result::not_found;
}

} // namespace

std::vector<puzzle_piece> solve(
  const std::vector<puzzle_piece>& pieces,
  const solver_callbacks& callbacks
)
{
  if (pieces.size() != 9)
  {
    throw std::invalid_argument("Need exactly nine puzzle pieces");
  }
  std::vector<puzzle_piece> used;
  std::vector<puzzle_piece> left = pieces;
  const search_result result = backtrack(used, left, callbacks, nullptr);
  if (callbacks.on_progress) callbacks.on_progress(36, 36);
  if (result == search_result::solved)
  {
    assert(does_fit(used));
    return used;
  }
  return {};
}

int count_solutions(const std::vector<puzzle_piece>& pieces)
{
  if (pieces.size() != 9)
  {
    throw std::invalid_argument("Need exactly nine puzzle pieces");
  }
  std::vector<puzzle_piece> used;
  std::vector<puzzle_piece> left = pieces;
  std::vector<std::vector<puzzle_piece>> solutions;
  backtrack(used, left, {}, &solutions);
  return static_cast<int>(solutions.size());
}
