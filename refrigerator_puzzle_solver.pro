# The Refrigerator Puzzle Solver
#
# Build:
#
#   qmake refrigerator_puzzle_solver.pro
#   make
#
TEMPLATE = app
TARGET = refrigerator_puzzle_solver
QT += core gui widgets
include(refrigerator_puzzle_solver.pri)
HEADERS += src/main_dialog.h
SOURCES += src/main_dialog.cpp src/main.cpp
