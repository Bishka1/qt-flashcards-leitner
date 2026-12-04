#pragma once
#include <QString>
#include <QList>
#include <QDateTime>

struct Card {
    QString word;
    QString translation;
    int boxLevel = 1;
    QDateTime nextReviewDate;
    bool lastAnswerCorrect = false;
};

class LeitnerSystem {
public:
    LeitnerSystem();
    void addCard(const QString& word, const QString& translation);
    void processAnswer(int cardIndex, bool isCorrect);
    QList<Card> getCardsForReview();
    int getCardCount() const;
    int getCardIndexByWord(const QString& word) const;

    void resetRound();
    QList<Card> getRoundResults() const;

    void removeCorrectCards();

private:
    QList<Card> m_cards;
    int getIntervalDays(int boxLevel) const;
};
