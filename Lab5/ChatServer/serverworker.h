#ifndef SERVERWORKER_H
#define SERVERWORKER_H

#include <QObject>
#include <QTcpSocket>

class ServerWorker : public QObject
{
    Q_OBJECT
public:
    explicit ServerWorker(QObject *parent = nullptr);
    bool setSocketDescriptor(qintptr socketDescriptor);

signals:
    void logMessage(const QString &msg);

private:
    QTcpSocket *m_serverSocket;

public slots:
    void onReadyRead();
};
#endif // SERVERWORKER_H
