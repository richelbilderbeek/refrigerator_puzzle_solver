# Tests for the Refrigerator Puzzle Solver
#
# Build and run:
#
#   qmake refrigerator_puzzle_solver_test.pro
#   make
#   ./refrigerator_puzzle_solver_test
#
TEMPLATE = app
TARGET = refrigerator_puzzle_solver_test
QT += core testlib
QT -= gui
CONFIG += console testcase
include(refrigerator_puzzle_solver.pri)
SOURCES += tests/test_refrigerator_puzzle_solver.cpp
