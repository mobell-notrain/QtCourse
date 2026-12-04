#include "idatabase.h"
#include <QUuid>

void IDatabase::ininDatabase()
{
    database = QSqlDatabase::addDatabase("QSQLITE");
    // 【修改】原路径写成 "D:\\Navicat Premium Lite 18\test.sqlite\test.sqlite"，
    // 后面两个反斜杠 + t 是制表符转义（\t），实际路径变成
    // "D:\Navicat Premium Lite 18<TAB>est.sqlite<TAB>est.sqlite"，open() 必然失败。
    // 统一改用正斜杠，C/C++ 里不需要转义，跨平台也不会出问题。
    QString aFile = "D:/Navicat Premium Lite 18/test.sqlite/test.sqlite";
    database.setDatabaseName(aFile);

    if(!database.open()){
        // 【修改】打开失败时把 Qt 的错误信息和实际路径一起打出来，方便定位
        qDebug() << "数据库打开失败:" << database.lastError().text() << "路径:" << aFile;
    }else
        qDebug() << "数据库打开成功:" << aFile << "表:" << database.tables();
}

bool IDatabase::initPatientModel()
{
    patientTabModel = new QSqlTableModel(this,database);
    patientTabModel->setTable("patient");
    patientTabModel->setEditStrategy(QSqlTableModel::OnManualSubmit);
    patientTabModel->setSort(patientTabModel->fieldIndex("name"),Qt::AscendingOrder);
    if(!(patientTabModel->select()))
        return false;

    thePatientSelection = new QItemSelectionModel(patientTabModel);
    return true;
}

int IDatabase::addNewPatient()
{
    patientTabModel->insertRow(patientTabModel->rowCount(),QModelIndex());

    QModelIndex curIndex = patientTabModel->index(patientTabModel->rowCount() - 1,1);

    int curRecNo = curIndex.row();
    QSqlRecord curRec = patientTabModel->record(curRecNo);
    curRec.setValue("CREATEDTIMESTAMP",QDateTime::currentDateTime().toString("yyyy-MM-dd"));
    curRec.setValue("ID",QUuid::createUuid().toString(QUuid::WithoutBraces));

    patientTabModel->setRecord(curRecNo,curRec);

    return curIndex.row();
}

bool IDatabase::searchPatient(QString filter)
{
    patientTabModel->setFilter(filter);
    return patientTabModel->select();
}

void IDatabase::deleteCurrentPatient()
{
    QModelIndex curIndex = thePatientSelection->currentIndex();
    patientTabModel->removeRow(curIndex.row());
    patientTabModel->submitAll();
    patientTabModel->select();
}

bool IDatabase::submitPatient()
{
    return patientTabModel->submitAll();
}

// 【新增】这个函数在 idatabase.h 里早就声明了，patienteditview.cpp 也调用了，
// 但一直没写实现，所以链接时报 undefined reference to `IDatabase::submitPatientEdit()'。
// 保存按钮 → 把模型里的改动（新增/修改）真正写回数据库。
bool IDatabase::submitPatientEdit()
{
    const bool ok = patientTabModel->submitAll();
    if (!ok) {
        qDebug() << "保存患者失败:" << patientTabModel->lastError().text();
    } else {
        // 提交成功后重新查一次库，让列表按 name 排序、并刷新自增行
        patientTabModel->select();
        qDebug() << "患者保存成功";
    }
    return ok;
}

void IDatabase::revertPatientEdit()
{
   patientTabModel->revertAll();
}

QString IDatabase::userLogin(QString userName, QString password)
{
    //return "loginOK";
    QSqlQuery query;
    query.prepare("select username,password from user where username = :USER");
    query.bindValue(":USER",userName);
    query.exec();
    if(query.first()&&query.value("username").isValid()){
        QString passwd = query.value("password").toString();
        if(passwd==password){
            // 【新增】登录成功的日志
            qDebug() << "login OK, user:" << userName;
            return "loginOK";
        }
        else{
            // 【新增】这个分支原来直接 return，没有任何打印，
            // 这就是"用户名存在但密码错误时应用程序输出里什么都没有"的原因
            qDebug() << "password mismatch, user:" << userName;
            return "worngPassword";
        }
    }else{
        qDebug()<<"no such user";
        return "WrongUserName";
    }
    // 【修改】删掉了原来这里永远执行不到的 query.first();，
    // 它也是编译警告 control reaches end of non-void function 的来源
}

IDatabase::IDatabase(QObject *parent)
    : QObject{parent}
{
    ininDatabase();
}
