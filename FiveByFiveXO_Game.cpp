#include "FiveByFiveXO_Game.h"

// ==================== 5x5XOBoard ====================

FiveByFiveXOBoard::FiveByFiveXOBoard()
    //5x5 empty board
    : bgf::Board<char>(5, 5, BLANK) {
}

bool FiveByFiveXOBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool FiveByFiveXOBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

int FiveByFiveXOBoard::countTriples(char symbol) const {
    int counter = 0;

    //horizontal and vertical
    for (int i=0;i<5;i++) {
        for (int j=0;j<3;j++) {
            if (board[i][j] == symbol && board[i][j+1] == symbol && board[i][j+2] == symbol) {
                //all possible horizontal matchings
                counter++;
                }
            if (board[j][i] == symbol && board[j+1][i] == symbol && board[j+2][i] == symbol) {
                //all possible vertical matchings
                counter++;
            }
        }
    }

    //diagonals
    for (int i=0;i<3;i++) {
        for (int j=0;j<3;j++) {
            if (board[i][j] == symbol && board[i+1][j+1] == symbol && board[i+2][j+2] == symbol) {
                counter++;
            }

            if (board[i][j+2] == symbol && board[i+1][j+1] == symbol && board[i+2][j] == symbol) {
                counter++;
            }
        }
    }
    return counter;
}

bool FiveByFiveXOBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves<24) return false;
    char s = player.get_symbol();
    char opponent = (player.get_symbol()=='X'? 'O': 'X');
    int score = countTriples(s);
    int oppScore = countTriples(opponent);
    return (score>oppScore);
}

bool FiveByFiveXOBoard::is_lose(const bgf::Player<char> &player) const {
    if (n_moves<24) return false;
    char s = player.get_symbol();
    char opponent = (player.get_symbol()=='X'? 'O': 'X');
    int score = countTriples(s);
    int oppScore = countTriples(opponent);
    return (oppScore>score);
}

bool FiveByFiveXOBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 24 && !is_win(player) && !is_lose(player);
}

std::unique_ptr<bgf::Board<char>> FiveByFiveXOBoard::clone() const {
    return std::make_unique<FiveByFiveXOBoard>(*this);
}


std::vector<bgf::Move<char>> FiveByFiveXOBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(25 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// ==================== 5x5XOMinimaxPlayer ====================

FiveByFiveXOMinimaxPlayer::FiveByFiveXOMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char FiveByFiveXOMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int FiveByFiveXOMinimaxPlayer::minimax(FiveByFiveXOBoard& sim_board, int depth, bool is_maximizing) const {


    if (sim_board.is_win(*this)) return 25 - depth;
    if (sim_board.is_lose(*this)) return depth - 25;
    if (sim_board.is_draw(*this)) return 0;

    //Depth limit
    //a full game is 24 moves deep which is too many to search which takes a lot of time
    //at depth 3 the game is not over yet so is_win can't decide
    //so we score the position by the current state of the game (the lead)
    if (depth == 3) {
        return sim_board.countTriples(this->symbol) - sim_board.countTriples(this->opponent_symbol());
    }

    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            best_score = std::max(best_score, minimax(sim_board, depth + 1, false));
            sim_board.undo_move(move);
        }
        return best_score;
    }
    else {
        int best_score = std::numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
            sim_board.update_board(move);
            best_score = std::min(best_score, minimax(sim_board, depth + 1, true));
            sim_board.undo_move(move);
        }
        return best_score;
    }
}

std::optional<bgf::Move<char>> FiveByFiveXOMinimaxPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    //The engine hands back a base Board pointer, but the AI needs the exact 5x5 board
    //because a function like countTriples lives in FiveByFiveXOBoard not in Board
    //so casting to be able to use that function
    FiveByFiveXOBoard* MYBoard = dynamic_cast<FiveByFiveXOBoard*> (sim_board.get());
    if (!MYBoard) return std::nullopt;

    std::vector<bgf::Move<char>> candidates = MYBoard->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : candidates) {
        MYBoard->update_board(move);
        int score = minimax(*MYBoard, 0, false);
        MYBoard->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

// ==================== 5x5XOConsoleUI ====================

FiveByFiveXOConsoleUI::FiveByFiveXOConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FiveByFiveXOConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);

        case bgf::PlayerType::AI:
            return std::make_shared<FiveByFiveXOMinimaxPlayer>(name, symbol);

        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> FiveByFiveXOConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 4): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}

void FiveByFiveXOConsoleUI::display_board_matrix(const std::vector<std::vector<char> > &matrix) const {
    if (matrix.empty() || matrix[0].empty()) return;

    int rows = static_cast<int>(matrix.size());
    int cols = static_cast<int>(matrix[0].size());

    std::cout << "\n    ";
    for (int j = 0; j < cols; ++j)
        std::cout << std::setw(cell_width) << j << "  ";
    std::cout << "\n   " << std::string((cell_width + 2) * cols, '-') << "\n";

    for (int i = 0; i < rows; ++i) {
        std::cout << std::setw(2) << i << " |";
        for (int j = 0; j < cols; ++j)
            std::cout << std::setw(cell_width) << matrix[i][j] << " |";
        std::cout << "\n   " << std::string((cell_width + 2) * cols, '-') << "\n";
    }
    std::cout << std::endl;
}