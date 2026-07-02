#include "mainwindow.h"

#include <QSettings>

#include "preferences.h"
#include "ui_MainWindow.h"


MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);
    const QSettings settings = MakeSettings();
    _rows = settings.value("rows").toInt();
    _columns = settings.value("columns").toInt();
    _mines = settings.value("mines").toInt();
    minesweeper = std::make_unique<Minesweeper>(_rows, _columns, _mines);
    setupGame();
}

void MainWindow::setupGame() {
    const auto playable_area = ui->playableArea;
    for (const int row: std::ranges::views::iota(0, _rows)) {
        for (const int column: std::ranges::views::iota(0, _columns)) {
            const auto button = new MineButton(row, column);
            connect(button, &MineButton::clicked, this, [button, this]() { this->mineButtonClicked(*button); });
            connect(button, &MineButton::rightClicked, this,
                    [button, this]() { this->mineButtonRightClicked(*button); });
            button->setFixedSize(QSize(50, 50));
            playable_area->addWidget(button, row, column);
        }
    }
}

void MainWindow::clearPlayableArea() {
    while (const QLayoutItem *item = ui->playableArea->takeAt(0)) {
        item->widget()->deleteLater();
        delete item;
    }
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::on_actionPreferences_triggered() {
    Preferences preferences(this);
    preferences.exec();
    _rows = preferences.getRows();
    _columns = preferences.getColumns();
    _mines = preferences.getMines();
}

void MainWindow::on_startButton_clicked() {
    ui->startButton->setIcon(QIcon(":/images/happy.png"));
    ui->startButton->setIconSize(ui->startButton->size());
    clearPlayableArea();
    minesweeper->setUpGame(_rows, _columns, _mines);
    setupGame();
}


void MainWindow::mineButtonClicked(MineButton &button) {
    if (button.flagged()) return;

    button.setCheckable(true);
    button.setChecked(true);
    button.setEnabled(false);

    const int row = button.getRow();
    const int column = button.getColumn();

    if (minesweeper->cellHasBomb(row, column)) {
        QIcon mine_icon(":/images/Sticky_proj_red.png");
        mine_icon.addPixmap(QPixmap(":/images/Sticky_proj_red.png"), QIcon::Disabled);
        button.setIcon(mine_icon);
        button.setIconSize(button.size());
        defeat();
    } else if (int bombs = minesweeper->bombsNearby(row, column)) {
        button.setText(QString::number(bombs));
    } else {
        openNearbyCells(row, column);
    }
}

void MainWindow::openNearbyCells(int row, int column) {
    constexpr std::pair<int, int> directions[] = {
        {-1, -1}, {-1, 0}, {-1, 1},
        {0, -1}, {0, 1},
        {1, -1}, {1, 0}, {1, 1}
    };
    for (const auto &[drow, dcol]: directions) {
        auto row_to_check = row + drow;
        auto column_to_check = column + dcol;
        if (row_to_check < 0 || row_to_check >= _rows || column_to_check < 0 || column_to_check >= _columns) {
            continue;
        }
        const auto button = dynamic_cast<MineButton *>(ui->playableArea->itemAtPosition(row_to_check, column_to_check)->
            widget());
        button->click();
    }
}

void MainWindow::defeat() {
    ui->startButton->setIcon(QIcon(":/images/sad.png"));
    ui->startButton->setIconSize(ui->startButton->size());
    for (const int row: std::ranges::views::iota(0, _rows)) {
        for (int column: std::ranges::views::iota(0, _columns)) {
            const auto button = dynamic_cast<MineButton *>(ui->playableArea->itemAtPosition(row, column)->widget());
            button->setEnabled(false);
            if (minesweeper->cellHasBomb(row, column)) {
                QIcon mine_icon(":/images/Sticky_proj_red.png");
                mine_icon.addPixmap(QPixmap(":/images/Sticky_proj_red.png"), QIcon::Disabled);
                button->setIcon(mine_icon);
                button->setIconSize(button->size());
            }
        }
    }
}

void MainWindow::mineButtonRightClicked(MineButton &button) {
    if (button.flagged()) {
        button.setIcon(QIcon());
        button.toggleFlag();
    } else {
        QIcon mine_icon(":/images/flag.png");
        mine_icon.addPixmap(QPixmap(":/images/flag.png"), QIcon::Disabled);
        button.setIcon(mine_icon);
        button.setIconSize(button.size());
        button.toggleFlag();
    }
}
