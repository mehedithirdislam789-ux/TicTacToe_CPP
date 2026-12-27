#include "core/GameEngine.h"

#include <algorithm>

GameEngine::GameEngine()
{
    reset();
}

void GameEngine::reset()
{
    board_.fill(Player::None);

    currentPlayer_ = Player::X;
    result_ = GameResult::InProgress;
}

bool GameEngine::isValidMove(int index) const
{
    return index >= 0 &&
           index < Config::CellCount &&
           board_[index] == Player::None &&
           !isFinished();
}

bool GameEngine::makeMove(int index)
{
    if (!isValidMove(index))
    {
        return false;
    }

    board_[index] = currentPlayer_;

    result_ = evaluate(board_);

    if (!isFinished())
    {
        currentPlayer_ =
            currentPlayer_ == Player::X
            ? Player::O
            : Player::X;
    }

    return true;
}

bool GameEngine::isFinished() const
{
    return result_ != GameResult::InProgress;
}

Player GameEngine::currentPlayer() const
{
    return currentPlayer_;
}

GameResult GameEngine::result() const
{
    return result_;
}

const Board& GameEngine::board() const
{
    return board_;
}

GameResult GameEngine::evaluate(const Board& board)
{
    for (const auto& line : Config::WinningLines)
    {
        const Player first = board[line[0]];

        if (first != Player::None &&
            first == board[line[1]] &&
            first == board[line[2]])
        {
            return first == Player::X
                ? GameResult::XWins
                : GameResult::OWins;
        }
    }

    const bool full = std::none_of(
        board.begin(),
        board.end(),
        [](Player player)
        {
            return player == Player::None;
        }
    );

    return full
        ? GameResult::Draw
        : GameResult::InProgress;
}

std::vector<int> GameEngine::availableMoves(
    const Board& board
)
{
    std::vector<int> moves;

    for (int i = 0; i < Config::CellCount; ++i)
    {
        if (board[i] == Player::None)
        {
            moves.push_back(i);
        }
    }

    return moves;
}

std::vector<int> GameEngine::winningCells() const
{
    if (result_ != GameResult::XWins &&
        result_ != GameResult::OWins)
    {
        return {};
    }

    for (const auto& line : Config::WinningLines)
    {
        const Player first = board_[line[0]];

        if (first != Player::None &&
            first == board_[line[1]] &&
            first == board_[line[2]])
        {
            return {
                line[0],
                line[1],
                line[2]
            };
        }
    }

    return {};
}