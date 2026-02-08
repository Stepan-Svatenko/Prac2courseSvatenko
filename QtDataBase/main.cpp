// main.cpp
#include "mainwindow.h"
#include "logindialog.h"
#include <QApplication>
#include <QMessageBox>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    // Set application info
    app.setApplicationName("Furniture Management System");
    app.setOrganizationName("FurnitureCompany");

    // Show login dialog
    LoginDialog loginDialog;
    if (loginDialog.exec() != QDialog::Accepted) {
        return 0; // User cancelled login
    }

    // Show main window
    MainWindow mainWindow;
    mainWindow.show();

    return app.exec();
}
