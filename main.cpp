#include <QApplication>
#include "MainWindow.h"
#include <QStyleHints>

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);
    a.styleHints()->setColorScheme(Qt::ColorScheme::Light);
    MainWindow window;
    window.setFixedSize(800, 600);
    window.show();
    return QApplication::exec();
}