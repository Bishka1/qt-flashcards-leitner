#include "leitner.hpp"

LeitnerSystem::LeitnerSystem() {}

void LeitnerSystem::addCard(const QString& word, const QString& translation) {
    Card card;
    card.word = word;
    card.translation = translation;
    card.boxLevel = 1;
    m_cards.append(card);
}

void LeitnerSystem::processAnswer(int cardIndex, bool isCorrect) {
    if (cardIndex < 0 || cardIndex >= m_cards.size()) return;

    if (isCorrect) {
        if (m_cards[cardIndex].boxLevel < 5) {
            m_cards[cardIndex].boxLevel++;
        }
    } else {
        m_cards[cardIndex].boxLevel = 1;
    }
}

QList<Card> LeitnerSystem::getCardsToReview() const {
    return m_cards;
}

int LeitnerSystem::getCardCount() const {
    return m_cards.size();
}
