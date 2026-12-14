#include "SUS_Game.h"

SUSBoard::SUSBoard()
    // a 3x3 empty board
    : bgf::Board<char>(3, 3, BLANK) {
}

void SUSBoard::checkLine(const std::vector<std::pair<int, int>> &line, char symbol) {
    if (board[line[0].first][line[0].second] == 'S' &&
        board[line[1].first][line[1].second] == 'U' &&
        board[line[2].first][line[2].second] == 'S') {
        if (std::find(sus_Seq.begin(), sus_Seq.end(), line) == sus_Seq.end()) {
            if (symbol == 'S') {
                S_score++;
            }
            else if (symbol == 'U') {
                U_score++;
            }
            sus_Seq.push_back(line);
        }
    }
}

bool SUSBoard::update_board(const bgf::Move<char> &move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = symbol;
    ++n_moves;
    for (int i = 0; i < 3; i++) {
        checkLine({{i, 0}, {i, 1}, {i, 2}}, symbol);
        checkLine({{0, i}, {1, i}, {2, i}}, symbol);
    }
    checkLine({{0, 0}, {1, 1}, {2, 2}}, symbol);
    checkLine({{0, 2}, {1, 1}, {2, 0}}, symbol);

    return true;
}

bool SUSBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves < 9) {
        return false;
    }
    if (S_score > U_score) {
        return player.get_symbol() == 'S';
    }
    else if (U_score > S_score){
        return player.get_symbol() == 'U';
    }
    else {
        return false;
    }
}
bool SUSBoard::is_lose(const bgf::Player<char>& player) const {
    if (n_moves < 9) {
        return false;
    }
    if (S_score < U_score) {
        return player.get_symbol() == 'S';
    }
    else if (U_score < S_score){
        return player.get_symbol() == 'U';
    }
    else {
        return false;
    }
}
bool SUSBoard::is_draw(const bgf::Player<char> &player) const {
    if (n_moves < 9) {
        return false;
    }
    if (S_score == U_score) {
        return true;
    }
    else {
        return false;
    }
}

std::vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(9 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

SUSConsoleUI::SUSConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
            case bgf::PlayerType::RANDOM:
                return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
            case bgf::PlayerType::HUMAN:
            default:
                return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player S", 'S'),
        create_player("Player U", 'U')
    };
}
std::optional<bgf::Move<char>> SUSConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
