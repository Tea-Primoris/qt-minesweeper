#pragma once

#include <QMainWindow>
#include <QSettings>

#include "MineButton.h"
#include "minesweeper.h"


QT_BEGIN_NAMESPACE

namespace Ui {
    class MainWindow;
}

QT_END_NAMESPACE

inline QSettings MakeSettings() {
    return {"preferences.ini", QSettings::IniFormat};
}

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

    ~MainWindow() override;

private slots:
    void on_actionPreferences_triggered();
    void on_startButton_clicked();

private:
    Ui::MainWindow *ui;
    int _rows, _columns, _mines;
    std::unique_ptr<Minesweeper> minesweeper;

    void setupGame();
    void clearPlayableArea();

    void openNearbyCells(int row, int column);

    void defeat();

    void mineButtonClicked(MineButton &button);
    void mineButtonRightClicked(MineButton &button);
};
