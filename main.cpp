#include <QApplication>
#include "FireShow.h"

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);

    FireShow w;
    w.resize(800, 600);
    w.show();

    return app.exec();
}
