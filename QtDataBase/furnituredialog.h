// furnituredialog.h
#ifndef FURNITUREDIALOG_H
#define FURNITUREDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QComboBox>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QPushButton>
#include <QTextEdit>
#include <QSqlDatabase>

class FurnitureDialog : public QDialog
{
    Q_OBJECT

public:
    FurnitureDialog(QWidget *parent, QSqlDatabase &db, int furnitureId = -1);

private slots:
    void onSave();
    void onCancel();

private:
    void setupUI();
    void loadData();

    QSqlDatabase &database;
    int editingId;

    QLineEdit *nameEdit;
    QComboBox *typeCombo;
    QLineEdit *brandEdit;
    QLineEdit *materialEdit;
    QDoubleSpinBox *priceSpinBox;
    QSpinBox *stockSpinBox;
    QTextEdit *descriptionEdit;

    QPushButton *btnSave;
    QPushButton *btnCancel;
};

#endif // FURNITUREDIALOG_H
