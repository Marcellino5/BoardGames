#include "SUS_Game.h"

// ==================== SUSBoard ====================
SUSBoard::SUSBoard()
    // a 3x3 empty board
    : bgf::Board<char>(3, 3, BLANK) {
}

// Checks if `line` forms a new "S-U-S" sequence, awards a point to `symbol`,
// and records it in `sus_Seq` to prevent double-counting on later turns.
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
    // A win considered when the game is finished (n_moves = 9)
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

// Score getters
int SUSBoard::get_S_score() const {
    return S_score;
}
int SUSBoard::get_U_score() const {
    return U_score;
}

// ==================== SUSMinimaxPlayer ====================

// constructor of Smart AI class, construct the base class (Player), and set AIsymbol & gets the opponent symbol.
SUSMiniMaxPlayer::SUSMiniMaxPlayer(const std::string &name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI),
    AIsymbol(symbol),
    OppSymbol(symbol == 'S' ? 'U' : 'S') {
}

// Returns the AI's score against the opponent.
int SUSMiniMaxPlayer::evaluate(const SUSBoard &board) const {
    int sScore = board.get_S_score();
    int uScore = board.get_U_score();

    if (AIsymbol == 'S') {
        return sScore - uScore;
    }
    return uScore - sScore;
}

int SUSMiniMaxPlayer::minimax(SUSBoard board, int depth, bool isMaximizing) {
    char currentSymbol = isMaximizing ? AIsymbol : OppSymbol;
    std::vector<bgf::Move<char>> validMoves = board.get_valid_moves(currentSymbol);

    // Base Case: the game ends.
    if (validMoves.empty()) {
        return evaluate(board);
    }

    // AI turn
    if (isMaximizing) {
        int maxEval = INT_MIN;
        for (const auto& move : validMoves) {
            SUSBoard nextBoard = board; // A copy of the board for the simulation.
            nextBoard.update_board(move);

            int Eval = minimax(nextBoard, depth+1, false);
            maxEval = std::max(maxEval, Eval);
        }
        return maxEval;
    }
    // Opp. turn
    else {
        int minEval = INT_MAX;
        for (const auto& move : validMoves) {
            SUSBoard nextBoard = board;
            nextBoard.update_board(move);

            int Eval = minimax(nextBoard, depth+1, true);
            minEval = std::min(minEval, Eval);
        }
        return minEval;
    }
}

std::optional<bgf::Move<char> > SUSMiniMaxPlayer::choose_move() {
    // 1. Get a board ptr and check it isn't a nullptr
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    // 2. Cast to our SUS board type.
    const SUSBoard& sus_board = dynamic_cast<const SUSBoard&>(*board);

    // 3. Get all valid moves to evaluate.
    std::vector<bgf::Move<char>> validMoves = sus_board.get_valid_moves(this->symbol);
    if (validMoves.empty()) return std::nullopt;

    // 4. Initialize best score & best move.
    int bestScore = INT_MIN;
    std::optional<bgf::Move<char>> bestMove = std::nullopt;

    // 5. the Smart AI recursive loop.
    for (auto move : validMoves) {
        SUSBoard nextBoard = sus_board;
        nextBoard.update_board(move);

        int score = minimax(nextBoard, 0, false);

        if (score > bestScore) {
            bestScore = score;
            bestMove = move;
        }
    }
    // 6. The result
    return bestMove;
}

// ==================== SUSConsoleUI ====================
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
            case bgf::PlayerType::AI:
                return std::make_shared<SUSMiniMaxPlayer>(name, symbol);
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

