// mainwindow_graphics.h
#ifndef MAINWINDOW_GRAPHICS_H
#define MAINWINDOW_GRAPHICS_H

#include <QMainWindow>
#include <QTabWidget>
#include <QSpinBox>
#include <QPushButton>
#include "hermite.h"
#include "fractalclouds.h"

class MainWindowGraphics : public QMainWindow
{
    Q_OBJECT

public:
    MainWindowGraphics(QWidget *parent = nullptr);
    ~MainWindowGraphics();

private slots:
    void onOrderChanged(int value);
    void onRegenerateClouds();

private:
    void setupUI();
    
    QTabWidget *tabWidget;
    HermiteWidget *hermiteWidget;
    FractalCloudsWidget *cloudsWidget;
    QSpinBox *orderSpinBox;
    QPushButton *btnRegenerate;
};

#endif // MAINWINDOW_GRAPHICS_H
