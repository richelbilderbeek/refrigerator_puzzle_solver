// The Refrigerator Puzzle Solver, program to solve a refrigerator puzzle
// Copyright (C) 2008-2026 Richel Bilderbeek
// Licensed under the GNU General Public License, version 3 or later.
#ifndef PUZZLE_PIECE_H
#define PUZZLE_PIECE_H

#include <string>
#include <vector>

/// A picture half on the edge of a puzzle piece
enum class picture
{
  green_beetle_head,
  green_beetle_tail,
  brown_beetle_head,
  brown_beetle_tail,
  worm_short,
  worm_long,
  hairy_worm_head,
  hairy_worm_tail
};

/// All pictures
std::vector<picture> get_all_pictures();

/// Two-letter abbreviation, e.g. 'GH' for a green beetle head
std::string to_str(picture p);

/// Full name, e.g. 'Green beetle head'
std::string to_full_name(picture p);

/// Do the two picture halves form a complete picture?
bool does_fit(picture a, picture b);

/// A square puzzle piece with a picture half on each edge
class puzzle_piece
{
public:
  puzzle_piece(picture top, picture right, picture bottom, picture left);

  picture get_top() const noexcept { return m_top; }
  picture get_right() const noexcept { return m_right; }
  picture get_bottom() const noexcept { return m_bottom; }
  picture get_left() const noexcept { return m_left; }

  /// Number of quarter turns applied, modulo 4
  int get_n_rotations() const noexcept { return m_n_rotations; }

  /// Rotate a quarter turn counter-clockwise
  void rotate();

private:
  picture m_top;
  picture m_right;
  picture m_bottom;
  picture m_left;
  int m_n_rotations;
};

/// A unique value for a piece in its current orientation
int to_int(const puzzle_piece& p);

bool operator==(const puzzle_piece& lhs, const puzzle_piece& rhs);
bool operator!=(const puzzle_piece& lhs, const puzzle_piece& rhs);
bool operator<(const puzzle_piece& lhs, const puzzle_piece& rhs);

/// Do the pieces, in row-major order on a 3x3 grid, all fit?
bool does_fit(const std::vector<puzzle_piece>& v);

/// The nine pieces of the refrigerator puzzle
std::vector<puzzle_piece> get_pieces();

#endif // PUZZLE_PIECE_H
