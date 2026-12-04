#include "apiclient.hpp"
#include <QJsonDocument>
#include <QJsonArray>
#include <QNetworkReply>
#include <QRandomGenerator>

ApiClient::ApiClient(QObject *parent) : QObject(parent)
{
    m_manager = new QNetworkAccessManager(this);
}

void ApiClient::fetchRandomWord()
{
    qDebug() << "Запрос к API...";
    QNetworkRequest request(QUrl("https://random-word-api.herokuapp.com/word"));

    request.setHeader(QNetworkRequest::UserAgentHeader, "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36");
    request.setAttribute(QNetworkRequest::RedirectPolicyAttribute, QNetworkRequest::NoLessSafeRedirectPolicy);

    QNetworkReply* reply = m_manager->get(request);

    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        if (reply->error()) {
            qDebug() << "Ошибка API:" << reply->errorString();
	    QStringList backupWords = {"apple", "dog", "cat", "car", "pen"};
            int rIdx = QRandomGenerator::global()->bounded(backupWords.size());
            emit wordReceived(backupWords[rIdx]);
            reply->deleteLater();
            return;
        }

        QByteArray response = reply->readAll();
        QJsonDocument doc = QJsonDocument::fromJson(response);
        QJsonArray array = doc.array();

        if (!array.isEmpty()) {
            qDebug() << "API вернуло слово:" << array[0].toString();
	    emit wordReceived(array[0].toString());
        } else {
            emit errorOccurred("Empty response");
        }
        reply->deleteLater();
    });
}
