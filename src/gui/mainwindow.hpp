#pragma once
#include <QMainWindow>
#include <QString>
#include <QTcpSocket>
#include <QList>
#include "leitner.hpp"

class QLabel;
class QPushButton;
class QGridLayout;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void checkAnswer();
    void startNewRound();
    void onSocketReadyRead();
    void requestNewWord(int count);
    void nextCard();

private:
    void loadNextCard();
    void showRoundResults();
    QList<QString> getRandomOptions(const QString& correctTranslation);

    LeitnerSystem m_system;
    QTcpSocket* m_socket;

    QLabel* m_wordLabel;
    QLabel* m_roundResultsLabel;
    QList<QPushButton*> m_optionButtons;
    QPushButton* m_nextRoundBtn;
    QPushButton* m_nextCardBtn;

    QString m_currentCorrectTranslation;
    bool m_waitingForNext;
    int m_expectedWords;
    bool m_isLoading;
};
