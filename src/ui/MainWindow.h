#pragma once

#include <QMainWindow>

#include <array>

#include "core/GameEngine.h"
#include "core/ComputerAI.h"
#include "core/ScoreManager.h"

class QPushButton;
class QLabel;
class QComboBox;
class QTimer;

class MainWindow final : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void handleCellClick(int index);

    void computerMove();

    void restartRound();

    void newMatch();

    void modeChanged(int index);

    void difficultyChanged(int index);

private:
    void setupInterface();

    void refreshBoard();

    void updateScores();

    void updateStatus();

    void processMove(int index);

    void scheduleComputerMove();

    void finishRound();

    GameEngine engine_;
    ComputerAI computer_;
    ScoreManager scores_;

    GameMode mode_ = GameMode::PlayerVsPlayer;

    Difficulty difficulty_ = Difficulty::Medium;

    bool roundRecorded_ = false;

    std::array<QPushButton*, Config::CellCount>
        cells_{};

    QLabel* statusLabel_ = nullptr;
    QLabel* xScoreLabel_ = nullptr;
    QLabel* oScoreLabel_ = nullptr;
    QLabel* drawScoreLabel_ = nullptr;
    QLabel* totalLabel_ = nullptr;

    QComboBox* modeBox_ = nullptr;
    QComboBox* difficultyBox_ = nullptr;

    QTimer* computerTimer_ = nullptr;
};