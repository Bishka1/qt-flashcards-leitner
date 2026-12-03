#pragma once

#include <QMainWindow>
#include <QString>
#include "leitner.hpp"

class QLabel;
class QPushButton;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void showAnswer();
    void nextCard();
    void markCorrect();
    void markWrong();

private:
    void loadNextCard();
    void updateUI();

    LeitnerSystem m_system;
    int m_currentCardIndex = -1;

    QLabel* m_wordLabel;
    QLabel* m_translationLabel;
    QPushButton* m_showAnswerBtn;
    QPushButton* m_correctBtn;
    QPushButton* m_wrongBtn;
};
