#include <QtTest>
#include "leitner.hpp"

class TestLeitner : public QObject
{
    Q_OBJECT

private slots:
    void testAddCard();
    void testProcessCorrectAnswer();
    void testProcessWrongAnswer();
    void testReviewIntervals();
    void testGetCardsForReview();
    void testInvalidIndex();
    void testMaxBoxLevel();
    void testRemoveCorrectCards();
};

void TestLeitner::testAddCard()
{
    LeitnerSystem system;
    QCOMPARE(system.getCardCount(), 0);

    system.addCard("apple", "яблоко");
    QCOMPARE(system.getCardCount(), 1);
}

void TestLeitner::testProcessCorrectAnswer()
{
    LeitnerSystem system;
    system.addCard("cat", "кот");

    QList<Card> cards = system.getCardsForReview();
    QCOMPARE(cards.size(), 1);
    QCOMPARE(cards.first().boxLevel, 1);

    system.processAnswer(0, true);
    QCOMPARE(system.getCardsForReview().size(), 0);
}

void TestLeitner::testProcessWrongAnswer()
{
    LeitnerSystem system;
    system.addCard("dog", "собака");

    system.processAnswer(0, true);
    system.processAnswer(0, false);

    QCOMPARE(system.getCardsForReview().size(), 0);
    QCOMPARE(system.getCardCount(), 1);
}

void TestLeitner::testReviewIntervals()
{
    LeitnerSystem system;
    system.addCard("car", "машина");

    system.processAnswer(0, true);
    QCOMPARE(system.getCardsForReview().size(), 0);
}

void TestLeitner::testGetCardsForReview()
{
    LeitnerSystem system;
    system.addCard("a", "1");
    system.addCard("b", "2");

    QCOMPARE(system.getCardsForReview().size(), 2);

    system.processAnswer(0, true);
    QCOMPARE(system.getCardsForReview().size(), 1);
}

void TestLeitner::testInvalidIndex()
{
    LeitnerSystem system;
    system.addCard("test", "тест");

    system.processAnswer(-1, true);
    system.processAnswer(10, true);

    QCOMPARE(system.getCardCount(), 1);
}

void TestLeitner::testMaxBoxLevel()
{
    LeitnerSystem system;
    system.addCard("max", "макс");

    for(int i = 0; i < 5; i++) {
        system.processAnswer(0, true);
    }

    system.processAnswer(0, true);

    QCOMPARE(system.getCardCount(), 1);
}

void TestLeitner::testRemoveCorrectCards()
{
    LeitnerSystem system;
    system.addCard("apple", "яблоко");
    system.addCard("dog", "собака");
    system.addCard("cat", "кот");

    system.processAnswer(0, true);
    system.processAnswer(1, false);
    system.processAnswer(2, true);

    QCOMPARE(system.getCardCount(), 3);

    system.removeCorrectCards();

    QCOMPARE(system.getCardCount(), 1);

    QList<Card> remaining = system.getRoundResults();
    QCOMPARE(remaining.first().word, QString("dog"));
}

QTEST_MAIN(TestLeitner)
#include "test_leitner.moc"
