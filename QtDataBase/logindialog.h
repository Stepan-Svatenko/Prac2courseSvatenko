// logindialog.h
#ifndef LOGINDIALOG_H
#define LOGINDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QPushButton>
#include <QSqlDatabase>

class LoginDialog : public QDialog
{
    Q_OBJECT
public:
    LoginDialog(QWidget *parent = nullptr);
    QString getUsername() const { return username; }
    QString getUserRole() const { return userRole; }

private slots:
    void onLogin();

private:
    void setupUI();
    QLineEdit *usernameEdit;
    QLineEdit *passwordEdit;
    QPushButton *btnLogin;
    QString username;
    QString userRole;
};

#endif
