#ifndef DIALOGS_H
#define DIALOGS_H

#include <QDialog>
#include <QTableView>
#include <QSqlTableModel>
#include <QSqlDatabase>

class SupplierDialog : public QDialog
{
    Q_OBJECT
public:
    SupplierDialog(QWidget *parent, QSqlDatabase &db);
private:
    void setupUI();
    QSqlDatabase &database;
    QTableView *tableView;
    QSqlTableModel *model;
};

#endif





