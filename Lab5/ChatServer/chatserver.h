#ifndef CHATSERVER_H
#define CHATSERVER_H

#include <QTcpServer>
#include <QObject>
#include <QVector>
#include <QJsonObject>
#include "serverworker.h"

class ChatServer : public QTcpServer
{
    Q_OBJECT
public:
    explicit ChatServer(QObject *parent = nullptr);

signals:
    void logMessage(const QString &msg);

public slots:
    void stopServer();
    void jsonReceived(ServerWorker *sender, const QJsonObject &docObj);

protected:
    void incomingConnection(qintptr socketDescriptor) override;
    void broadcast(const QJsonObject &message, ServerWorker *exclude);
    void broadcastUserList();

private:
    QVector<ServerWorker *> m_clients;
};
#endif // CHATSERVER_H
