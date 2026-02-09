// mainwindow_graphics.cpp
#include "mainwindow_graphics.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QGroupBox>

MainWindowGraphics::MainWindowGraphics(QWidget *parent)
    : QMainWindow(parent)
{
    setupUI();
}

MainWindowGraphics::~MainWindowGraphics()
{
}

void MainWindowGraphics::setupUI()
{
    setWindowTitle("Графічні алгоритми - Крива Ерміта та Фрактальні хмари");
    resize(900, 700);
    
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);
    
    // Tab widget
    tabWidget = new QTabWidget(this);
    
    // Tab 1: Hermite Curve
    hermiteWidget = new HermiteWidget(this);
    tabWidget->addTab(hermiteWidget, "1. Крива Ерміта");
    
    // Tab 2: Fractal Clouds
    QWidget *cloudsTab = new QWidget(this);
    QVBoxLayout *cloudsLayout = new QVBoxLayout(cloudsTab);
    
    // Controls for clouds
    QGroupBox *controlsGroup = new QGroupBox(cloudsTab);
    QHBoxLayout *controlsLayout = new QHBoxLayout(controlsGroup);
    
    QLabel *lblOrder = new QLabel("Порядок фракталу (K):", controlsGroup);
    orderSpinBox = new QSpinBox(controlsGroup);
    orderSpinBox->setRange(1, 10);
    orderSpinBox->setValue(4);
    
    btnRegenerate = new QPushButton("Регенерувати хмари", controlsGroup);

    controlsLayout->addWidget(lblOrder);
    controlsLayout->addWidget(orderSpinBox);
    controlsLayout->addSpacing(20);
    controlsLayout->addWidget(btnRegenerate);
    controlsLayout->addStretch();
    
    cloudsLayout->addWidget(controlsGroup);
    
    cloudsWidget = new FractalCloudsWidget(cloudsTab);
    cloudsLayout->addWidget(cloudsWidget);
    
    tabWidget->addTab(cloudsTab, "2. Фрактальні хмари");
    
    mainLayout->addWidget(tabWidget);

    // Connect signals
    connect(orderSpinBox, QOverload<int>::of(&QSpinBox::valueChanged),
            this, &MainWindowGraphics::onOrderChanged);
    connect(btnRegenerate, &QPushButton::clicked, 
            this, &MainWindowGraphics::onRegenerateClouds);
}

void MainWindowGraphics::onOrderChanged(int value)
{
    cloudsWidget->setOrder(value);
}

void MainWindowGraphics::onRegenerateClouds()
{
    cloudsWidget->regenerateClouds();
}
