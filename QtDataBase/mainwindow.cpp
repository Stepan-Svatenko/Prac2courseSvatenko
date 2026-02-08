// mainwindow.cpp
#include "mainwindow.h"
#include "logindialog.h"
#include "furnituredialog.h"
#include "orderdialog.h"
#include "suplierdialogs.h"
#include "materialdialog.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QHeaderView>
#include <QGroupBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setupDatabase();
    setupUI();
    loadFurniture();
    updateStatistics();
}

MainWindow::~MainWindow()
{
    if (db.isOpen()) {
        db.close();
    }
}

void MainWindow::setupDatabase()
{
    // Initialize SQLite database
    db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("furniture.db");

    if (!db.open()) {
        QMessageBox::critical(this, "Database Error",
                              "Cannot open database:\n" + db.lastError().text());
        return;
    }

    // Execute schema if tables don't exist
    QSqlQuery query;

    // Check if tables exist
    query.exec("SELECT name FROM sqlite_master WHERE type='table' AND name='furniture'");
    // if (!query.next()) {
    //     // Create tables (simplified version)
    //     query.exec("CREATE TABLE IF NOT EXISTS suppliers ("
    //                "id INTEGER PRIMARY KEY AUTOINCREMENT,"
    //                "name VARCHAR(100) NOT NULL,"
    //                "phone VARCHAR(20),"
    //                "address TEXT)");

    //     query.exec("CREATE TABLE IF NOT EXISTS furniture_types ("
    //                "id INTEGER PRIMARY KEY AUTOINCREMENT,"
    //                "name VARCHAR(100) NOT NULL)");

    //     query.exec("CREATE TABLE IF NOT EXISTS furniture ("
    //                "id INTEGER PRIMARY KEY AUTOINCREMENT,"
    //                "name VARCHAR(100) NOT NULL,"
    //                "type_id INTEGER,"
    //                "brand VARCHAR(100),"
    //                "material VARCHAR(100),"
    //                "price DECIMAL(10, 2),"
    //                "in_stock INTEGER DEFAULT 0)");

    //     query.exec("CREATE TABLE IF NOT EXISTS orders ("
    //                "id INTEGER PRIMARY KEY AUTOINCREMENT,"
    //                "order_number VARCHAR(50),"
    //                "customer_name VARCHAR(100),"
    //                "order_date DATETIME DEFAULT CURRENT_TIMESTAMP,"
    //                "status VARCHAR(50),"
    //                "total_price DECIMAL(10, 2))");

    //     // Insert sample data
    //     query.exec("INSERT INTO furniture_types (name) VALUES "
    //                "('Стіл'), ('Стілець'), ('Шафа'), ('Ліжко'), ('Диван')");

    //     query.exec("INSERT INTO suppliers (name, phone, address) VALUES "
    //                "('ЛісПром ТОВ', '+380501234567', 'м. Київ')");

    //     query.exec("INSERT INTO furniture (name, type_id, brand, material, price, in_stock) VALUES "
    //                "('Стіл обідній Класик', 1, 'HomeStyle', 'Дуб', 8500.00, 5),"
    //                "('Стілець Комфорт', 2, 'HomeStyle', 'Дуб/Тканина', 2500.00, 20),"
    //                "('Шафа-купе Люкс', 3, 'Premium', 'ДСП', 15000.00, 3)");
    // }
}

void MainWindow::setupUI()
{
    setWindowTitle("Облік виробництва меблів");
    resize(1200, 700);

    centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);

    // Title
    QLabel *titleLabel = new QLabel("Система обліку меблів", this);
    QFont titleFont = titleLabel->font();
    titleFont.setPointSize(16);
    titleFont.setBold(true);
    titleLabel->setFont(titleFont);
    titleLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(titleLabel);

    // Search and filter panel
    QHBoxLayout *searchLayout = new QHBoxLayout();

    QLabel *lblSearch = new QLabel("Пошук:", this);
    searchEdit = new QLineEdit(this);
    searchEdit->setPlaceholderText("Введіть назву меблів...");
    btnSearch = new QPushButton("Знайти", this);

    QLabel *lblFilter = new QLabel("Тип:", this);
    filterTypeCombo = new QComboBox(this);
    filterTypeCombo->addItem("Всі типи", 0);

    // Load furniture types
    QSqlQuery query("SELECT id, name FROM furniture_types");
    while (query.next()) {
        filterTypeCombo->addItem(query.value(1).toString(), query.value(0).toInt());
    }

    searchLayout->addWidget(lblSearch);
    searchLayout->addWidget(searchEdit);
    searchLayout->addWidget(btnSearch);
    searchLayout->addSpacing(20);
    searchLayout->addWidget(lblFilter);
    searchLayout->addWidget(filterTypeCombo);
    searchLayout->addStretch();

    mainLayout->addLayout(searchLayout);

    // Furniture table
    furnitureTable = new QTableView(this);
    model = new QSqlTableModel(this, db);
    model->setTable("furniture");
    model->setEditStrategy(QSqlTableModel::OnManualSubmit);

    // Set headers
    model->setHeaderData(0, Qt::Horizontal, "ID");
    model->setHeaderData(1, Qt::Horizontal, "Назва");
    model->setHeaderData(2, Qt::Horizontal, "Тип");
    model->setHeaderData(3, Qt::Horizontal, "Марка");
    model->setHeaderData(4, Qt::Horizontal, "Матеріал");
    model->setHeaderData(5, Qt::Horizontal, "Ціна (грн)");
    model->setHeaderData(6, Qt::Horizontal, "На складі");

    furnitureTable->setModel(model);
    furnitureTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    furnitureTable->setSelectionMode(QAbstractItemView::SingleSelection);
    furnitureTable->setAlternatingRowColors(true);
    furnitureTable->horizontalHeader()->setStretchLastSection(true);
    furnitureTable->hideColumn(0); // Hide ID

    mainLayout->addWidget(furnitureTable);

    // Buttons panel
    QHBoxLayout *buttonLayout = new QHBoxLayout();

    btnAdd = new QPushButton("Додати меблі", this);
    btnEdit = new QPushButton("Редагувати", this);
    btnDelete = new QPushButton("Видалити", this);
    btnRefresh = new QPushButton("Оновити", this);

    btnAdd->setStyleSheet("QPushButton { background-color: #4CAF50; color: white; padding: 8px; }");
    btnEdit->setStyleSheet("QPushButton { background-color: #2196F3; color: white; padding: 8px; }");
    btnDelete->setStyleSheet("QPushButton { background-color: #f44336; color: white; padding: 8px; }");
    btnRefresh->setStyleSheet("QPushButton { padding: 8px; }");

    buttonLayout->addWidget(btnAdd);
    buttonLayout->addWidget(btnEdit);
    buttonLayout->addWidget(btnDelete);
    buttonLayout->addWidget(btnRefresh);
    buttonLayout->addStretch();

    mainLayout->addLayout(buttonLayout);

    // Additional panels
    QHBoxLayout *additionalLayout = new QHBoxLayout();

    btnOrders = new QPushButton("Замовлення", this);
    btnSuppliers = new QPushButton("Постачальники", this);
    btnMaterials = new QPushButton("Матеріали", this);
    btnCreateOrder = new QPushButton("Створити замовлення", this);
    btnLogout = new QPushButton("Вихід", this);

    additionalLayout->addWidget(btnOrders);
    additionalLayout->addWidget(btnSuppliers);
    additionalLayout->addWidget(btnMaterials);
    additionalLayout->addWidget(btnCreateOrder);
    additionalLayout->addStretch();
    additionalLayout->addWidget(btnLogout);

    mainLayout->addLayout(additionalLayout);

    // Statistics
    QHBoxLayout *statsLayout = new QHBoxLayout();
    lblTotalItems = new QLabel("Всього позицій: 0", this);
    lblTotalValue = new QLabel("Загальна вартість: 0 грн", this);

    statsLayout->addWidget(lblTotalItems);
    statsLayout->addSpacing(20);
    statsLayout->addWidget(lblTotalValue);
    statsLayout->addStretch();

    mainLayout->addLayout(statsLayout);

    // Connect signals
    connect(btnAdd, &QPushButton::clicked, this, &MainWindow::onAddFurniture);
    connect(btnEdit, &QPushButton::clicked, this, &MainWindow::onEditFurniture);
    connect(btnDelete, &QPushButton::clicked, this, &MainWindow::onDeleteFurniture);
    connect(btnRefresh, &QPushButton::clicked, this, &MainWindow::onRefresh);
    connect(btnSearch, &QPushButton::clicked, this, &MainWindow::onSearchFurniture);
    connect(btnOrders, &QPushButton::clicked, this, &MainWindow::onViewOrders);
    connect(btnSuppliers, &QPushButton::clicked, this, &MainWindow::onViewSuppliers);
    connect(btnMaterials, &QPushButton::clicked, this, &MainWindow::onViewMaterials);
    connect(btnCreateOrder, &QPushButton::clicked, this, &MainWindow::onCreateOrder);
    connect(btnLogout, &QPushButton::clicked, this, &MainWindow::onLogout);
    connect(filterTypeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MainWindow::onSearchFurniture);
}

void MainWindow::loadFurniture()
{
    model->select();
}

void MainWindow::updateStatistics()
{
    QSqlQuery query;
    query.exec("SELECT COUNT(*), SUM(price * in_stock) FROM furniture");

    if (query.next()) {
        int count = query.value(0).toInt();
        double totalValue = query.value(1).toDouble();

        lblTotalItems->setText(QString("Всього позицій: %1").arg(count));
        lblTotalValue->setText(QString("Загальна вартість: %1 грн").arg(totalValue, 0, 'f', 2));
    }
}

void MainWindow::onAddFurniture()
{
    FurnitureDialog dialog(this, db);
    if (dialog.exec() == QDialog::Accepted) {
        loadFurniture();
        updateStatistics();
        QMessageBox::information(this, "Успіх", "Меблі успішно додано!");
    }
}

void MainWindow::onEditFurniture()
{
    QModelIndexList selection = furnitureTable->selectionModel()->selectedRows();
    if (selection.isEmpty()) {
        QMessageBox::warning(this, "Попередження", "Виберіть меблі для редагування");
        return;
    }

    int row = selection.first().row();
    int id = model->data(model->index(row, 0)).toInt();

    FurnitureDialog dialog(this, db, id);
    if (dialog.exec() == QDialog::Accepted) {
        loadFurniture();
        updateStatistics();
        QMessageBox::information(this, "Успіх", "Меблі успішно оновлено!");
    }
}

void MainWindow::onDeleteFurniture()
{
    QModelIndexList selection = furnitureTable->selectionModel()->selectedRows();
    if (selection.isEmpty()) {
        QMessageBox::warning(this, "Попередження", "Виберіть меблі для видалення");
        return;
    }

    int reply = QMessageBox::question(this, "Підтвердження",
                                      "Ви впевнені, що хочете видалити ці меблі?",
                                      QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        int row = selection.first().row();
        model->removeRow(row);
        model->submitAll();
        loadFurniture();
        updateStatistics();
        QMessageBox::information(this, "Успіх", "Меблі видалено!");
    }
}

void MainWindow::onSearchFurniture()
{
    QString searchText = searchEdit->text();
    int typeId = filterTypeCombo->currentData().toInt();

    QString filter;
    if (!searchText.isEmpty()) {
        filter = QString("name LIKE '%%1%'").arg(searchText);
    }

    if (typeId > 0) {
        if (!filter.isEmpty()) {
            filter += " AND ";
        }
        filter += QString("type_id = %1").arg(typeId);
    }

    model->setFilter(filter);
    model->select();
}

void MainWindow::onViewOrders()
{
    QMessageBox::information(this, "Замовлення", "Вікно перегляду замовлень буде відкрито");
    OrderDialog dialog(this, db);
    dialog.exec();
}

void MainWindow::onViewSuppliers()
{
    SupplierDialog dialog(this, db);
    dialog.exec();
}

void MainWindow::onViewMaterials()
{
    MaterialDialog dialog(this, db);
    dialog.exec();
}

void MainWindow::onCreateOrder()
{
    QMessageBox::information(this, "Замовлення", "Вікно створення замовлення буде відкрито");
    // OrderDialog dialog(this, db);
    // dialog.exec();
}

void MainWindow::onRefresh()
{
    searchEdit->clear();
    filterTypeCombo->setCurrentIndex(0);
    model->setFilter("");
    loadFurniture();
    updateStatistics();
}

void MainWindow::onLogout()
{
    close();
}
