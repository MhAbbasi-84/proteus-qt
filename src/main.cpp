#include <QApplication>

#include "ui/AppController.h"
#include "ui/AppStyle.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QApplication::setOrganizationName("YourCompany");
    QApplication::setApplicationName("ProteusClone");
    app.setStyleSheet(UI::appStyleSheet());

    UI::AppController controller;
    controller.start();

    return app.exec();
}
