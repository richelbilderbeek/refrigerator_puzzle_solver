// The Refrigerator Puzzle Solver, program to solve a refrigerator puzzle
// Copyright (C) 2008-2026 Richel Bilderbeek
// Licensed under the GNU General Public License, version 3 or later.
#include "main_dialog.h"

#include "solver.h"

#include <QApplication>
#include <QCheckBox>
#include <QCloseEvent>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QMessageBox>
#include <QProgressBar>
#include <QPushButton>
#include <QTableWidget>
#include <QThread>
#include <QVBoxLayout>

main_dialog::main_dialog(QWidget* parent)
  : QDialog(parent),
    m_progress_bar{new QProgressBar(this)},
    m_grid{new QTableWidget(9, 9, this)},
    m_display_check_box{new QCheckBox("Display search", this)},
    m_solve_button{new QPushButton("&Solve", this)},
    m_about_button{new QPushButton("&About", this)},
    m_quit_button{new QPushButton("&Quit", this)},
    m_quit{false}
{
  setWindowTitle("The Refrigerator Puzzle Solver");

  QFont font("Courier New");
  font.setStyleHint(QFont::Monospace);
  m_grid->setFont(font);
  m_grid->horizontalHeader()->hide();
  m_grid->verticalHeader()->hide();
  m_grid->horizontalHeader()->setSectionResizeMode(QHeaderView::Fixed);
  m_grid->verticalHeader()->setSectionResizeMode(QHeaderView::Fixed);
  m_grid->horizontalHeader()->setDefaultSectionSize(32);
  m_grid->verticalHeader()->setDefaultSectionSize(24);
  m_grid->setEditTriggers(QAbstractItemView::NoEditTriggers);
  m_grid->setSelectionMode(QAbstractItemView::NoSelection);
  m_grid->setFocusPolicy(Qt::NoFocus);
  m_grid->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
  m_grid->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
  m_grid->setFixedSize((9 * 32) + 2, (9 * 24) + 2);
  for (int y = 0; y != 9; ++y)
  {
    for (int x = 0; x != 9; ++x)
    {
      auto* const item = new QTableWidgetItem;
      item->setTextAlignment(Qt::AlignCenter);
      // Shade the centre of each piece and alternate the pieces like a chessboard
      const bool dark_piece = ((x / 3) + (y / 3)) % 2 == 0;
      const bool centre = x % 3 == 1 && y % 3 == 1;
      item->setBackground(
        centre ? QColor(200, 200, 200)
        : dark_piece ? QColor(255, 236, 204) : QColor(255, 255, 255)
      );
      m_grid->setItem(y, x, item);
    }
  }
  m_progress_bar->setRange(0, 36);
  m_progress_bar->setValue(0);
  m_progress_bar->setToolTip("Top-left piece and orientation being tried");
  m_display_check_box->setToolTip("Show every placement tried, slowly");

  auto* const buttons = new QVBoxLayout;
  buttons->addWidget(m_display_check_box);
  buttons->addWidget(m_solve_button);
  buttons->addWidget(m_about_button);
  buttons->addStretch();
  buttons->addWidget(m_quit_button);

  auto* const middle = new QHBoxLayout;
  middle->addWidget(m_grid);
  middle->addLayout(buttons);

  auto* const layout = new QVBoxLayout(this);
  layout->addWidget(m_progress_bar);
  layout->addLayout(middle);
  layout->setSizeConstraint(QLayout::SetFixedSize);

  connect(m_solve_button, &QPushButton::clicked, this, &main_dialog::on_solve_clicked);
  connect(m_about_button, &QPushButton::clicked, this, &main_dialog::on_about_clicked);
  connect(m_quit_button, &QPushButton::clicked, this, &main_dialog::close);

  show_pieces(get_pieces());
}

void main_dialog::closeEvent(QCloseEvent* event)
{
  m_quit = true;
  event->accept();
}

void main_dialog::show_pieces(const std::vector<puzzle_piece>& v)
{
  const int n = static_cast<int>(v.size());
  for (int i = 0; i != 9; ++i)
  {
    const int x = (i % 3) * 3;
    const int y = (i / 3) * 3;
    const auto text = [&](const picture p) {
      return i < n ? QString::fromStdString(to_str(p)) : QString();
    };
    const puzzle_piece p = i < n ? v[i] : get_pieces()[0];
    m_grid->item(y    , x + 1)->setText(text(p.get_top()));
    m_grid->item(y + 1, x + 2)->setText(text(p.get_right()));
    m_grid->item(y + 2, x + 1)->setText(text(p.get_bottom()));
    m_grid->item(y + 1, x    )->setText(text(p.get_left()));
  }
}

void main_dialog::on_solve_clicked()
{
  m_solve_button->setEnabled(false);
  m_display_check_box->setEnabled(false);
  m_progress_bar->setValue(0);

  solver_callbacks callbacks;
  callbacks.on_progress = [this](const int done, const int total) {
    m_progress_bar->setMaximum(total);
    m_progress_bar->setValue(done);
    QApplication::processEvents();
  };
  callbacks.on_try = [this](const std::vector<puzzle_piece>& used) {
    if (m_display_check_box->isChecked())
    {
      show_pieces(used);
      QApplication::processEvents();
      QThread::msleep(100);
    }
    return !m_quit;
  };

  const std::vector<puzzle_piece> solution = solve(get_pieces(), callbacks);
  if (m_quit) return;

  m_solve_button->setEnabled(true);
  m_display_check_box->setEnabled(true);
  if (solution.empty())
  {
    QMessageBox::information(this, "Not solved", "Not solved...");
    return;
  }
  show_pieces(solution);
  QMessageBox::information(this, "Solved", "Solved!");
}

void main_dialog::on_about_clicked()
{
  QString legend;
  for (const picture p : get_all_pictures())
  {
    legend += QString("<tr><td><tt>%1</tt></td><td>%2</td></tr>")
      .arg(QString::fromStdString(to_str(p)))
      .arg(QString::fromStdString(to_full_name(p)));
  }
  QMessageBox::about(
    this,
    "About The Refrigerator Puzzle Solver",
    QString(
      "<h3>The Refrigerator Puzzle Solver</h3>"
      "<p>Version 2.0</p>"
      "<p>Solves a 3x3 refrigerator puzzle, "
      "in which each piece shows halves of beetles and worms on its edges.</p>"
      "<table><tr><th align='left'>Abbreviation</th>"
      "<th align='left'>Full name</th></tr>%1</table>"
      "<p>Programmed on the 28th of December 2008, "
      "ported to C++ and Qt in 2026.</p>"
      "<p>Copyright &copy; 2008-2026 Rich&egrave;l Bilderbeek. "
      "Licensed under the GNU General Public License, version 3 or later.</p>"
      "<p><a href='https://github.com/richelbilderbeek/refrigerator_puzzle_solver'>"
      "https://github.com/richelbilderbeek/refrigerator_puzzle_solver</a></p>"
    ).arg(legend)
  );
}
