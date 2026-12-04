#include "apiclient.hpp"
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QRandomGenerator>
#include <QUrlQuery>
#include <QUrl>

ApiClient::ApiClient(QObject *parent) : QObject(parent)
{
    m_manager = new QNetworkAccessManager(this);
}

void ApiClient::fetchRandomWord()
{
    m_wordsRemaining = 20;
    requestBatchOfWords();
}

void ApiClient::requestBatchOfWords()
{
    if (m_wordsRemaining <= 0) return;

    QNetworkRequest request(QUrl("https://random-word-api.herokuapp.com/word?number=5&diff=1"));
    request.setHeader(QNetworkRequest::UserAgentHeader, "Mozilla/5.0");

    QNetworkReply* reply = m_manager->get(request);
    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        if (!reply->error()) {
            QByteArray response = reply->readAll();
            QJsonDocument doc = QJsonDocument::fromJson(response);
            QJsonArray array = doc.array();

            for (const QJsonValue& value : array) {
                QString word = value.toString();

                if (word.length() >= 3 && word.length() <= 9) {
                    translateWord(word);
                    m_wordsRemaining--;
                }

                if (m_wordsRemaining <= 0) break;
            }
        }
        reply->deleteLater();

        if (m_wordsRemaining > 0) {
            requestBatchOfWords();
        }
    });
}

void ApiClient::translateWord(const QString& word)
{
    QString url = "https://translate.googleapis.com/translate_a/single?client=gtx&sl=en&tl=ru&dt=t&q=" + word;
    QNetworkRequest req((QUrl(url)));
    req.setHeader(QNetworkRequest::UserAgentHeader, "Mozilla/5.0");

    QNetworkReply* reply = m_manager->get(req);
    connect(reply, &QNetworkReply::finished, this, [this, reply, word]() {
        QString translatedText = "Перевод " + word;

        if (!reply->error()) {
            QByteArray data = reply->readAll();

            QJsonDocument doc = QJsonDocument::fromJson(data);
            QJsonArray rootArray = doc.array();
            if (!rootArray.isEmpty()) {
                QJsonArray firstLevel = rootArray[0].toArray();
                if (!firstLevel.isEmpty()) {
                    QJsonArray secondLevel = firstLevel[0].toArray();
                    if (!secondLevel.isEmpty()) {
                        translatedText = secondLevel[0].toString();
                    }
                }
            }
        }
        translatedText = translatedText.trimmed();
        if (translatedText.endsWith(".") || translatedText.endsWith(",")) {
            translatedText.chop(1);
        }
        emit wordReceived(word, translatedText);
        reply->deleteLater();
    });
}
