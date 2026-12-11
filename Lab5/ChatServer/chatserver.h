#ifndef CHATSERVER_H
#define CHATSERVER_H

#include <QTcpServer>
#include <QObject>
#include <QVector>
// 【新增】broadcast / jsonReceived 的参数用到 QJsonObject
#include <QJsonObject>
#include "serverworker.h"

class ChatServer : public QTcpServer
{
    // 【新增】必须有 Q_OBJECT：类里声明了 signals，没有这个宏时
    // connect(m_chatServer, &ChatServer::logMessage, ...) 会编译失败，
    // 报 "No Q_OBJECT in the class with the signal"。
    Q_OBJECT
public:
    explicit ChatServer(QObject *parent = nullptr);

protected:
    void incomingConnection(qintptr socketDescriptor) override;
    QVector<ServerWorker *> m_clients;

    void broadcast(const QJsonObject &message, ServerWorker *exclude);
    // 【新增】把“当前在线用户列表”广播给所有人；登录和断开时都调用它，
    // 保证各客户端的用户栏始终和服务器一致。
    void broadcastUserList();

signals:
    void logMessage(const QString& msg);

public slots:
    void stopServer();
    // 【修改】原来这里是 const QJsonObject *（指针），而 chatserver.cpp 实现的是引用，
    // 两边签名不一致，编译报 "no declaration matches ...jsonReceived"。
    // 统一成 const 引用，和 ServerWorker::jsonReceived 信号保持一致。
    void jsonReceived(ServerWorker *sender, const QJsonObject &docObj);
    void userDisconnected(ServerWorker *sender);


};
#endif // CHATSERVER_H
