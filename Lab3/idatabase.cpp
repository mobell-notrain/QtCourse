#include "idatabase.h"

void IDatabase::ininDatabase()
{
    database = QSqlDatabase::addDatabase("QSQLITE");
    QString aFile = "D:/Navicat Premium Lite 18/test.sqlite/test.sqlite";
    database.setDatabaseName(aFile);

    if(!database.open()){
        qDebug() << "数据库打开失败:" << database.lastError().text() << "路径:" << aFile;
    }else
        qDebug() << "数据库打开成功:" << aFile << "表:" << database.tables();
}

IDatabase::IDatabase(QObject *parent)
    : QObject{parent}
{
    ininDatabase();
}
