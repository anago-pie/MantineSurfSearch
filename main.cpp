#include <QApplication>
#include "mantinesurfsearch.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    MantineSurfSearch w;
    w.show();

    return a.exec();
}
