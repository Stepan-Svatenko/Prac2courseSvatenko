// orderdialog.h
#ifndef ORDERDIALOG_H
#define ORDERDIALOG_H

#include <QDialog>
#include <QTableView>
#include <QSqlTableModel>
#include <QSqlDatabase>

class OrderDialog : public QDialog
{
    Q_OBJECT
public:
    OrderDialog(QWidget *parent, QSqlDatabase &db);
private:
    QSqlDatabase &database;
    QTableView *tableView;
    QSqlTableModel *model;
    void setupUI();
};

#endif
