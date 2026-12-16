#pragma once
#include "BoardGame_Framework.h"
#include <vector>
#include <array>
#include <algorithm>
#include <limits>

/*
 * Game Rules:
 *  1. Game starts with a 3x3 board with two players.
 *  2. Each player starts with one of the two letters (S or U).
 *  3. A point is given if one completes a SUS word in a 3 cells (horizontally, vertically, or diagonally).
 *  4. The game ends when the all 9 cells are full.
 *  5. Player with most points considered the winner.
 */

class SUSBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    int S_score = 0;
    int U_score = 0;
    // score the done S-U-S sequence to prevent GE from adding points twice.
    std::vector<std::vector<std::pair<int, int>>> sus_Seq;

    void checkLine(const std::vector<std::pair<int, int>>& line, char symbol);
public:
    SUSBoard();

    bool update_board(const bgf::Move<char> &move) override;
    bool is_win(const bgf::Player<char> &player) const override;
    bool is_lose(const bgf::Player<char> &player) const override;
    bool is_draw(const bgf::Player<char> &player) const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    int get_S_score() const;
    int get_U_score() const;
};

class SUSMiniMaxPlayer : public bgf::Player<char> {
private:
    char AIsymbol;
    char OppSymbol;

    // The branch evaluation.
    int evaluate(const SUSBoard& board) const;

    // Minimax algorithm backtracking function.
    int minimax(SUSBoard board, int depth, bool isMaximizing);
public:
    SUSMiniMaxPlayer(const std::string& name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};

class SUSConsoleUI : public bgf::ConsoleUI<char> {
public:
    SUSConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char> &player) override;

};