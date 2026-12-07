#include <NumericalTictactoe.h>
using namespace std;

//================Numerical_Board_class================
Numerical_board::Numerical_board() : bgf::Board<int>(3, 3, BLANK) {}

bool Numerical_board::is_number_used(int number) const
{
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (board[i][j] == number)
            {
                return true;
            }
        }
    }
    return false;
}

/*
===========Rule of Update_board===========
1.is the move inside the coordinates.
2.is the cell are empty.
3.is the number used or not.
4.is it allowed to the player or not.
===========Rule of Update_board===========
*/

bool Numerical_board::update_board(const bgf::Move<int> &move)
{
    int x = move.get_x();
    int y = move.get_y();
    int number = move.get_symbol();
    if (!in_bounds(x, y) || board[x][y] != BLANK)
    {
        return false;
    }
    if (number < 1 || number > 10)
    {
        return false;
    }
    if (is_number_used(number))
    {
        return false;
    }
    bool is_odd_turn = (n_moves % 2 == 0);
    if (is_odd_turn && number % 2 == 0)
    {
        return false;
    }
    if (!is_odd_turn && number % 2 != 0)
    {
        return false;
    }
    board[x][y] = number;
    ++n_moves;

    return true;
}

bool Numerical_board::undo_move(const bgf::Move<int> &move)
{
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK)
    {
        return false;
    }
    if (n_moves <= 0)
    {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}
/*
==========when the player win?==========
1.there is 3 numbers in one line
2.the sum of this 3 numbers equal 15
3.the 3 numbers from the same category(odd or even)
==========when the player win?==========
*/
/*old is_win version:*/
bool Numerical_board::is_win(const bgf::Player<int> &player) const
{
    int target = 15;
    int player_symbol = player.get_symbol();

    // each Row
    for (int i = 0; i < 3; ++i)
    {
        if (board[i][0] != BLANK && board[i][1] != BLANK && board[i][2] != BLANK)
        {
            int sum = board[i][0] + board[i][1] + board[i][2];
            bool all_odd = board[i][0] % 2 != 0 && board[i][1] % 2 != 0 && board[i][2] % 2 != 0;

            bool all_even = board[i][0] % 2 == 0 && board[i][1] % 2 == 0 && board[i][2] % 2 == 0;

            if (sum == target && ((player_symbol == 1 && all_odd) || (player_symbol == 2 && all_even)))
            {
                return true;
            }
        }
    }

    // each Column
    for (int j = 0; j < 3; ++j)
    {
        if (board[0][j] != BLANK && board[1][j] != BLANK && board[2][j] != BLANK)
        {
            int sum = board[0][j] + board[1][j] + board[2][j];
            bool all_odd = board[0][j] % 2 != 0 && board[1][j] % 2 != 0 && board[2][j] % 2 != 0;

            bool all_even = board[0][j] % 2 == 0 && board[1][j] % 2 == 0 && board[2][j] % 2 == 0;

            if (sum == target && ((player_symbol == 1 && all_odd) || (player_symbol == 2 && all_even)))
            {
                return true;
            }
        }
    }

    // main diagonal
    if (board[0][0] != BLANK && board[1][1] != BLANK && board[2][2] != BLANK)
    {
        int sum = board[0][0] + board[1][1] + board[2][2];
        bool all_odd = board[0][0] % 2 != 0 && board[1][1] % 2 != 0 && board[2][2] % 2 != 0;
        bool all_even = board[0][0] % 2 == 0 && board[1][1] % 2 == 0 && board[2][2] % 2 == 0;
        if (sum == target && ((player_symbol == 1 && all_odd) || (player_symbol == 2 && all_even)))
        {
            return true;
        }
    }

    // secondary diagonal
    if (board[0][2] != BLANK && board[1][1] != BLANK && board[2][0] != BLANK)
    {
        int sum = board[0][2] + board[1][1] + board[2][0];
        bool all_odd = board[0][2] % 2 != 0 && board[1][1] % 2 != 0 && board[2][0] % 2 != 0;
        bool all_even = board[0][2] % 2 == 0 && board[1][1] % 2 == 0 && board[2][0] % 2 == 0;
        if (sum == target && ((player_symbol == 1 && all_odd) || (player_symbol == 2 && all_even)))
        {
            return true;
        }
    }

    return false;
}

// bool Numerical_board::check_win(int x, int y, int x1, int y1, int x2, int y2, int player_symbol) const
// {
//     int first = board[x][y];
//     int second = board[x1][y1];
//     int third = board[x2][y2];

//     if (first == BLANK || second == BLANK || third == BLANK)
//     {
//         return false;
//     }
//     if (first + second + third < 15)
//     {
//         return false;
//     }
//     if (player_symbol == 1)
//     {
//         return first % 2 != 0 || second % 2 != 0 || third % 2 != 0;
//     }
//     if (player_symbol == 2)
//     {
//         return first % 2 == 0 || second % 2 == 0 || third % 2 == 0;
//     }
//     return false;
// }

// bool Numerical_board::is_win(const bgf::Player<int> &player) const
// {
//     int player_symbol = player.get_symbol();

//     // each Row
//     for (int i = 0; i < 3; ++i)
//     {
//         if (check_win(i, 0, i, 1, i, 2, player_symbol))
//         {
//             return true;
//         }
//     }

//     // each Column
//     for (int j = 0; j < 3; ++j)
//     {
//         if (check_win(0, j, 1, j, 2, j, player_symbol))
//         {
//             return true;
//         }
//     }

//     // main diagonal
//     if (check_win(0, 0, 1, 1, 2, 2, player_symbol))
//     {
//         return true;
//     }

//     // secondary diagonal
//     if (check_win(0, 2, 1, 1, 2, 0, player_symbol))
//     {
//         return true;
//     }

//     return false;
// }

//=============is draw=============
bool Numerical_board::is_draw(const bgf::Player<int> &player) const
{
    return n_moves == 9 && !is_win(player);
}

//=========clone the board=========
unique_ptr<bgf::Board<int>> Numerical_board::clone() const
{
    return std::make_unique<Numerical_board>(*this);
}

//======is move is valid==========
vector<bgf::Move<int>> Numerical_board::get_valid_moves(int symbol) const
{
    vector<bgf::Move<int>> moves;
    for (int i = 0; i < rows; ++i)
    {
        for (int j = 0; j < columns; ++j)
        {
            if (board[i][j] != BLANK)
            {
                continue;
            }
            for (int number = 1; number <= 10; ++number)
            {
                if (is_number_used(number))
                {
                    continue;
                }
                if (symbol == 1 && number % 2 == 0)
                {
                    continue;
                }
                if (symbol == 2 && number % 2 != 0)
                {
                    continue;
                }
                moves.emplace_back(i, j, number);
            }
        }
    }
    return moves;
}

// ==================== NumericalMinimaxPlayer_class ====================
int NumericalMinimaxPlayer::opponent_symbol() const
{
    return (this->symbol == 1) ? 2 : 1;
}

int NumericalMinimaxPlayer::minimax(bgf::Board<int> &sim_board, int depth, bool is_maximizing) const
{
    bgf::Player<int> self_probe(this->get_name(), this->get_symbol(), bgf::PlayerType::AI);
    bgf::Player<int> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe))
        return 10 - depth;
    if (sim_board.is_win(opp_probe))
        return depth - 10;
    if (sim_board.is_draw(self_probe))
        return 0;

    if (is_maximizing)
    {
        int best_score = std::numeric_limits<int>::min();
        vector<bgf::Move<int>> moves = sim_board.get_valid_moves(this->symbol);
        for (const auto &move : moves)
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
        vector<bgf::Move<int>> moves = sim_board.get_valid_moves(opponent_symbol());
        for (const auto &move : moves)
        {
            sim_board.update_board(move);
            best_score = std::min(best_score, minimax(sim_board, depth + 1, true));
            sim_board.undo_move(move);
        }
        return best_score;
    }
}

NumericalMinimaxPlayer::NumericalMinimaxPlayer(string name, int symbol)
    : bgf::Player<int>(name, symbol, bgf::PlayerType::AI)
{
}

optional<bgf::Move<int>> NumericalMinimaxPlayer::choose_move()
{
    const bgf::Board<int> *board = this->get_board_ptr();
    if (!board)
        return std::nullopt;

    std::unique_ptr<bgf::Board<int>> sim_board = board->clone();
    if (!sim_board)
        return std::nullopt;

    std::vector<bgf::Move<int>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty())
        return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<int>> best_move = std::nullopt;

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

// ==================== MemoryXOConsoleUI ====================

NumericalConsoleUI::NumericalConsoleUI()
    : bgf::ConsoleUI<int>(3)
{
}

std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalConsoleUI::setup_players()
{
    auto create_player = [this](const std::string &label, int symbol) -> std::shared_ptr<bgf::Player<int>>
    {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type)
        {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<int>>(name, symbol);

        case bgf::PlayerType::AI:
            return std::make_shared<NumericalMinimaxPlayer>(name, symbol);

        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<int>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player 1", 1),
        create_player("Player 2", 2)};
}

std::optional<bgf::Move<int>> NumericalConsoleUI::get_human_move(const bgf::Player<int> &player)
{
    int x, y, number;
    std::cout << "\n"
              << player.get_name() << " (" << player.get_symbol()
              << "), enter x and y (0 to 2): ";

    while (!(std::cin >> x >> y >> number) || x < 0 || x > 2 || y < 0 || y > 2 || number < 1 || number > 10)
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<int>(x, y, number);
}
