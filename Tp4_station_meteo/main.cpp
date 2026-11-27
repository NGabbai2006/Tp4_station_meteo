#include "InterfaceQT.h"
#include <QtWidgets/QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    InterfaceQT window;
    window.show();
    return app.exec();
}
