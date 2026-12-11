#ifndef CHATSERVER_H
#define CHATSERVER_H

#include <QTcpServer>
#include <QObject>
#include <QVector>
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

protected:
    void incomingConnection(qintptr socketDescriptor) override;

private:
    QVector<ServerWorker *> m_clients;
};
#endif // CHATSERVER_H
