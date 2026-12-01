#include "mainwindow.h"
#include <QApplication>
#include <QtSql>
#include <QDebug>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    // Проверка наличия драйвера
    if (!QSqlDatabase::drivers().contains("QMYSQL")) {
        qDebug() << "Драйвер QMYSQL не загружен! Проверьте libmysql.dll рядом с exe.";
        return -1;
    }

    // Подключение к базе данных
    QSqlDatabase db = QSqlDatabase::addDatabase("QMYSQL");
    db.setHostName("127.0.0.1");
    db.setPort(3306);
    db.setDatabaseName("ppr_db");
    db.setUserName("root");
    db.setPassword("");

    if (!db.open()) {
        qDebug() << "Ошибка подключения:" << db.lastError().text();
        return -1;
    }

    qDebug() << "Подключение установлено!";

    MainWindow w;
    w.show();
    return app.exec();
}
