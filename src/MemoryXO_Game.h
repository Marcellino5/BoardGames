#pragma once
#include "BoardGame_Framework.h"

//Game Rules:
// When a player places a mark, it is immediately hidden from view. Players must remember the
// positions of all marks to plan their strategy.

// ==================== MemoryXOBoard ====================

//there are 2 boards: the actual board which is not visible for the player
// and the display board which the player sees that contain no actual moves but only a # symbol in the places that was played

class MemoryXOBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';

public:
    MemoryXOBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    //get display matrix displays the moves played as # which makes the game easier for the user and less likely to make illegal moves
    std::vector<std::vector<char>> get_display_matrix() const override;
};

// ==================== MemoryXOMinimaxPlayer ====================

// Note: the AI reads the actual (real) board through clone function, so it never forgets a played cell.
// In Memory that makes it unbeatable against a human.

class MemoryXOMinimaxPlayer : public bgf::Player<char> {
private:
    char opponent_symbol() const;
    int minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const;

public:
    MemoryXOMinimaxPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};

class MemoryXOConsoleUI : public bgf::ConsoleUI<char> {
public:
    MemoryXOConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};