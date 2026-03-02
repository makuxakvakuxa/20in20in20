#include "projct_20_20_20.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    Widget window;
    a.setQuitOnLastWindowClosed(false);
    a.setApplicationName("20 in 20 in 20");
    a.setApplicationDisplayName("20 in 20 in 20");
    window.setWindowTitle(a.applicationDisplayName());
    return a.exec();
}

