#include "preferences.h"

#include <QSettings>

#include "mainwindow.h"
#include "ui_Preferences.h"


Preferences::Preferences(QWidget *parent) : QDialog(parent), ui(new Ui::Preferences) {
    ui->setupUi(this);
    const QSettings settings = MakeSettings();
    ui->rowsSpinBox->setValue(settings.value("rows").toInt());
    ui->columnsSpinBox->setValue(settings.value("columns").toInt());
    ui->bombsSpinBox->setValue(settings.value("mines").toInt());
}

int Preferences::getRows() const {
    return ui->rowsSpinBox->value();
}

int Preferences::getColumns() const {
    return ui->columnsSpinBox->value();
}

int Preferences::getMines() const {
    return ui->bombsSpinBox->value();
}

Preferences::~Preferences() {
    QSettings settings = MakeSettings();
    settings.setValue("rows", ui->rowsSpinBox->value());
    settings.setValue("columns", ui->columnsSpinBox->value());
    settings.setValue("mines", ui->bombsSpinBox->value());
    delete ui;
}
