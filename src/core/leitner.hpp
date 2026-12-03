#pragma once
#include <QString>
#include <QList>

struct Card {
    QString word;
    QString translation;
    int boxLevel = 1;
};

class LeitnerSystem {
public:
    LeitnerSystem();
    void addCard(const QString& word, const QString& translation);
    void processAnswer(int cardIndex, bool isCorrect);
    QList<Card> getCardsToReview() const;
    int getCardCount() const;

private:
    QList<Card> m_cards;
};
