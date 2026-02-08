// furnituredialog.cpp
#include "furnituredialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QLabel>
#include <QMessageBox>
#include <QSqlQuery>
#include <QSqlError>

FurnitureDialog::FurnitureDialog(QWidget *parent, QSqlDatabase &db, int furnitureId)
    : QDialog(parent), database(db), editingId(furnitureId)
{
    setupUI();

    if (editingId > 0) {
        setWindowTitle("Редагувати меблі");
        loadData();
    } else {
        setWindowTitle("Додати меблі");
    }
}

void FurnitureDialog::setupUI()
{
    resize(500, 400);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    // Form layout
    QFormLayout *formLayout = new QFormLayout();

    // Name
    nameEdit = new QLineEdit(this);
    formLayout->addRow("Назва*:", nameEdit);

    // Type
    typeCombo = new QComboBox(this);
    QSqlQuery query(database);
    query.exec("SELECT id, name FROM furniture_types");
    while (query.next()) {
        typeCombo->addItem(query.value(1).toString(), query.value(0).toInt());
    }
    formLayout->addRow("Тип*:", typeCombo);

    // Brand
    brandEdit = new QLineEdit(this);
    formLayout->addRow("Марка:", brandEdit);

    // Material
    materialEdit = new QLineEdit(this);
    materialEdit->setPlaceholderText("Наприклад: Дуб, ДСП, Метал");
    formLayout->addRow("Матеріал*:", materialEdit);

    // Price
    priceSpinBox = new QDoubleSpinBox(this);
    priceSpinBox->setRange(0, 1000000);
    priceSpinBox->setDecimals(2);
    priceSpinBox->setSuffix(" грн");
    formLayout->addRow("Ціна*:", priceSpinBox);

    // Stock
    stockSpinBox = new QSpinBox(this);
    stockSpinBox->setRange(0, 10000);
    stockSpinBox->setSuffix(" шт");
    formLayout->addRow("Кількість на складі:", stockSpinBox);

    mainLayout->addLayout(formLayout);

    // Description
    QLabel *lblDesc = new QLabel("Опис:", this);
    mainLayout->addWidget(lblDesc);

    descriptionEdit = new QTextEdit(this);
    descriptionEdit->setMaximumHeight(100);
    mainLayout->addWidget(descriptionEdit);

    // Buttons
    QHBoxLayout *buttonLayout = new QHBoxLayout();

    btnSave = new QPushButton("Зберегти", this);
    btnCancel = new QPushButton("Скасувати", this);

    btnSave->setStyleSheet("QPushButton { background-color: #4CAF50; color: white; padding: 8px; }");
    btnCancel->setStyleSheet("QPushButton { padding: 8px; }");

    buttonLayout->addStretch();
    buttonLayout->addWidget(btnSave);
    buttonLayout->addWidget(btnCancel);

    mainLayout->addLayout(buttonLayout);

    // Connect signals
    connect(btnSave, &QPushButton::clicked, this, &FurnitureDialog::onSave);
    connect(btnCancel, &QPushButton::clicked, this, &FurnitureDialog::onCancel);
}

void FurnitureDialog::loadData()
{
    QSqlQuery query(database);
    query.prepare("SELECT name, type_id, brand, material, price, in_stock FROM furniture WHERE id = ?");
    query.addBindValue(editingId);

    if (query.exec() && query.next()) {
        nameEdit->setText(query.value(0).toString());

        int typeId = query.value(1).toInt();
        for (int i = 0; i < typeCombo->count(); i++) {
            if (typeCombo->itemData(i).toInt() == typeId) {
                typeCombo->setCurrentIndex(i);
                break;
            }
        }

        brandEdit->setText(query.value(2).toString());
        materialEdit->setText(query.value(3).toString());
        priceSpinBox->setValue(query.value(4).toDouble());
        stockSpinBox->setValue(query.value(5).toInt());
    }
}

void FurnitureDialog::onSave()
{
    // Validation
    if (nameEdit->text().isEmpty()) {
        QMessageBox::warning(this, "Помилка", "Введіть назву меблів");
        nameEdit->setFocus();
        return;
    }

    if (materialEdit->text().isEmpty()) {
        QMessageBox::warning(this, "Помилка", "Введіть матеріал");
        materialEdit->setFocus();
        return;
    }

    if (priceSpinBox->value() == 0) {
        QMessageBox::warning(this, "Помилка", "Введіть ціну");
        priceSpinBox->setFocus();
        return;
    }

    QSqlQuery query(database);

    if (editingId > 0) {
        // Update existing
        query.prepare("UPDATE furniture SET name=?, type_id=?, brand=?, material=?, price=?, in_stock=? WHERE id=?");
        query.addBindValue(nameEdit->text());
        query.addBindValue(typeCombo->currentData().toInt());
        query.addBindValue(brandEdit->text());
        query.addBindValue(materialEdit->text());
        query.addBindValue(priceSpinBox->value());
        query.addBindValue(stockSpinBox->value());
        query.addBindValue(editingId);
    } else {
        // Insert new
        query.prepare("INSERT INTO furniture (name, type_id, brand, material, price, in_stock) "
                      "VALUES (?, ?, ?, ?, ?, ?)");
        query.addBindValue(nameEdit->text());
        query.addBindValue(typeCombo->currentData().toInt());
        query.addBindValue(brandEdit->text());
        query.addBindValue(materialEdit->text());
        query.addBindValue(priceSpinBox->value());
        query.addBindValue(stockSpinBox->value());
    }

    if (query.exec()) {
        accept();
    } else {
        QMessageBox::critical(this, "Помилка",
                              "Не вдалося зберегти дані:\n" + query.lastError().text());
    }
}

void FurnitureDialog::onCancel()
{
    reject();
}
