// The Refrigerator Puzzle Solver, program to solve a refrigerator puzzle
// Copyright (C) 2008-2026 Richel Bilderbeek
// Licensed under the GNU General Public License, version 3 or later.
#include "puzzle_piece.h"

#include <cassert>
#include <stdexcept>

std::vector<picture> get_all_pictures()
{
  return {
    picture::green_beetle_head,
    picture::green_beetle_tail,
    picture::brown_beetle_head,
    picture::brown_beetle_tail,
    picture::worm_short,
    picture::worm_long,
    picture::hairy_worm_head,
    picture::hairy_worm_tail
  };
}

std::string to_str(const picture p)
{
  switch (p)
  {
    case picture::green_beetle_head: return "GH";
    case picture::green_beetle_tail: return "GT";
    case picture::brown_beetle_head: return "BH";
    case picture::brown_beetle_tail: return "BT";
    case picture::worm_short:        return "WS";
    case picture::worm_long:         return "WL";
    case picture::hairy_worm_head:   return "HH";
    case picture::hairy_worm_tail:   return "HT";
  }
  throw std::logic_error("Unknown picture in to_str");
}

std::string to_full_name(const picture p)
{
  switch (p)
  {
    case picture::green_beetle_head: return "Green beetle head";
    case picture::green_beetle_tail: return "Green beetle tail";
    case picture::brown_beetle_head: return "Brown beetle head";
    case picture::brown_beetle_tail: return "Brown beetle tail";
    case picture::worm_short:        return "Worm short end";
    case picture::worm_long:         return "Worm long end";
    case picture::hairy_worm_head:   return "Hairy worm head";
    case picture::hairy_worm_tail:   return "Hairy worm tail";
  }
  throw std::logic_error("Unknown picture in to_full_name");
}

bool does_fit(const picture a, const picture b)
{
  switch (a)
  {
    case picture::green_beetle_head: return b == picture::green_beetle_tail;
    case picture::green_beetle_tail: return b == picture::green_beetle_head;
    case picture::brown_beetle_head: return b == picture::brown_beetle_tail;
    case picture::brown_beetle_tail: return b == picture::brown_beetle_head;
    case picture::worm_short:        return b == picture::worm_long;
    case picture::worm_long:         return b == picture::worm_short;
    case picture::hairy_worm_head:   return b == picture::hairy_worm_tail;
    case picture::hairy_worm_tail:   return b == picture::hairy_worm_head;
  }
  throw std::logic_error("Unknown picture in does_fit");
}

puzzle_piece::puzzle_piece(
  const picture top,
  const picture right,
  const picture bottom,
  const picture left
) : m_top{top},
    m_right{right},
    m_bottom{bottom},
    m_left{left},
    m_n_rotations{0}
{
}

void puzzle_piece::rotate()
{
  const picture old_top = m_top;
  m_top = m_right;
  m_right = m_bottom;
  m_bottom = m_left;
  m_left = old_top;
  m_n_rotations = (m_n_rotations + 1) % 4;
}

int to_int(const puzzle_piece& p)
{
  // There are 8 pictures, so use base 8
  return
      (  1 * static_cast<int>(p.get_top()))
    + (  8 * static_cast<int>(p.get_right()))
    + ( 64 * static_cast<int>(p.get_bottom()))
    + (512 * static_cast<int>(p.get_left()));
}

bool operator==(const puzzle_piece& lhs, const puzzle_piece& rhs)
{
  return to_int(lhs) == to_int(rhs);
}

bool operator!=(const puzzle_piece& lhs, const puzzle_piece& rhs)
{
  return !(lhs == rhs);
}

bool operator<(const puzzle_piece& lhs, const puzzle_piece& rhs)
{
  return to_int(lhs) < to_int(rhs);
}

bool does_fit(const std::vector<puzzle_piece>& v)
{
  assert(v.size() == 9);
  for (int y = 0; y != 3; ++y)
  {
    for (int x = 0; x != 3; ++x)
    {
      const auto& p = v[(y * 3) + x];
      if (x != 2 && !does_fit(p.get_right(), v[(y * 3) + x + 1].get_left()))
      {
        return false;
      }
      if (y != 2 && !does_fit(p.get_bottom(), v[((y + 1) * 3) + x].get_top()))
      {
        return false;
      }
    }
  }
  return true;
}

std::vector<puzzle_piece> get_pieces()
{
  using p = picture;
  return {
    puzzle_piece(p::hairy_worm_tail  , p::worm_long        , p::green_beetle_tail, p::hairy_worm_tail  ),
    puzzle_piece(p::hairy_worm_head  , p::green_beetle_tail, p::worm_long        , p::worm_long        ),
    puzzle_piece(p::green_beetle_tail, p::worm_long        , p::hairy_worm_head  , p::green_beetle_head),
    puzzle_piece(p::green_beetle_head, p::brown_beetle_head, p::green_beetle_tail, p::hairy_worm_head  ),
    puzzle_piece(p::green_beetle_tail, p::brown_beetle_tail, p::worm_short       , p::brown_beetle_tail),
    puzzle_piece(p::brown_beetle_tail, p::brown_beetle_head, p::hairy_worm_tail  , p::worm_long        ),
    puzzle_piece(p::green_beetle_head, p::hairy_worm_tail  , p::worm_short       , p::brown_beetle_tail),
    puzzle_piece(p::brown_beetle_head, p::worm_short       , p::worm_short       , p::green_beetle_head),
    puzzle_piece(p::worm_short       , p::green_beetle_head, p::brown_beetle_head, p::green_beetle_head)
  };
}
