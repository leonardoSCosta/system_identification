#include "systemidentification.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    systemidentification w;
    w.show();

    return a.exec();
}
