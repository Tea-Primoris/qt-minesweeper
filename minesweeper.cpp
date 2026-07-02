#include "minesweeper.h"

#include <random>
#include <ranges>

Minesweeper::Minesweeper(const int rows, const int columns, const int mines)
    : _rows(rows), _columns(columns), _mines(mines) {
    setUpGame(rows, columns, mines);
}

void Minesweeper::setUpGame(const int rows, const int columns, const int mines) {
    _rows = rows;
    _columns = columns;
    _mines = mines;
    createCells(rows, columns, mines);
    initializeCells();
}

void Minesweeper::createCells(const int rows, const int columns, const int mines) {
    _field.clear();
    _field.resize(rows);
    std::vector cells(rows * columns, MineCell());

    for (auto &cell: cells | std::views::take(mines)) {
        cell.bomb = true;
    }

    std::random_device rd;
    std::mt19937 g(rd());

    std::ranges::shuffle(cells, g);

    for (int i = 0; i < cells.size(); ++i) {
        const int row = i / columns;
        _field[row].push_back(std::move(cells[i]));
    }
}

void Minesweeper::initializeCells() {
    for (int row = 0; row < _field.size(); ++row) {
        for (int column = 0; column < _field[row].size(); ++column) {
            _field[row][column].nearby_mines = countNearbyMines(row, column);
        }
    }
}

int Minesweeper::countNearbyMines(int row, int column) {
    constexpr std::pair<size_t, size_t> directions[] = {
        {-1, -1}, {-1, 0}, {-1, 1},
        {0, -1}, {0, 1},
        {1, -1}, {1, 0}, {1, 1}
    };

    int mines = 0;
    for (const auto [drow, dcolumn]: directions) {
        auto row_to_check = row + drow;
        auto column_to_check = column + dcolumn;
        if (row_to_check < 0 || row_to_check >= _rows || column_to_check < 0 || column_to_check >= _columns) {
            continue;
        }
        if (_field[row + drow][column + dcolumn].bomb) {
            mines++;
        }
    }
    return mines;
}

bool Minesweeper::cellHasBomb(const int row, const int column) const {
    return _field[row][column].bomb;
}

int Minesweeper::bombsNearby(const int row, const int column) const {
    return _field[row][column].nearby_mines;
}
