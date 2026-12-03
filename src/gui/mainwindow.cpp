#include "mainwindow.hpp"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    setWindowTitle("Flashcards (Leitner)");
    resize(400, 300);

    QWidget* centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    m_wordLabel = new QLabel("Нажмите 'Начать'", centralWidget);
    m_wordLabel->setAlignment(Qt::AlignCenter);
    QFont font = m_wordLabel->font();
    font.setPointSize(24);
    font.setBold(true);
    m_wordLabel->setFont(font);

    m_translationLabel = new QLabel("", centralWidget);
    m_translationLabel->setAlignment(Qt::AlignCenter);
    m_translationLabel->setFont(font);
    m_translationLabel->setStyleSheet("color: green;");

    m_showAnswerBtn = new QPushButton("Показать ответ", centralWidget);
    m_correctBtn = new QPushButton("Знаю", centralWidget);
    m_wrongBtn = new QPushButton("Не знаю", centralWidget);

    m_showAnswerBtn->setFixedHeight(40);
    m_correctBtn->setFixedHeight(40);
    m_wrongBtn->setFixedHeight(40);

    m_correctBtn->hide();
    m_wrongBtn->hide();

    QVBoxLayout* mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->addWidget(m_wordLabel, 1);
    mainLayout->addWidget(m_translationLabel, 1);

    QHBoxLayout* btnLayout = new QHBoxLayout();
    btnLayout->addWidget(m_showAnswerBtn);
    btnLayout->addWidget(m_correctBtn);
    btnLayout->addWidget(m_wrongBtn);

    mainLayout->addLayout(btnLayout);
    centralWidget->setLayout(mainLayout);

    connect(m_showAnswerBtn, &QPushButton::clicked, this, &MainWindow::showAnswer);
    connect(m_correctBtn, &QPushButton::clicked, this, &MainWindow::markCorrect);
    connect(m_wrongBtn, &QPushButton::clicked, this, &MainWindow::markWrong);

    m_system.addCard("Apple", "Яблоко");
    m_system.addCard("Dog", "Собака");
    m_system.addCard("Cat", "Кот");
    m_system.addCard("Car", "Машина");

    loadNextCard();
}

MainWindow::~MainWindow() {}

void MainWindow::loadNextCard()
{
    QList<Card> cards = m_system.getCardsForReview();
    if (cards.isEmpty()) {
        m_wordLabel->setText("Все карточки на сегодня пройдены!");
        m_translationLabel->setText("");
        m_showAnswerBtn->setEnabled(false);
        return;
    }

    m_currentCardIndex = 0;
    m_wordLabel->setText(cards[0].word);
    m_translationLabel->setText("");

    m_showAnswerBtn->show();
    m_showAnswerBtn->setEnabled(true);
    m_correctBtn->hide();
    m_wrongBtn->hide();
}

void MainWindow::showAnswer()
{
    QList<Card> cards = m_system.getCardsForReview();
    if (cards.isEmpty()) return;

    m_translationLabel->setText(cards[0].translation);

    m_showAnswerBtn->hide();
    m_correctBtn->show();
    m_wrongBtn->show();
}

void MainWindow::markCorrect()
{
    m_system.processAnswer(m_currentCardIndex, true);
    loadNextCard();
}

void MainWindow::markWrong()
{
    m_system.processAnswer(m_currentCardIndex, false);
    loadNextCard();
}

void MainWindow::nextCard()
{
    loadNextCard();
}
