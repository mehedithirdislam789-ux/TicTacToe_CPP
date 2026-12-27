#pragma once

#include "config/Constants.h"

#include <random>

class ComputerAI
{
public:
    ComputerAI();

    int chooseMove(
        const Board& board,
        Difficulty difficulty
    );

private:
    int randomMove(const Board& board);

    int strategicMove(const Board& board);

    int optimalMove(const Board& board);

    int findWinningMove(
        const Board& board,
        Player player
    ) const;

    int minimax(
        Board& board,
        int depth,
        bool maximizing
    ) const;

    std::mt19937 randomEngine_;
};