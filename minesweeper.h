#pragma once
#include <vector>

class MineCell {
    friend class Minesweeper;
    bool bomb = false;
    int nearby_mines = 0;
};

class Minesweeper {
public:
    Minesweeper() = delete;
    Minesweeper(int rows, int columns, int mines);

    void setUpGame(int rows, int columns, int mines);

    [[nodiscard]] bool cellHasBomb(int row, int column) const;
    [[nodiscard]] int bombsNearby(int row, int column) const;

private:
    int _rows, _columns, _mines;
    std::vector<std::vector<MineCell>> _field;

    void createCells(int rows, int columns, int mines);
    void initializeCells();
    int countNearbyMines(int row, int column);
};
