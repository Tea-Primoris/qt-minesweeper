#pragma once
#include <QDialog>
#include <QSettings>


namespace Ui {
    class Preferences;
}

QT_END_NAMESPACE

class Preferences : public QDialog {
    Q_OBJECT

public:
    explicit Preferences(QWidget *parent = nullptr);

    [[nodiscard]] int getRows() const;
    [[nodiscard]] int getColumns() const;
    [[nodiscard]] int getMines() const;

    ~Preferences() override;

private:
    Ui::Preferences *ui;
};
