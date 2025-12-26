#include "servermonitor.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    ServerMonitor w;
    w.show();
    return a.exec();
}
