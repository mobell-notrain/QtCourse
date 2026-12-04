#ifndef IDATABASE_H
#define IDATABASE_H

#include <QObject>
#include <Qtsql>
#include <QSqlDatabase>
#include <QDataWidgetMapper>

class IDatabase : public QObject
{
    Q_OBJECT
public:

    static IDatabase &getInstance()
    {
        static IDatabase instance;
        return instance;
    }

    QString userLogin(QString userName,QString password);



private:
    explicit IDatabase(QObject *parent = nullptr);
    IDatabase(IDatabase const &)     = delete;
    void operator=(IDatabase const &) = delete;

    QSqlDatabase database;

    void ininDatabase();

signals:

public:
    bool initPatientModel();
    int addNewPatient();
    bool searchPatient(QString filter);
    void deleteCurrentPatient();
    bool submitPatient();
    // 【恢复】这个声明之前被删掉了，而 idatabase.cpp 里有定义、patienteditview.cpp 里在调用，
    // 于是 clangd 报 "Out-of-line definition of 'submitPatientEdit' does not match any declaration"，
    // 编译也会报 'submitPatientEdit' is not a member / undefined reference。
    bool submitPatientEdit();
    void revertPatientEdit();

    QSqlTableModel *patientTabModel;
    QItemSelectionModel *thePatientSelection;

};

#endif // IDATABASE_H
