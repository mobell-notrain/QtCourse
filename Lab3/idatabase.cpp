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

QString IDatabase::userLogin(QString userName, QString password)
{
    QSqlQuery query;
    query.prepare("select username,password from user where username = :USER");
    query.bindValue(":USER",userName);
    query.exec();
    if(query.first()&&query.value("username").isValid()){
        QString passwd = query.value("password").toString();
        if(passwd==password){
            qDebug() << "login OK, user:" << userName;
            return "loginOK";
        }
        else{
            qDebug() << "password mismatch, user:" << userName;
            return "worngPassword";
        }
    }else{
        qDebug()<<"no such user";
        return "WrongUserName";
    }
}

IDatabase::IDatabase(QObject *parent)
    : QObject{parent}
{
    ininDatabase();
}
