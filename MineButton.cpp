#include "MineButton.h"

MineButton::MineButton(const int row, const int column, QWidget *parent)
    : RightClickButton(parent), _row(row), _column(column) {
}

int MineButton::getRow() const {
    return _row;
}

int MineButton::getColumn() const {
    return _column;
}

int MineButton::flagged() const {
    return _flagged;
}

void MineButton::toggleFlag() {
    _flagged = !_flagged;
}
