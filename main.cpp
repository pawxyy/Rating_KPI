#include <QApplication>
#include "MainWindow.h"

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);
    MainWindow window;
    window.resize(900, 700);
    window.setMinimumSize(800, 600);
    window.setMaximumSize(900, 700);

    window.show();
    return QApplication::exec();
}