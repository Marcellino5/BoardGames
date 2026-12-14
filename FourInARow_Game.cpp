#include "FourInARow_Game.h"

FourInARowBoard::FourInARowBoard()
    : bgf::Board<char>(6, 7, BLANK) {
}

bool FourInARowBoard::update_board(const bgf::Move<char> &move) {
    int y = move.get_y(); //get col.
    char symbol = move.get_symbol();

    if (y < 0 || y > 6 || board[0][y] != BLANK) return false;

    for (int i = 5; i >= 0; i--) {
        if (board[i][y] == BLANK) {
            board[i][y] = symbol;
            ++n_moves;
            return true;
        }
    }
    return false;
}

bool FourInARowBoard::is_win(const bgf::Player<char> &player) const {
    char symbol = player.get_symbol();

    // Horizontal
    for (int r = 0; r < 6; r++) {
        for (int c = 0; c < 4; c++) {
            if (board[r][c] == symbol &&
                board[r][c+1] == symbol &&
                board[r][c+2] == symbol &&
                board[r][c+3] == symbol) {
                return true;
            }
        }
    }
    // Vertical
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 7; c++) {
            if (board[r][c] == symbol &&
                board[r+1][c] == symbol &&
                board[r+2][c] == symbol &&
                board[r+3][c] == symbol) {
                return true;
            }
        }
    }
    // Diagonal top-left to bottom-right
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 4; c++) {
            if (board[r][c] == symbol &&
                board[r+1][c+1] == symbol &&
                board[r+2][c+2] == symbol &&
                board[r+3][c+3] == symbol) {
                return true;
            }
        }
    }
    // Diagonal bottom-left to top-right
    for (int r = 3; r < 6; r++) {
        for (int c = 0; c < 4; c++) {
            if (board[r][c] == symbol &&
                board[r-1][c+1] == symbol &&
                board[r-2][c+2] == symbol &&
                board[r-3][c+3] == symbol) {
                return true;
            }
        }
    }

    // Not a win.
    return false;
}

bool FourInARowBoard::is_draw(const bgf::Player<char> &player) const {
    return n_moves == 42 && !is_win(player);
}

bool FourInARowBoard::is_lose(const bgf::Player<char> &player) const {
    return false;
}

std::vector<bgf::Move<char> > FourInARowBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(columns);

    // One move per column.
    for (int c = 0; c < columns; c++) {
        if (board[0][c] == BLANK) {
            moves.emplace_back(0, c, symbol);
        }
    }

    return moves;
}

FourInARowConsoleUI::FourInARowConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char> >, 2> FourInARowConsoleUI::setup_players() {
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
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> FourInARowConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter a column (y) (0 to 6): ";

    while (!(std::cin >> y) || y < 0 || y > 6) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter a column number between 0 and 6: ";
    }

    return bgf::Move<char>(0, y, player.get_symbol());
}