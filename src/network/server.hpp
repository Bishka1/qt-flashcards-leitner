#pragma once
#include <QTcpServer>
#include <QTcpSocket>
#include "apiclient.hpp"

class Server : public QTcpServer
{
    Q_OBJECT
public:
    explicit Server(QObject *parent = nullptr);

protected:
    void incomingConnection(qintptr socketDescriptor) override;

private slots:
    void onClientReadyRead();
    void onApiWordReceived(const QString& word, const QString& translation);

private:
    ApiClient* m_apiClient;
    QTcpSocket* m_currentClient;
};
