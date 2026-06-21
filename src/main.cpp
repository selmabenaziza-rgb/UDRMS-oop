#include <QApplication>
#include "MainWindow.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName("UDRMS");
    app.setApplicationDisplayName("University Dormitory & Restaurant Management System");
    app.setOrganizationName("ENSIA");

    MainWindow window;
    window.show();

    return app.exec();
}
