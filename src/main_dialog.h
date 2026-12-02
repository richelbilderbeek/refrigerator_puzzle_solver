// The Refrigerator Puzzle Solver, program to solve a refrigerator puzzle
// Copyright (C) 2008-2026 Richel Bilderbeek
// Licensed under the GNU General Public License, version 3 or later.
#ifndef MAIN_DIALOG_H
#define MAIN_DIALOG_H

#include "puzzle_piece.h"

#include <QDialog>
#include <vector>

class QCheckBox;
class QProgressBar;
class QPushButton;
class QTableWidget;

/// The main window of the Refrigerator Puzzle Solver
class main_dialog : public QDialog
{
  Q_OBJECT

public:
  explicit main_dialog(QWidget* parent = nullptr);

protected:
  void closeEvent(QCloseEvent* event) override;

private slots:
  void on_solve_clicked();
  void on_about_clicked();

private:
  QProgressBar* m_progress_bar;
  QTableWidget* m_grid;
  QCheckBox* m_display_check_box;
  QPushButton* m_solve_button;
  QPushButton* m_about_button;
  QPushButton* m_quit_button;
  bool m_quit;

  /// Show the (partial) placement in row-major order
  void show_pieces(const std::vector<puzzle_piece>& v);
};

#endif // MAIN_DIALOG_H
