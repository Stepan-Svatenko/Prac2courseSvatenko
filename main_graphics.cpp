// main_graphics.cpp
#include "mainwindow_graphics.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    
    app.setApplicationName("Graphics Algorithms");
    
    MainWindowGraphics window;
    window.show();
    
    return app.exec();
}
