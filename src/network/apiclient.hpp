#pragma once
#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QStringList>

class ApiClient : public QObject
{
    Q_OBJECT
public:
    explicit ApiClient(QObject *parent = nullptr);
    void fetchRandomWord();

signals:
    void wordReceived(const QString& word, const QString& translation);

private:
    QNetworkAccessManager* m_manager;
    void translateWord(const QString& word);
    void requestBatchOfWords();
    int m_wordsRemaining = 0;
};
