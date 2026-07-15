#include <QApplication>
#include "rolewindow.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    RoleWindow w;
    w.show();

    return a.exec();
}
