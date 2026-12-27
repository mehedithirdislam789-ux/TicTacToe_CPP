#pragma once

#include <array>

namespace Config
{
    inline constexpr char AppName[] = "Tic Tac Toe";
    inline constexpr char AppVersion[] = "1.0.0";

    inline constexpr int BoardSize = 3;
    inline constexpr int CellCount = 9;

    inline constexpr int WindowWidth = 960;
    inline constexpr int WindowHeight = 720;

    inline constexpr int ComputerDelay = 350;

    inline constexpr std::array<
        std::array<int, 3>, 8
    > WinningLines{{
        {{0, 1, 2}},
        {{3, 4, 5}},
        {{6, 7, 8}},
        {{0, 3, 6}},
        {{1, 4, 7}},
        {{2, 5, 8}},
        {{0, 4, 8}},
        {{2, 4, 6}}
    }};
}

enum class Player
{
    None,
    X,
    O
};

enum class GameMode
{
    PlayerVsPlayer,
    PlayerVsComputer
};

enum class Difficulty
{
    Easy,
    Medium,
    Hard
};

enum class GameResult
{
    InProgress,
    XWins,
    OWins,
    Draw
};

using Board = std::array<Player, Config::CellCount>;