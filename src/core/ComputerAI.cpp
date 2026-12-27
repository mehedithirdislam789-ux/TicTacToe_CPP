#include "core/ComputerAI.h"
#include "core/GameEngine.h"

#include <algorithm>
#include <limits>

ComputerAI::ComputerAI()
    : randomEngine_(std::random_device{}())
{
}

int ComputerAI::chooseMove(
    const Board& board,
    Difficulty difficulty
)
{
    if (GameEngine::evaluate(board) !=
        GameResult::InProgress)
    {
        return -1;
    }

    switch (difficulty)
    {
        case Difficulty::Easy:
            return randomMove(board);

        case Difficulty::Medium:
            return strategicMove(board);

        case Difficulty::Hard:
            return optimalMove(board);
    }

    return -1;
}

int ComputerAI::randomMove(const Board& board)
{
    const auto moves =
        GameEngine::availableMoves(board);

    if (moves.empty())
    {
        return -1;
    }

    std::uniform_int_distribution<int> distribution(
        0,
        static_cast<int>(moves.size()) - 1
    );

    return moves[distribution(randomEngine_)];
}

int ComputerAI::findWinningMove(
    const Board& board,
    Player player
) const
{
    const auto moves =
        GameEngine::availableMoves(board);

    for (const int move : moves)
    {
        Board copy = board;

        copy[move] = player;

        const GameResult result =
            GameEngine::evaluate(copy);

        if ((player == Player::X &&
             result == GameResult::XWins) ||
            (player == Player::O &&
             result == GameResult::OWins))
        {
            return move;
        }
    }

    return -1;
}

int ComputerAI::strategicMove(const Board& board)
{
    const int winningMove =
        findWinningMove(board, Player::O);

    if (winningMove != -1)
    {
        return winningMove;
    }

    const int blockingMove =
        findWinningMove(board, Player::X);

    if (blockingMove != -1)
    {
        return blockingMove;
    }

    if (board[4] == Player::None)
    {
        return 4;
    }

    return randomMove(board);
}

int ComputerAI::optimalMove(const Board& board)
{
    Board workingBoard = board;

    int bestScore =
        std::numeric_limits<int>::min();

    int bestMove = -1;

    for (const int move :
         GameEngine::availableMoves(board))
    {
        workingBoard[move] = Player::O;

        const int score =
            minimax(workingBoard, 0, false);

        workingBoard[move] = Player::None;

        if (score > bestScore)
        {
            bestScore = score;
            bestMove = move;
        }
    }

    return bestMove;
}

int ComputerAI::minimax(
    Board& board,
    int depth,
    bool maximizing
) const
{
    const GameResult result =
        GameEngine::evaluate(board);

    if (result == GameResult::OWins)
    {
        return 10 - depth;
    }

    if (result == GameResult::XWins)
    {
        return depth - 10;
    }

    if (result == GameResult::Draw)
    {
        return 0;
    }

    if (maximizing)
    {
        int bestScore =
            std::numeric_limits<int>::min();

        for (const int move :
             GameEngine::availableMoves(board))
        {
            board[move] = Player::O;

            bestScore = std::max(
                bestScore,
                minimax(board, depth + 1, false)
            );

            board[move] = Player::None;
        }

        return bestScore;
    }

    int bestScore =
        std::numeric_limits<int>::max();

    for (const int move :
         GameEngine::availableMoves(board))
    {
        board[move] = Player::X;

        bestScore = std::min(
            bestScore,
            minimax(board, depth + 1, true)
        );

        board[move] = Player::None;
    }

    return bestScore;
}