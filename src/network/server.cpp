#include "server.hpp"
#include <QDebug>

Server::Server(QObject *parent) : QTcpServer(parent), m_currentClient(nullptr)
{
    m_apiClient = new ApiClient(this);
    connect(m_apiClient, &ApiClient::wordReceived, this, &Server::onApiWordReceived);
}

void Server::incomingConnection(qintptr socketDescriptor)
{
    QTcpSocket* clientSocket = new QTcpSocket(this);
    clientSocket->setSocketDescriptor(socketDescriptor);

    m_currentClient = clientSocket;
    qDebug() << "Client connected!";

    connect(clientSocket, &QTcpSocket::readyRead, this, &Server::onClientReadyRead);
}

void Server::onClientReadyRead()
{
    QTcpSocket* clientSocket = qobject_cast<QTcpSocket*>(sender());
    if (!clientSocket) return;

    m_currentClient = clientSocket;
    QByteArray data = clientSocket->readAll();

    if (data.contains("GET_WORD")) {
        qDebug() << "Клиент запросил слова...";
        for (int i = 0; i < 20; ++i) {
            m_apiClient->fetchRandomWord();
        }
    }
}

void Server::onApiWordReceived(const QString& word)
{
    qDebug() << "Отправляем клиенту слово:" << word;
    if (m_currentClient && m_currentClient->state() == QAbstractSocket::ConnectedState) {
        m_currentClient->write((word + "\n").toUtf8());
        m_currentClient->flush();
    }
}
