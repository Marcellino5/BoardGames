#pragma once
#include "BoardGame_Framework.h"
#include <vector>
#include <array>
#include <algorithm>
#include <limits>
#include <climits>
#include <iomanip>


class FourInARowBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';

public:
    FourInARowBoard();

    bool has_four_in_a_row(char symbol) const;
    bool update_board(const bgf::Move<char> &move) override;
    bool is_win(const bgf::Player<char> &player) const override;
    bool is_lose(const bgf::Player<char> &player) const override;
    bool is_draw(const bgf::Player<char> &player) const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

};

class FourInARowMiniMaxPlayer : public bgf::Player<char> {
private:
    char AISymbol;
    char oppSymbol;
    static constexpr int MAX_DEPTH = 5;

    int evaluate_window(char c1, char c2, char c3, char c4) const;
    int evaluate_board(const FourInARowBoard& board) const;
    int minimax(FourInARowBoard board, int depth, int alpha, int beta, bool isMaximizing);

public:
    FourInARowMiniMaxPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};

class FourInARowConsoleUI : public bgf::ConsoleUI<char> {
public:
    FourInARowConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char> &player) override;

    void display_board_matrix(const std::vector<std::vector<char>>& matrix) const override;
};