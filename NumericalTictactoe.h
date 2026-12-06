#pragma once
#include "BoardGame_Framework.h"
using namespace std;
/*
================Game Rules================

_player1 use odd numbers: 1 3 5 7 9

_player2 use even numbers: 2 4 6 8 10

_every number can be used once.

_the first player to get a line of numbers that add up to 15, wins.

_ range of numbers that can use is (1~~10)

================Game Rules================
*/

//================Numerical Board================
class Numerical_board : public bgf::Board<int>
{
    static constexpr char BLANK = 0;
    bool is_number_used(int number) const; // it checks if i used this number befor or not.
    bool check_win(int x, int y, int x1, int y1, int x2, int y2, int player_symbol) const;

public:
    Numerical_board();

    bool update_board(const bgf::Move<int> &move) override;
    bool undo_move(const bgf::Move<int> &move) override;
    bool is_win(const bgf::Player<int> &player) const override;
    bool is_draw(const bgf::Player<int> &player) const override;

    unique_ptr<bgf::Board<int>> clone() const override;
    vector<bgf::Move<int>> get_valid_moves(int symbol) const override;
};

// ==================== NumericalMinimaxPlayer ====================

// Note: the AI reads the actual (real) board through clone function, so it never forgets a played cell.
// In Memory that makes it unbeatable against a human.

class NumericalMinimaxPlayer : public bgf::Player<int>
{
    int opponent_symbol() const;
    int minimax(bgf::Board<int> &sim_board, int depth, bool is_maximizing) const;

public:
    NumericalMinimaxPlayer(string name, int symbol);

    optional<bgf::Move<int>> choose_move() override;
};

class NumericalConsoleUI : public bgf::ConsoleUI<int>
{
public:
    NumericalConsoleUI();

    array<std::shared_ptr<bgf::Player<int>>, 2> setup_players() override;
    std::optional<bgf::Move<int>> get_human_move(const bgf::Player<int> &player) override;
};
