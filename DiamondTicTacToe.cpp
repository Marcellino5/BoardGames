#include "DiamondTicTacToe.h"
#include <algorithm>
#include <iostream>
#include <limits>

// ==================== DiamondBoard ====================

DiamondBoard::DiamondBoard() : bgf::Board<char>(7, 7, BLANK)
{
    for (int i = 0; i < rows; ++i)
    {
        for (int j = 0; j < columns; ++j)
        {
            if (i + j < 3 || i + j > 9 ||
                j - i > 3 || i - j > 3)
            {
                board[i][j] = INVALID;
            }
            /*
            ====================
            if blank = '*'
            ###*###
            ##***##
            #*****#
            *******
            #*****#
            ##***##
            ###*###
            ====================
            */
        }
    }
}

bool DiamondBoard::update_board(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK)
    {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}
bool DiamondBoard::undo_move(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK)
    {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool DiamondBoard::Check(int x, int y, int dx, int dy, int l, char symbol) const
{
    for (int i = 0; i < l; ++i)
    {
        int newx = x + i * dx;
        int newy = y + i * dy;
        if (!in_bounds(newx, newy))
        {
            return false;
        }
        if (board[newx][newy] != symbol)
        {
            return false;
        }
    }
    return true;
}

bool DiamondBoard::is_win(const bgf::Player<char> &player) const
{
    char symbol = player.get_symbol();
    bool three[4] = {false};
    bool four[4] = {false};
    /*
    0----->Horizontal
    1----->Vertical
    2----->Main-Diagonal
    3----->second-Diagonal
    */
    int dx[] = {0, 1, 1, 1};
    int dy[] = {1, 0, 1, -1};
    /*
    dx  dy  Direction
    0   1   Horizontal
    1   0   Vertical
    1   1   Main-Diagonal
    1   -1  second-Diagonal
    */

    for (int i = 0; i < rows; ++i)
    {
        for (int j = 0; j < columns; ++j)
        {
            if (board[i][j] != symbol)
            {
                continue;
            }
            for (int d = 0; d < 4; ++d)
            {
                if (Check(i, j, dx[d], dy[d], 3, symbol))
                {
                    three[d] = true;
                }
                if (Check(i, j, dx[d], dy[d], 4, symbol))
                {
                    four[d] = true;
                }
            }
        }
    }
    for (int d1 = 0; d1 < 4; ++d1)
    {
        if (!three[d1])
        {
            continue;
        }
        for (int d2 = 0; d2 < 4; ++d2)
        {
            if (four[d2] && d2 != d1)
            {
                return true;
            }
        }
    }
    return false;
}

bool DiamondBoard::is_draw(const bgf::Player<char> &player) const
{
    return n_moves == 25 && !is_win(player);
}
std::unique_ptr<bgf::Board<char>> DiamondBoard::clone() const
{
    return std::make_unique<DiamondBoard>(*this);
}

std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;
    moves.reserve(25 - n_moves);

    for (int i = 0; i < rows; ++i)
    {
        for (int j = 0; j < columns; ++j)
        {
            if (board[i][j] == BLANK)
            {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// ==================== DiamondMinimaxPlayer ====================

DiamondMinimaxPlayer::DiamondMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI)
{
}

char DiamondMinimaxPlayer::opponent_symbol() const
{
    return (this->symbol == 'X') ? 'O' : 'X';
}

int DiamondMinimaxPlayer::minimax(bgf::Board<char> &sim_board, int depth, bool is_maximizing) const
{
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe))
    {
        return 100 - depth;
    }
    if (sim_board.is_win(opp_probe))
    {
        return depth - 100;
    }
    if (sim_board.is_draw(self_probe))
    {
        return 0;
    }

    auto evaluate = [&]()
    {
        int score = 0;

        int directions[4][2] = {
            {0, 1}, // Horizontal: left to right
            {1, 0}, // Vertical: top to bottom
            {1, 1}, // Diagonal: top-left to bottom-right
            {1, -1} // Diagonal: top-right to bottom-left
        };

        // Track whether each player has an uncontested 3-line or 4-line in each direction.
        bool ai_three[4] = {false};
        bool ai_four[4] = {false};
        bool opp_three[4] = {false};
        bool opp_four[4] = {false};

        // Visit every cell as a possible starting point
        for (int i = 0; i < sim_board.get_rows(); ++i)
        {
            for (int j = 0; j < sim_board.get_columns(); ++j)
            {

                for (int d = 0; d < 4; ++d)
                {

                    int dx = directions[d][0];
                    int dy = directions[d][1];
                    int ai_count = 0;
                    int opp_count = 0;

                    bool valid_cell = true;

                    for (int k = 0; k < 3; ++k)
                    {
                        int x = i + k * dx;
                        int y = j + k * dy;

                        if (!sim_board.in_bounds(x, y))
                        {
                            valid_cell = false;
                            break;
                        }

                        char cell = sim_board.get_cell(x, y);
                        if (cell == '#')
                        {
                            valid_cell = false;
                            break;
                        }
                        if (cell == this->symbol)
                        {
                            ++ai_count;
                        }
                        else if (cell == opponent_symbol())
                        {
                            ++opp_count;
                        }
                    }

                    if (valid_cell)
                    {
                        if (ai_count > 0 && opp_count == 0)
                        {
                            score += (ai_count == 1) ? 2 : 12;
                        }

                        else if (opp_count > 0 && ai_count == 0)
                        {
                            score -= (opp_count == 1) ? 2 : 12;
                        }
                    }
                    ai_count = 0;
                    opp_count = 0;

                    valid_cell = true;

                    for (int k = 0; k < 4; ++k)
                    {
                        int x = i + k * dx;
                        int y = j + k * dy;

                        if (!sim_board.in_bounds(x, y))
                        {
                            valid_cell = false;
                            break;
                        }

                        char cell = sim_board.get_cell(x, y);
                        if (cell == '#')
                        {
                            valid_cell = false;
                            break;
                        }
                        if (cell == this->symbol)
                        {
                            ++ai_count;
                        }
                        else if (cell == opponent_symbol())
                        {
                            ++opp_count;
                        }
                    }

                    if (valid_cell)
                    {
                        if (ai_count > 0 && opp_count == 0)
                        {
                            score += (ai_count == 1) ? 2 : 12;
                        }

                        else if (opp_count > 0 && ai_count == 0)
                        {
                            score -= (opp_count == 1) ? 2 : 12;
                        }
                    }
                }
            }
        }
        return score;
    };

    if (depth >= 3)
    {
        return evaluate();
    }

    if (is_maximizing)
    {
        int best_score = std::numeric_limits<int>::min();
        for (const auto &move : sim_board.get_valid_moves(this->symbol))
        {
            sim_board.update_board(move);
            best_score = std::max(best_score, minimax(sim_board, depth + 1, false));
            sim_board.undo_move(move);
        }
        return best_score;
    }
    else
    {
        int best_score = std::numeric_limits<int>::max();
        for (const auto &move : sim_board.get_valid_moves(opponent_symbol()))
        {
            sim_board.update_board(move);
            best_score = std::min(best_score, minimax(sim_board, depth + 1, true));
            sim_board.undo_move(move);
        }
        return best_score;
    }
}

std::optional<bgf::Move<char>> DiamondMinimaxPlayer::choose_move()
{
    const bgf::Board<char> *board = this->get_board_ptr();
    if (!board)
        return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board)
        return std::nullopt;

    std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty())
        return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto &move : candidates)
    {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 0, false);
        sim_board->undo_move(move);

        if (score > best_score)
        {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

// ==================== DiamondConsolUI ====================

DiamondConsoleUI::DiamondConsoleUI()
    : bgf::ConsoleUI<char>(7)
{
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players()
{
    auto create_player = [this](const std::string &label, char symbol) -> std::shared_ptr<bgf::Player<char>>
    {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type)
        {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<DiamondMinimaxPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')};
}

std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char> &player)
{
    int x, y;
    std::cout << "\n"
              << player.get_name() << " (" << player.get_symbol()
              << "), enter x and y (0 to 6): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 6 || y < 0 || y > 6 || std::abs(x - 3) + std::abs(y - 3) > 3)
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 6: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}