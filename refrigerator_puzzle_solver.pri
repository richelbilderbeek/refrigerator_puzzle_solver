# Code shared by the program and its tests
INCLUDEPATH += $$PWD/src
HEADERS += $$PWD/src/puzzle_piece.h $$PWD/src/solver.h
SOURCES += $$PWD/src/puzzle_piece.cpp $$PWD/src/solver.cpp
CONFIG += c++17 warn_on
QMAKE_CXXFLAGS += -Wextra -Wshadow -Wnon-virtual-dtor -pedantic -Werror
