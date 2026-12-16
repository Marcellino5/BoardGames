#pragma once
#include "BoardGame_Framework.h"
using namespace std;
/*
    ==================== 4x4 Tic-Tac-Toe ====================

    Game Description:
    A two-player strategy game played on a 4x4 board using
    X and O symbols. Each player starts with four pieces.

    Game Objective:
    Move your pieces strategically to form three consecutive
    symbols horizontally, vertically, or diagonally.

    Game Rules:
    - Players take turns moving one piece at a time.
    - Pieces can move to adjacent empty cells only.
    - Horizontal and vertical moves are allowed.
    - Diagonal moves are not allowed.

    Winning Condition:
    The first player to form three consecutive symbols wins.

    =========================================================
*/

//================4x4 X-O board================
class _4x4XOBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';

public:
    _4x4XOBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};
// ==================== 4x4 X-O Minimax Player ====================
class _4x4XOMinimaxPlayer : public bgf::Player<char> {
private:
    char opponent_symbol() const;
    int minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const;

public:
    _4x4XOMinimaxPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};
// ==================== 4x4 X-O Console UI ====================
class _4x4XOConsoleUI : public bgf::ConsoleUI<char> {
public:
    _4x4XOConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};