#include <QApplication>
#include <QSettings>
#include "mainwindow.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    static QSettings settings("settings.ini", QSettings::IniFormat);
    MainWindow main_window;
    main_window.show();
    return QApplication::exec();
}
