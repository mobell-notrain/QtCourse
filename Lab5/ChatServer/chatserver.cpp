#include "chatserver.h"
#include "serverworker.h"
#include <QJsonValue>
#include <QJsonObject>
#include <QJsonArray>   // 【新增】userlist 里用到 QJsonArray

ChatServer::ChatServer(QObject *parent):
    QTcpServer(parent)
{

}

void ChatServer::incomingConnection(qintptr socketDescriptor)
{
    ServerWorker *worker = new ServerWorker(this);
    if(!worker->setSocketDescriptor(socketDescriptor)){
        worker->deleteLater();
        return;
    }

    connect(worker,&ServerWorker::logMessage,this,&ChatServer::logMessage);
    connect(worker,&ServerWorker::jsonReceived,this,&ChatServer::jsonReceived);
    // 【修改】原来这里用的是 std::bind(&ChatServer::userDisconnected,this,worker)，
    // 而信号名 disconnectedFromClient 在 ServerWorker 里并不存在（编译不过）；
    // 现在信号已补上，参数就是 worker，直接用成员函数指针连接即可。
    connect(worker,&ServerWorker::disconnectedFromClient,this,&ChatServer::userDisconnected);

    m_clients.append(worker);
    emit logMessage("新的用户连接上了");

}

void ChatServer::broadcast(const QJsonObject &message, ServerWorker *exclude)
{
    for(ServerWorker *worker:m_clients){
        // 【修改】原来没用上 exclude 参数，消息会再发回给发送者；
        // 现在跳过被排除的 worker（传 nullptr 表示发给所有人）。
        if (worker == exclude)
            continue;
        worker->sendJson(message);
    }
}

void ChatServer::broadcastUserList()
{
    // 【新增】遍历 m_clients 收集用户名；同名只保留一个（防止同一账号重复登录时列表重复）。
    QJsonArray users;
    QStringList seen;
    for (ServerWorker *worker : m_clients) {
        const QString name = worker->userName();
        if (!name.isEmpty() && !seen.contains(name)) {
            seen.append(name);
            users.append(name);
        }
    }

    QJsonObject userListMessage;
    userListMessage["type"] = "userlist";
    userListMessage["users"] = users;
    broadcast(userListMessage, nullptr);
}

void ChatServer::stopServer()
{
    // 【修改】原来只 close() 监听，已连接的客户端不会被断开，它们的用户列表也不会刷新。
    // 这里主动断开并清理所有 worker（deleteLater 会关闭对应 socket）。
    const QVector<ServerWorker *> clients = m_clients;
    m_clients.clear();
    for (ServerWorker *worker : clients)
        worker->deleteLater();
    close();
}

void ChatServer::jsonReceived(ServerWorker *sender, const QJsonObject &docObj)
{
    const QJsonValue typeVal = docObj.value("type");
    if (typeVal.isNull() || !typeVal.isString())
        return;
    if (typeVal.toString().compare("message", Qt::CaseInsensitive) == 0) {
        const QJsonValue textVal = docObj.value("text");
        if (textVal.isNull() || !textVal.isString())
            return;
        const QString text = textVal.toString().trimmed();
        if (text.isEmpty())
            return;
        QJsonObject message;
        message["type"] = "message";
        message["text"] = text;
        message["sender"] = sender->userName();

        // 【修改】原来这里传的是 sender，把发送者本人排除在外，
        // 而客户端又没有做本地回显，结果 A 发的消息 A 自己完全看不到。
        // 改成 nullptr：消息广播给所有人（包括发送者），客户端只负责显示，
        // 这样每个客户端看到的顺序和内容都一致，也不会出现“只有别人能看到”的情况。
        broadcast(message, nullptr);
    }else if(typeVal.toString().compare("login",Qt::CaseInsensitive)==0){
        const QJsonValue usernameVal = docObj.value("text");
        if(usernameVal.isNull()||!usernameVal.isString())
            return;

        sender->setUserName(usernameVal.toString());

        broadcastUserList();

        QJsonObject connectedMessage;
        connectedMessage["type"] = "newuser";
        connectedMessage["username"] = usernameVal.toString();
        broadcast(connectedMessage, sender);
    }
}

void ChatServer::userDisconnected(ServerWorker *sender)
{
    // 【修改】先把 worker 从 m_clients 里移除，再刷新列表；
    // 否则已断开的连接会一直留在名单里，用户重新登录就会出现两个同名条目、越积越多。
    const QString userName = sender->userName();
    m_clients.removeAll(sender);
    sender->deleteLater();

    if (!userName.isEmpty()) {
        // 通知其他人“某某离开了”，用于聊天区提示
        QJsonObject disconnectedMessage;
        disconnectedMessage["type"] = "userdisconnected";
        disconnectedMessage["username"] = userName;
        broadcast(disconnectedMessage, nullptr);
        emit logMessage(userName + " 离开了聊天室");
    }

    // 【新增】广播刷新后的完整用户列表，其他客户端的用户栏才会去掉这个人
    broadcastUserList();
}
