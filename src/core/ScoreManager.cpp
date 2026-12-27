#include "core/ScoreManager.h"

void ScoreManager::recordResult(GameResult result)
{
    switch (result)
    {
        case GameResult::XWins:
            ++xWins_;
            break;

        case GameResult::OWins:
            ++oWins_;
            break;

        case GameResult::Draw:
            ++draws_;
            break;

        case GameResult::InProgress:
            break;
    }
}

void ScoreManager::reset()
{
    xWins_ = 0;
    oWins_ = 0;
    draws_ = 0;
}

int ScoreManager::xWins() const
{
    return xWins_;
}

int ScoreManager::oWins() const
{
    return oWins_;
}

int ScoreManager::draws() const
{
    return draws_;
}

int ScoreManager::totalGames() const
{
    return xWins_ + oWins_ + draws_;
}