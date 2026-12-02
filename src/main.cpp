// The Refrigerator Puzzle Solver, program to solve a refrigerator puzzle
// Copyright (C) 2008-2026 Richel Bilderbeek
// Licensed under the GNU General Public License, version 3 or later.
#include "main_dialog.h"

#include <QApplication>

int main(int argc, char* argv[])
{
  QApplication a(argc, argv);
  QApplication::setApplicationName("The Refrigerator Puzzle Solver");
  main_dialog d;
  d.show();
  return QApplication::exec();
}
