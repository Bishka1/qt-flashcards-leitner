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
    QString data = QString::fromUtf8(clientSocket->readAll());

    if (data.startsWith("GET_WORD")) {
        QStringList parts = data.split(" ");
        int count = 20;
        if (parts.size() > 1) {
            count = parts[1].toInt();
        }

        qDebug() << "Клиент запросил" << count << "слов...";
        m_apiClient->fetchRandomWord();
    }
}

void Server::onApiWordReceived(const QString& word, const QString& translation)
{
    if (m_currentClient && m_currentClient->state() == QAbstractSocket::ConnectedState) {
        QString data = word + ":" + translation + "\n";
        m_currentClient->write(data.toUtf8());
        m_currentClient->flush();
    }
}
