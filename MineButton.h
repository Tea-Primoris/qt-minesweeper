#pragma once
#include "right-click-button/rightclickbutton.h"


class MineButton : public RightClickButton {
    Q_OBJECT

public:
    MineButton(int row, int column, QWidget *parent = nullptr);

    [[nodiscard]] int getRow() const;
    [[nodiscard]] int getColumn() const;
    [[nodiscard]] int flagged() const;

    void toggleFlag();

private:
    int _row, _column;
    bool _flagged = false;
};
