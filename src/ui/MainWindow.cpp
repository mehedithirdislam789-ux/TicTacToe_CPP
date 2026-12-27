#include "ui/MainWindow.h"

#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QComboBox>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QFrame>
#include <QTimer>
#include <QStyle>
#include <QString>
#include <QSizePolicy>

#include <algorithm>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setWindowTitle("Tic Tac Toe");

    resize(
        Config::WindowWidth,
        Config::WindowHeight
    );

    setMinimumSize(800, 600);

    computerTimer_ = new QTimer(this);

    computerTimer_->setSingleShot(true);

    connect(
        computerTimer_,
        &QTimer::timeout,
        this,
        &MainWindow::computerMove
    );

    setupInterface();

    restartRound();
    updateScores();
}

void MainWindow::setupInterface()
{
    auto* central = new QWidget(this);

    setCentralWidget(central);

    auto* root = new QVBoxLayout(central);

    root->setContentsMargins(28, 24, 28, 20);
    root->setSpacing(20);

    auto* header = new QHBoxLayout();

    auto* heading = new QVBoxLayout();

    auto* title = new QLabel("TIC TAC TOE");

    title->setObjectName("appTitle");

    auto* subtitle = new QLabel(
        "Classic strategy. Refined experience."
    );

    subtitle->setObjectName("subtitle");

    heading->addWidget(title);
    heading->addWidget(subtitle);

    header->addLayout(heading);
    header->addStretch();

    auto* edition = new QLabel("DESKTOP EDITION");

    edition->setObjectName("edition");

    header->addWidget(edition);

    root->addLayout(header);

    auto* content = new QHBoxLayout();

    content->setSpacing(22);

    // Left panel: game board.

    auto* gamePanel = new QFrame();

    gamePanel->setObjectName("panel");

    auto* gameLayout = new QVBoxLayout(gamePanel);

    gameLayout->setContentsMargins(22, 22, 22, 22);
    gameLayout->setSpacing(18);

    statusLabel_ = new QLabel();

    statusLabel_->setObjectName("statusLabel");

    statusLabel_->setAlignment(Qt::AlignCenter);

    gameLayout->addWidget(statusLabel_);

    auto* boardWidget = new QWidget();

    auto* grid = new QGridLayout(boardWidget);

    grid->setContentsMargins(0, 0, 0, 0);
    grid->setSpacing(12);

    for (int i = 0; i < Config::CellCount; ++i)
    {
        auto* cell = new QPushButton();

        cell->setObjectName("gameCell");

        cell->setMinimumSize(88, 88);

        cell->setSizePolicy(
            QSizePolicy::Expanding,
            QSizePolicy::Expanding
        );

        cell->setCursor(Qt::PointingHandCursor);

        cell->setAccessibleName(
            QString("Row %1, Column %2")
                .arg(i / 3 + 1)
                .arg(i % 3 + 1)
        );

        cells_[i] = cell;

        grid->addWidget(cell, i / 3, i % 3);

        connect(
            cell,
            &QPushButton::clicked,
            this,
            [this, i]()
            {
                handleCellClick(i);
            }
        );
    }

    for (int i = 0; i < 3; ++i)
    {
        grid->setRowStretch(i, 1);
        grid->setColumnStretch(i, 1);
    }

    gameLayout->addWidget(boardWidget, 1);

    auto* hint = new QLabel(
        "Complete a row, column or diagonal to win."
    );

    hint->setObjectName("subtitle");
    hint->setAlignment(Qt::AlignCenter);

    gameLayout->addWidget(hint);

    content->addWidget(gamePanel, 3);

    // Right panel: controls and scores.

    auto* controlPanel = new QFrame();

    controlPanel->setObjectName("panel");
    controlPanel->setMinimumWidth(260);
    controlPanel->setMaximumWidth(320);

    auto* controls = new QVBoxLayout(controlPanel);

    controls->setContentsMargins(20, 20, 20, 20);
    controls->setSpacing(12);

    auto* settingsTitle = new QLabel("GAME SETTINGS");

    settingsTitle->setObjectName("sectionTitle");

    controls->addWidget(settingsTitle);

    controls->addWidget(new QLabel("Game mode"));

    modeBox_ = new QComboBox();

    modeBox_->addItem("Player vs Player");
    modeBox_->addItem("Player vs Computer");

    controls->addWidget(modeBox_);

    controls->addWidget(new QLabel("AI difficulty"));

    difficultyBox_ = new QComboBox();

    difficultyBox_->addItem("Easy");
    difficultyBox_->addItem("Medium");
    difficultyBox_->addItem("Hard");

    difficultyBox_->setCurrentIndex(1);
    difficultyBox_->setEnabled(false);

    controls->addWidget(difficultyBox_);

    controls->addSpacing(12);

    auto* scoreTitle = new QLabel("MATCH STATISTICS");

    scoreTitle->setObjectName("sectionTitle");

    controls->addWidget(scoreTitle);

    auto createScoreRow =
        [controls](const QString& name) -> QLabel*
        {
            auto* row = new QHBoxLayout();

            auto* label = new QLabel(name);

            auto* value = new QLabel("0");

            value->setObjectName("scoreValue");

            row->addWidget(label);
            row->addStretch();
            row->addWidget(value);

            controls->addLayout(row);

            return value;
        };

    xScoreLabel_ = createScoreRow("Player X");
    oScoreLabel_ = createScoreRow("Player O");
    drawScoreLabel_ = createScoreRow("Draws");
    totalLabel_ = createScoreRow("Total rounds");

    controls->addStretch();

    auto* restartButton =
        new QPushButton("Restart Round");

    auto* newMatchButton =
        new QPushButton("New Match");

    auto* exitButton =
        new QPushButton("Exit Game");

    newMatchButton->setObjectName("primaryButton");

    restartButton->setCursor(Qt::PointingHandCursor);
    newMatchButton->setCursor(Qt::PointingHandCursor);
    exitButton->setCursor(Qt::PointingHandCursor);

    controls->addWidget(restartButton);
    controls->addWidget(newMatchButton);
    controls->addWidget(exitButton);

    content->addWidget(controlPanel, 2);

    root->addLayout(content, 1);

    auto* footer = new QLabel(
        "TIC TAC TOE  /  VERSION 1.0"
    );

    footer->setObjectName("footer");

    footer->setAlignment(Qt::AlignCenter);

    root->addWidget(footer);

    connect(
        restartButton,
        &QPushButton::clicked,
        this,
        &MainWindow::restartRound
    );

    connect(
        newMatchButton,
        &QPushButton::clicked,
        this,
        &MainWindow::newMatch
    );

    connect(
        exitButton,
        &QPushButton::clicked,
        this,
        [this]()
        {
            close();
        }
    );

    connect(
        modeBox_,
        &QComboBox::currentIndexChanged,
        this,
        &MainWindow::modeChanged
    );

    connect(
        difficultyBox_,
        &QComboBox::currentIndexChanged,
        this,
        &MainWindow::difficultyChanged
    );
}

void MainWindow::handleCellClick(int index)
{
    if (engine_.isFinished())
    {
        return;
    }

    if (mode_ == GameMode::PlayerVsComputer &&
        engine_.currentPlayer() == Player::O)
    {
        return;
    }

    processMove(index);
}

void MainWindow::processMove(int index)
{
    if (!engine_.makeMove(index))
    {
        return;
    }

    if (engine_.isFinished())
    {
        finishRound();
    }

    refreshBoard();
    updateStatus();

    if (!engine_.isFinished())
    {
        scheduleComputerMove();
    }
}

void MainWindow::scheduleComputerMove()
{
    if (mode_ == GameMode::PlayerVsComputer &&
        engine_.currentPlayer() == Player::O &&
        !engine_.isFinished())
    {
        computerTimer_->start(
            Config::ComputerDelay
        );
    }
}

void MainWindow::computerMove()
{
    if (mode_ != GameMode::PlayerVsComputer ||
        engine_.currentPlayer() != Player::O ||
        engine_.isFinished())
    {
        return;
    }

    const int move = computer_.chooseMove(
        engine_.board(),
        difficulty_
    );

    if (move >= 0)
    {
        processMove(move);
    }
}

void MainWindow::finishRound()
{
    computerTimer_->stop();

    if (!roundRecorded_)
    {
        scores_.recordResult(engine_.result());

        roundRecorded_ = true;

        updateScores();
    }
}

void MainWindow::refreshBoard()
{
    const Board& board = engine_.board();

    const auto winning = engine_.winningCells();

    const bool computerTurn =
        mode_ == GameMode::PlayerVsComputer &&
        engine_.currentPlayer() == Player::O;

    for (int i = 0; i < Config::CellCount; ++i)
    {
        QPushButton* cell = cells_[i];

        QString mark;

        if (board[i] == Player::X)
        {
            mark = "X";
        }
        else if (board[i] == Player::O)
        {
            mark = "O";
        }

        const bool winner =
            std::find(
                winning.begin(),
                winning.end(),
                i
            ) != winning.end();

        cell->setText(mark);

        cell->setProperty("mark", mark);
        cell->setProperty("winning", winner);

        cell->setEnabled(
            board[i] == Player::None &&
            !engine_.isFinished() &&
            !computerTurn
        );

        cell->style()->unpolish(cell);
        cell->style()->polish(cell);

        cell->update();
    }
}

void MainWindow::updateScores()
{
    xScoreLabel_->setText(
        QString::number(scores_.xWins())
    );

    oScoreLabel_->setText(
        QString::number(scores_.oWins())
    );

    drawScoreLabel_->setText(
        QString::number(scores_.draws())
    );

    totalLabel_->setText(
        QString::number(scores_.totalGames())
    );
}

void MainWindow::updateStatus()
{
    switch (engine_.result())
    {
        case GameResult::XWins:
            statusLabel_->setText(
                mode_ == GameMode::PlayerVsComputer
                    ? "You win!"
                    : "Player X wins!"
            );
            return;

        case GameResult::OWins:
            statusLabel_->setText(
                mode_ == GameMode::PlayerVsComputer
                    ? "Computer wins!"
                    : "Player O wins!"
            );
            return;

        case GameResult::Draw:
            statusLabel_->setText("Round drawn");
            return;

        case GameResult::InProgress:
            break;
    }

    if (mode_ == GameMode::PlayerVsComputer)
    {
        statusLabel_->setText(
            engine_.currentPlayer() == Player::X
                ? "Your turn - X"
                : "Computer is thinking..."
        );
    }
    else
    {
        statusLabel_->setText(
            engine_.currentPlayer() == Player::X
                ? "Player X's turn"
                : "Player O's turn"
        );
    }
}

void MainWindow::restartRound()
{
    computerTimer_->stop();

    engine_.reset();

    roundRecorded_ = false;

    refreshBoard();
    updateStatus();
}

void MainWindow::newMatch()
{
    scores_.reset();

    restartRound();
    updateScores();
}

void MainWindow::modeChanged(int index)
{
    mode_ = index == 0
        ? GameMode::PlayerVsPlayer
        : GameMode::PlayerVsComputer;

    difficultyBox_->setEnabled(
        mode_ == GameMode::PlayerVsComputer
    );

    newMatch();
}

void MainWindow::difficultyChanged(int index)
{
    switch (index)
    {
        case 0:
            difficulty_ = Difficulty::Easy;
            break;

        case 1:
            difficulty_ = Difficulty::Medium;
            break;

        case 2:
            difficulty_ = Difficulty::Hard;
            break;

        default:
            difficulty_ = Difficulty::Medium;
            break;
    }

    newMatch();
}