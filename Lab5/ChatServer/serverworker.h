#ifndef SERVERWORKER_H
#define SERVERWORKER_H

#include <QObject>
#include <QTcpSocket>
// 【新增】头文件里用到了 QJsonObject，必须显式包含
#include <QJsonObject>

class ServerWorker : public QObject
{
    Q_OBJECT
public:
    explicit ServerWorker(QObject *parent = nullptr);
    virtual bool setSocketDescriptor(qintptr socketDescriptor);

    QString userName();
    void setUserName(QString user);

signals:
    void logMessage(const QString &msg);
    // 【修改】原来参数是 const QJsonObject *（指针），
    // 但 onReadyRead 里 emit 的是 jsonDoc.object()（对象本身），
    // 编译报 "cannot convert 'QJsonObject' to 'const QJsonObject*'"；
    // chatserver.cpp 里实现的也是引用版本。这里统一改成 const 引用。
    void jsonReceived(ServerWorker *sender, const QJsonObject &docObj);
    // 【新增】客户端断开时发出，ChatServer 用它把 worker 从 m_clients 里移除。
    // 名字和 chatserver.cpp 里 connect 用的一致（disconnectedFromClient）。
    void disconnectedFromClient(ServerWorker *sender);

private:
    QTcpSocket *m_serverSocket;
    QString m_userName;

public slots:
    void onReadyRead();
    void sendMessage(const QString &text,const QString &type = "message");
    void sendJson(const QJsonObject &json);
    void onDisconnected();   // 【新增】转发 socket 的 disconnected 信号
};

#endif // SERVERWORKER_H
