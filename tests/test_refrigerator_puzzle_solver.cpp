// The Refrigerator Puzzle Solver, program to solve a refrigerator puzzle
// Copyright (C) 2008-2026 Richel Bilderbeek
// Licensed under the GNU General Public License, version 3 or later.
#include "puzzle_piece.h"
#include "solver.h"

#include <QtTest>
#include <algorithm>
#include <set>

class test_refrigerator_puzzle_solver : public QObject
{
  Q_OBJECT

private slots:
  void pictures_have_unique_abbreviations()
  {
    std::set<std::string> s;
    for (const picture p : get_all_pictures()) s.insert(to_str(p));
    QCOMPARE(s.size(), get_all_pictures().size());
  }

  void each_picture_fits_exactly_one_other()
  {
    for (const picture a : get_all_pictures())
    {
      int n_fits = 0;
      for (const picture b : get_all_pictures())
      {
        if (does_fit(a, b))
        {
          ++n_fits;
          QVERIFY(does_fit(b, a));
          QVERIFY(a != b);
        }
      }
      QCOMPARE(n_fits, 1);
    }
  }

  void rotating_four_times_gives_the_original()
  {
    const puzzle_piece p0(
      picture::green_beetle_head,
      picture::green_beetle_tail,
      picture::brown_beetle_head,
      picture::brown_beetle_tail
    );
    puzzle_piece p = p0;
    for (int i = 0; i != 3; ++i)
    {
      const puzzle_piece before = p;
      p.rotate();
      QVERIFY(p != before);
      QVERIFY(p != p0);
      QCOMPARE(p.get_n_rotations(), i + 1);
    }
    p.rotate();
    QVERIFY(p == p0);
    QCOMPARE(p.get_n_rotations(), 0);
  }

  void rotate_moves_right_to_top()
  {
    puzzle_piece p(
      picture::green_beetle_head,
      picture::green_beetle_tail,
      picture::brown_beetle_head,
      picture::brown_beetle_tail
    );
    p.rotate();
    QVERIFY(p.get_top() == picture::green_beetle_tail);
    QVERIFY(p.get_right() == picture::brown_beetle_head);
    QVERIFY(p.get_bottom() == picture::brown_beetle_tail);
    QVERIFY(p.get_left() == picture::green_beetle_head);
  }

  void to_int_is_unique_for_all_pieces_and_rotations()
  {
    std::set<int> values;
    int n = 0;
    for (puzzle_piece p : get_pieces())
    {
      for (int r = 0; r != 4; ++r, p.rotate())
      {
        values.insert(to_int(p));
        ++n;
      }
    }
    QCOMPARE(static_cast<int>(values.size()), n);
  }

  void there_are_nine_pieces()
  {
    QCOMPARE(get_pieces().size(), std::size_t{9});
  }

  void unsolved_pieces_do_not_fit()
  {
    QVERIFY(!does_fit(get_pieces()));
  }

  void solve_finds_a_fitting_solution()
  {
    const std::vector<puzzle_piece> solution = solve(get_pieces());
    QCOMPARE(solution.size(), std::size_t{9});
    QVERIFY(does_fit(solution));
  }

  void solution_uses_every_piece_once()
  {
    const std::vector<puzzle_piece> solution = solve(get_pieces());
    std::vector<puzzle_piece> pieces = get_pieces();
    for (puzzle_piece p : solution)
    {
      // Rotate back to the original orientation
      while (p.get_n_rotations() != 0) p.rotate();
      const auto iter = std::find(std::begin(pieces), std::end(pieces), p);
      QVERIFY(iter != std::end(pieces));
      pieces.erase(iter);
    }
    QVERIFY(pieces.empty());
  }

  void solutions_come_in_groups_of_four_rotations()
  {
    const int n = count_solutions(get_pieces());
    QVERIFY(n > 0);
    QCOMPARE(n % 4, 0);
  }

  void solve_can_be_cancelled()
  {
    solver_callbacks callbacks;
    callbacks.on_try = [](const std::vector<puzzle_piece>&) { return false; };
    QVERIFY(solve(get_pieces(), callbacks).empty());
  }

  void solve_reports_progress()
  {
    int last_done = -1;
    int last_total = -1;
    solver_callbacks callbacks;
    callbacks.on_progress = [&](const int done, const int total) {
      QVERIFY(done >= last_done);
      last_done = done;
      last_total = total;
    };
    solve(get_pieces(), callbacks);
    QCOMPARE(last_done, 36);
    QCOMPARE(last_total, 36);
  }

  void solve_needs_nine_pieces()
  {
    QVERIFY_THROWS_EXCEPTION(std::invalid_argument, solve({}));
  }
};

QTEST_APPLESS_MAIN(test_refrigerator_puzzle_solver)

#include "test_refrigerator_puzzle_solver.moc"
