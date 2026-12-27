#pragma once

#include "config/Constants.h"

#include <vector>

class GameEngine
{
public:
    GameEngine();

    void reset();

    bool makeMove(int index);

    bool isValidMove(int index) const;
    bool isFinished() const;

    Player currentPlayer() const;
    GameResult result() const;

    const Board& board() const;

    std::vector<int> winningCells() const;

    static GameResult evaluate(const Board& board);

    static std::vector<int> availableMoves(
        const Board& board
    );

private:
    Board board_;

    Player currentPlayer_;
    GameResult result_;
};