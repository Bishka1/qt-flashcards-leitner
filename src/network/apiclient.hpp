#pragma once
#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>

class ApiClient : public QObject
{
    Q_OBJECT
public:
    explicit ApiClient(QObject *parent = nullptr);
    void fetchRandomWord();

signals:
    void wordReceived(const QString& word);
    void errorOccurred(const QString& error);

private:
    QNetworkAccessManager* m_manager;
};
