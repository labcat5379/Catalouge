#include "catalouge.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    Catalouge w;
    w.show();
    return a.exec();
}
