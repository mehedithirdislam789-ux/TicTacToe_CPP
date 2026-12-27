#pragma once

#include "config/Constants.h"

class ScoreManager
{
public:
    void recordResult(GameResult result);

    void reset();

    int xWins() const;
    int oWins() const;
    int draws() const;
    int totalGames() const;

private:
    int xWins_ = 0;
    int oWins_ = 0;
    int draws_ = 0;
};