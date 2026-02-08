// mainwindow.h
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QSqlDatabase>
#include <QSqlTableModel>
#include <QTableView>
#include <QPushButton>
#include <QLineEdit>
#include <QComboBox>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onAddFurniture();
    void onEditFurniture();
    void onDeleteFurniture();
    void onSearchFurniture();
    void onViewOrders();
    void onViewSuppliers();
    void onViewMaterials();
    void onCreateOrder();
    void onRefresh();
    void onLogout();

private:
    void setupUI();
    void setupDatabase();
    void loadFurniture();
    void updateStatistics();

    // UI Elements
    QWidget *centralWidget;
    QTableView *furnitureTable;
    QSqlTableModel *model;

    QPushButton *btnAdd;
    QPushButton *btnEdit;
    QPushButton *btnDelete;
    QPushButton *btnRefresh;
    QPushButton *btnOrders;
    QPushButton *btnSuppliers;
    QPushButton *btnMaterials;
    QPushButton *btnCreateOrder;
    QPushButton *btnLogout;

    QLineEdit *searchEdit;
    QPushButton *btnSearch;
    QComboBox *filterTypeCombo;

    QLabel *lblTotalItems;
    QLabel *lblTotalValue;

    // Database
    QSqlDatabase db;
    QString currentUser;
    QString currentUserRole;
};

#endif // MAINWINDOW_H
