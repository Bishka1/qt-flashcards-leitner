#include "leitner.hpp"

LeitnerSystem::LeitnerSystem() {}

int LeitnerSystem::getIntervalDays(int boxLevel) const {
    switch (boxLevel) {
        case 1: return 1;
        case 2: return 2;
        case 3: return 4;
        case 4: return 8;
        case 5: return 16;
        default: return 1;
    }
}

void LeitnerSystem::addCard(const QString& word, const QString& translation) {
    Card card;
    card.word = word;
    card.translation = translation;
    card.boxLevel = 1;
    card.nextReviewDate = QDateTime::currentDateTime();
    m_cards.append(card);
}

void LeitnerSystem::processAnswer(int cardIndex, bool isCorrect) {
    if (cardIndex < 0 || cardIndex >= m_cards.size()) return;

    m_cards[cardIndex].lastAnswerCorrect = isCorrect;

    if (isCorrect) {
        if (m_cards[cardIndex].boxLevel < 5) {
            m_cards[cardIndex].boxLevel++;
        }
    } else {
        m_cards[cardIndex].boxLevel = 1;
    }

    int days = getIntervalDays(m_cards[cardIndex].boxLevel);
    m_cards[cardIndex].nextReviewDate = QDateTime::currentDateTime().addDays(days);
}

QList<Card> LeitnerSystem::getCardsForReview() {
    QList<Card> result;
    QDateTime now = QDateTime::currentDateTime();
    for (const Card& card : m_cards) {
        if (card.nextReviewDate <= now) {
            result.append(card);
        }
    }
    return result;
}

int LeitnerSystem::getCardCount() const {
    return m_cards.size();
}

int LeitnerSystem::getCardIndexByWord(const QString& word) const {
    for (int i = 0; i < m_cards.size(); ++i) {
        if (m_cards[i].word == word) return i;
    }
    return -1;
}

void LeitnerSystem::resetRound() {
    for (auto& card : m_cards) {
        card.nextReviewDate = QDateTime::currentDateTime();
    }
}

QList<Card> LeitnerSystem::getRoundResults() const {
    return m_cards;
}

void LeitnerSystem::removeCorrectCards()
{
    QList<Card> remainingCards;
    for (const Card& card : m_cards) {
        if (!card.lastAnswerCorrect) {
            remainingCards.append(card);
        }
    }
    m_cards = remainingCards;
}
