#include "mainwindow.hpp"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QPushButton>
#include <QDebug>
#include <QRandomGenerator>
#include <algorithm>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), m_waitingForNext(false), m_expectedWords(0), m_isLoading(false)
{
    setWindowTitle("Flashcards (Leitner)");
    resize(600, 500);

    QWidget* centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    m_wordLabel = new QLabel("Загрузка...", centralWidget);
    m_wordLabel->setAlignment(Qt::AlignCenter);
    QFont font = m_wordLabel->font();
    font.setPointSize(32);
    font.setBold(true);
    m_wordLabel->setFont(font);

    m_roundResultsLabel = new QLabel("", centralWidget);
    m_roundResultsLabel->setAlignment(Qt::AlignTop | Qt::AlignLeft);
    m_roundResultsLabel->setWordWrap(true);
    m_roundResultsLabel->hide();

    m_nextRoundBtn = new QPushButton("Перейти к следующему раунду", centralWidget);
    m_nextRoundBtn->setFixedHeight(50);
    m_nextRoundBtn->hide();

    m_nextCardBtn = new QPushButton("Дальше", centralWidget);
    m_nextCardBtn->setFixedHeight(50);
    m_nextCardBtn->hide();

    QVBoxLayout* mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->addWidget(m_wordLabel, 1);
    mainLayout->addWidget(m_roundResultsLabel, 2);

    QGridLayout* gridLayout = new QGridLayout();
    for (int i = 0; i < 4; ++i) {
        QPushButton* btn = new QPushButton("Вариант", centralWidget);
        btn->setFixedHeight(60);
        QFont btnFont = btn->font();
        btnFont.setPointSize(14);
        btn->setFont(btnFont);
        m_optionButtons.append(btn);
        gridLayout->addWidget(btn, i / 2, i % 2);
        connect(btn, &QPushButton::clicked, this, &MainWindow::checkAnswer);
    }
    mainLayout->addLayout(gridLayout);
    mainLayout->addWidget(m_nextCardBtn);
    mainLayout->addWidget(m_nextRoundBtn);

    connect(m_nextRoundBtn, &QPushButton::clicked, this, &MainWindow::startNewRound);
    connect(m_nextCardBtn, &QPushButton::clicked, this, &MainWindow::nextCard);

    m_socket = new QTcpSocket(this);
    connect(m_socket, &QTcpSocket::readyRead, this, &MainWindow::onSocketReadyRead);
    connect(m_socket, &QTcpSocket::connected, this, [this]() {
        requestNewWord(20);
    });
    m_socket->connectToHost("127.0.0.1", 12345);
}

MainWindow::~MainWindow() {}

void MainWindow::requestNewWord(int count)
{
    if (m_socket->state() == QAbstractSocket::ConnectedState) {
        m_expectedWords = count;
        m_isLoading = true;
        m_socket->write(QString("GET_WORD %1").arg(count).toUtf8());
    }
}

void MainWindow::onSocketReadyRead()
{
    while (m_socket->canReadLine()) {
        QString line = QString::fromUtf8(m_socket->readLine()).trimmed();
        if (!line.isEmpty()) {
            QStringList parts = line.split(":");
            if (parts.size() == 2) {
                QString word = parts[0];
                QString translation = parts[1];
                m_system.addCard(word, translation);
            }
            m_expectedWords--;
        }
    }

    if (m_expectedWords <= 0) {
        m_expectedWords = 0;
        m_isLoading = false;
        m_nextRoundBtn->setEnabled(true);
        m_nextRoundBtn->setText("Перейти к следующему раунду");

        if (m_wordLabel->text() == "Загрузка...") {
            startNewRound();
        }
    }
}

void MainWindow::startNewRound()
{
    if (m_isLoading) return;

    if (m_system.getCardCount() > 0) {
        m_system.removeCorrectCards();
    }

    m_system.resetRound();
    m_roundResultsLabel->hide();
    m_nextRoundBtn->hide();
    m_nextCardBtn->hide();

    m_wordLabel->show();
    for (auto btn : m_optionButtons) {
        btn->show();
        btn->setEnabled(true);
    }

    loadNextCard();
}

void MainWindow::loadNextCard()
{
    m_waitingForNext = false;
    m_nextCardBtn->hide();

    for (auto btn : m_optionButtons) {
        btn->show();
        btn->setEnabled(true);
        btn->setStyleSheet("");
    }

    QList<Card> cards = m_system.getCardsForReview();
    if (cards.isEmpty()) {
        showRoundResults();
        return;
    }

    Card current = cards.first();
    m_currentCorrectTranslation = current.translation;
    m_wordLabel->setText(current.word);

    QList<QString> options = getRandomOptions(current.translation);
    options.append(current.translation);

    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(options.begin(), options.end(), g);

    for (int i = 0; i < 4; ++i) {
        m_optionButtons[i]->setText(options[i]);
    }
}

QList<QString> MainWindow::getRandomOptions(const QString& correctTranslation)
{
    QList<QString> wrongOptions;
    QList<Card> allCards = m_system.getRoundResults();

    for (const Card& c : allCards) {
        if (c.translation != correctTranslation) {
            wrongOptions.append(c.translation);
        }
    }

    while(wrongOptions.size() < 3) {
        wrongOptions.append("Неверный вариант");
    }

    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(wrongOptions.begin(), wrongOptions.end(), g);

    return wrongOptions.mid(0, 3);
}

void MainWindow::checkAnswer()
{
    if (m_waitingForNext) return;

    QPushButton* btn = qobject_cast<QPushButton*>(sender());
    if (!btn) return;

    QString selectedAnswer = btn->text();
    bool isCorrect = (selectedAnswer == m_currentCorrectTranslation);

    if (isCorrect) {
        btn->setStyleSheet("background-color: #4CAF50; color: white;");
    } else {
        btn->setStyleSheet("background-color: #f44336; color: white;");
    }

    for (auto b : m_optionButtons) b->setEnabled(false);

    QString currentWord = m_wordLabel->text();
    int realIndex = m_system.getCardIndexByWord(currentWord);
    if (realIndex != -1) {
        m_system.processAnswer(realIndex, isCorrect);
    }

    m_waitingForNext = true;
    m_nextCardBtn->show();
}

void MainWindow::nextCard()
{
    loadNextCard();
}

void MainWindow::showRoundResults()
{
    m_wordLabel->hide();
    for (auto b : m_optionButtons) b->hide();
    m_nextCardBtn->hide();

    m_roundResultsLabel->show();
    m_nextRoundBtn->show();

    requestNewWord(20);

    m_nextRoundBtn->setText("Загрузка новых слов...");

    QString resultsHtml = "<html><body><h2>Результаты раунда:</h2><ul>";
    for (const Card& card : m_system.getRoundResults()) {
        if (card.lastAnswerCorrect) {
            resultsHtml += "<li style='color: green; font-size: 18px;'>" + card.word + " — " + card.translation + "</li>";
        } else {
            resultsHtml += "<li style='color: red; font-size: 18px;'>" + card.word + " — " + card.translation + "</li>";
        }
    }
    resultsHtml += "</ul></body></html>";

    m_roundResultsLabel->setText(resultsHtml);
}
