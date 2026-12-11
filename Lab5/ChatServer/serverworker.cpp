#include "serverworker.h"

ServerWorker::ServerWorker(QObject *parent)
    : QObject{parent}
{
    m_serverSocket = new QTcpSocket(this);
    connect(m_serverSocket, &QTcpSocket::readyRead, this, &ServerWorker::onReadyRead);
}

bool ServerWorker::setSocketDescriptor(qintptr socketDescriptor)
{
    return m_serverSocket->setSocketDescriptor(socketDescriptor);
}

void ServerWorker::onReadyRead()
{
    // 第 3 步只验证"能收到字节"，先把原始内容打出来
    const QByteArray data = m_serverSocket->readAll();
    emit logMessage(QString("收到 %1 字节: %2").arg(data.size()).arg(QString::fromUtf8(data)));
}
