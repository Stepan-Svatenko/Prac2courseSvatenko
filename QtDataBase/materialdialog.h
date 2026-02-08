#ifndef MATERIALDIALOG_H
#define MATERIALDIALOG_H

#include <QDialog>
#include <QTableView>
#include <QSqlTableModel>
#include <QSqlDatabase>

class MaterialDialog : public QDialog
{
    Q_OBJECT
public:
    MaterialDialog(QWidget *parent, QSqlDatabase &db);
private:
    void setupUI();
    QSqlDatabase &database;
    QTableView *tableView;
    QSqlTableModel *model;
};

#endif
