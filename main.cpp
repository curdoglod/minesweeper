
#include <QApplication>

#include "minesweeper.h"


int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MineSweeper w;
    w.show();
    return a.exec();
}
