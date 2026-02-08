// supplierdialog.cpp
#include "suplierdialogs.h"
#include <QVBoxLayout>
#include <QHeaderView>

SupplierDialog::SupplierDialog(QWidget *parent, QSqlDatabase &db)
    : QDialog(parent), database(db)
{
    setupUI();
}

void SupplierDialog::setupUI()
{
    setWindowTitle("Постачальники");
    resize(700, 400);

    QVBoxLayout *layout = new QVBoxLayout(this);

    tableView = new QTableView(this);
    model = new QSqlTableModel(this, database);
    model->setTable("suppliers");
    model->setEditStrategy(QSqlTableModel::OnManualSubmit);

    model->setHeaderData(1, Qt::Horizontal, "Назва");
    model->setHeaderData(2, Qt::Horizontal, "Контактна особа");
    model->setHeaderData(3, Qt::Horizontal, "Телефон");
    model->setHeaderData(4, Qt::Horizontal, "Email");
    model->setHeaderData(5, Qt::Horizontal, "Адреса");

    model->select();
    tableView->setModel(model);
    tableView->hideColumn(0);
    tableView->horizontalHeader()->setStretchLastSection(true);

    layout->addWidget(tableView);
}

// materialdialog.cpp
#include "materialdialog.h"
#include <QVBoxLayout>
#include <QHeaderView>

MaterialDialog::MaterialDialog(QWidget *parent, QSqlDatabase &db)
    : QDialog(parent), database(db)
{
    setupUI();
}

void MaterialDialog::setupUI()
{
    setWindowTitle("Матеріали");
    resize(700, 400);

    QVBoxLayout *layout = new QVBoxLayout(this);

    tableView = new QTableView(this);
    model = new QSqlTableModel(this, database);
    model->setTable("materials");
    model->setEditStrategy(QSqlTableModel::OnManualSubmit);

    model->setHeaderData(1, Qt::Horizontal, "Назва");
    model->setHeaderData(2, Qt::Horizontal, "Тип");
    model->setHeaderData(3, Qt::Horizontal, "Одиниця");
    model->setHeaderData(4, Qt::Horizontal, "Ціна");
    model->setHeaderData(5, Qt::Horizontal, "Постачальник");
    model->setHeaderData(6, Qt::Horizontal, "На складі");

    model->select();
    tableView->setModel(model);
    tableView->hideColumn(0);
    tableView->horizontalHeader()->setStretchLastSection(true);

    layout->addWidget(tableView);
}

// logindialog.cpp
#include "logindialog.h"
#include <QVBoxLayout>
#include <QFormLayout>
#include <QLabel>
#include <QMessageBox>
#include <QSqlQuery>
#include <QCryptographicHash>

LoginDialog::LoginDialog(QWidget *parent)
    : QDialog(parent)
{
    setupUI();
}

void LoginDialog::setupUI()
{
    setWindowTitle("Авторизація");
    setFixedSize(350, 200);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    QLabel *titleLabel = new QLabel("Вхід в систему", this);
    QFont titleFont = titleLabel->font();
    titleFont.setPointSize(14);
    titleFont.setBold(true);
    titleLabel->setFont(titleFont);
    titleLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(titleLabel);

    mainLayout->addSpacing(20);

    QFormLayout *formLayout = new QFormLayout();

    usernameEdit = new QLineEdit(this);
    usernameEdit->setPlaceholderText("admin");
    formLayout->addRow("Логін:", usernameEdit);

    passwordEdit = new QLineEdit(this);
    passwordEdit->setEchoMode(QLineEdit::Password);
    passwordEdit->setPlaceholderText("admin123");
    formLayout->addRow("Пароль:", passwordEdit);

    mainLayout->addLayout(formLayout);
    mainLayout->addSpacing(20);

    btnLogin = new QPushButton("Увійти", this);
    btnLogin->setStyleSheet("QPushButton { background-color: #4CAF50; color: white; padding: 10px; }");
    mainLayout->addWidget(btnLogin);

    QLabel *hintLabel = new QLabel("Підказка: admin / admin123", this);
    hintLabel->setStyleSheet("color: gray; font-size: 10px;");
    mainLayout->addWidget(hintLabel);

    connect(btnLogin, &QPushButton::clicked, this, &LoginDialog::onLogin);
    connect(passwordEdit, &QLineEdit::returnPressed, this, &LoginDialog::onLogin);
}

void LoginDialog::onLogin()
{
    QString user = usernameEdit->text();
    QString pass = passwordEdit->text();

    if (user.isEmpty() || pass.isEmpty()) {
        QMessageBox::warning(this, "Помилка", "Введіть логін та пароль");
        accept();
        return;
    }

    // Simple validation (you can add password hashing)
    if (user == "admin" && pass == "admin123") {
        username = user;
        userRole = "admin";
        accept();
    } else if (user == "manager" && pass == "manager123") {
        username = user;
        userRole = "manager";
        accept();
    } else {
        QMessageBox::warning(this, "Помилка", "Невірний логін або пароль");
        accept();
    }
}


// orderdialog.cpp
#include "orderdialog.h"
#include <QMessageBox>
#include <QDebug>



void OrderDialog::setupUI()
{
    setWindowTitle("Замовлення");
    resize(700, 400);

    QVBoxLayout *layout = new QVBoxLayout(this);

    tableView = new QTableView(this);
    model = new QSqlTableModel(this, database);
    model->setTable("orders");
    model->setEditStrategy(QSqlTableModel::OnManualSubmit);

    model->setHeaderData(1, Qt::Horizontal, "Номер замовлення");
    model->setHeaderData(2, Qt::Horizontal, "ПІБ клієнта");
    model->setHeaderData(3, Qt::Horizontal, "Номер телефону");
    model->setHeaderData(4, Qt::Horizontal, "Email");
    model->setHeaderData(5, Qt::Horizontal, "Адреса");
    model->setHeaderData(6, Qt::Horizontal, "Дата замовлення");
    model->setHeaderData(7, Qt::Horizontal, "Дата доставки");
    model->setHeaderData(8, Qt::Horizontal, "Статус");
    model->setHeaderData(9, Qt::Horizontal, "Ціна");
    model->setHeaderData(10, Qt::Horizontal, "Додатково");


    model->select();
    tableView->setModel(model);
    tableView->hideColumn(0);
    tableView->horizontalHeader()->setStretchLastSection(true);

    layout->addWidget(tableView);
}


OrderDialog::OrderDialog(QWidget *parent, QSqlDatabase &db)
    : QDialog(parent), database(db)
{
    setupUI();
}
