#include "Dbmanager.h"
#include <QSqlError>
#include <QDebug>
#include <QCoreApplication>

bool DBManager::open() {
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("./data.db");
    qDebug() << "TEST";
    if (!db.open()) {
        qDebug() << "DB error:" << db.lastError().text();
        return false;
    }
    qWarning() << "DB path:"
               << QCoreApplication::applicationDirPath() + "/data.db";
    return true;
}
