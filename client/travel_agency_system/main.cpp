#include "travel_agency_system.h"
#include <QtWidgets/QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    travel_agency_system window;
    window.show();
    return app.exec();
}
