#include "FourInARow_Game.h"

// ==================== FourInARowBoard ====================

FourInARowBoard::FourInARowBoard()
    : bgf::Board<char>(6, 7, BLANK) {
}

bool FourInARowBoard::has_four_in_a_row(char symbol) const {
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

    // (\) Diagonal top-left to bottom-right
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

    // (/) Diagonal bottom-left to top-right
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
    return has_four_in_a_row(player.get_symbol());
}

bool FourInARowBoard::is_draw(const bgf::Player<char> &player) const {
    return n_moves == (rows * columns) && !is_win(player) && !is_lose(player);
}

bool FourInARowBoard::is_lose(const bgf::Player<char> &player) const {
    char oppSymbol = player.get_symbol() == 'X' ? 'O' : 'X';
    return has_four_in_a_row(oppSymbol);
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

// ==================== FourInARowMiniMaxPlayer ====================

FourInARowMiniMaxPlayer::FourInARowMiniMaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI),
      AISymbol(symbol),
      oppSymbol(symbol == 'X' ? 'O' : 'X') {
}

int FourInARowMiniMaxPlayer::evaluate_window(char c1, char c2, char c3, char c4) const {
    int aiCount = 0;
    int oppCount = 0;
    int emptyCount = 0;

    char cells[4] = {c1, c2, c3, c4};
    for (char cell : cells) {
        if (cell == AISymbol) ++aiCount;
        else if (cell == oppSymbol) ++oppCount;
        else ++emptyCount;
    }

    // Setting the weights of the cases
    if (aiCount == 4) return 1000;
    if (aiCount == 3 && emptyCount == 1) return 5;
    if (aiCount == 2 && emptyCount == 2) return 2;

    // The most significant case (WE ARE LOSING!)
    if (oppCount == 3 && emptyCount == 1) return -8;

    return 0;
}

int FourInARowMiniMaxPlayer::evaluate_board(const FourInARowBoard &board) const {
    int score = 0;

    // 1. The middle column advantage;
    // the middle column gives an advantage to the player because of the control of the board.
    for (int r = 0; r < 6; r++) {
        if (board.get_cell(r, 3) == AISymbol) {
            score += 3;
        }
    }

    // 2. Horizontal window
    for (int r = 0; r < 6; r++) {
        for (int c = 0; c < 4; c++) {
            score += evaluate_window(board.get_cell(r, c), board.get_cell(r, c+1),
                                    board.get_cell(r, c+2), board.get_cell(r, c+3));
        }
    }

    // 3. Vertical window
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 7; c++) {
            score += evaluate_window(board.get_cell(r, c), board.get_cell(r+1, c),
                                     board.get_cell(r+2, c), board.get_cell(r+3, c));
        }
    }

    // 4. \ diagonal
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 4; c++) {
            score += evaluate_window(board.get_cell(r, c), board.get_cell(r+1, c+1),
                                     board.get_cell(r+2, c+2), board.get_cell(r+3, c+3));
        }
    }

    // 5. / diagonal
    for (int r = 3; r < 6; r++) {
        for (int c = 0; c < 4; c++) {
            score += evaluate_window(board.get_cell(r, c), board.get_cell(r-1, c+1),
                                     board.get_cell(r-2, c+2), board.get_cell(r-3, c+3));
        }
    }

    return score;
}

int FourInARowMiniMaxPlayer::minimax(FourInARowBoard board, int depth, int alpha, int beta, bool isMaximizing) {
    // 0. Base cases:
    if (board.is_win(*this)) {
        return 10000 - depth;
    }

    if (board.is_lose(*this)) {
        return -10000 + depth;
    }

    if (board.is_draw(*this)) {
        return 0;
    }

    if (depth == MAX_DEPTH) {
        return evaluate_board(board);
    }


    // 1. setting the current player symbol (AI or the opponent) & valid moves list.
    char currentSymbol = isMaximizing ? AISymbol : oppSymbol;
    std::vector<bgf::Move<char>> validMoves = board.get_valid_moves(currentSymbol);

    // minimax algorithm
    if (isMaximizing) {
        int maxEval = INT_MIN;
        for (const auto& move : validMoves) {
            FourInARowBoard nextBoard = board; // copying the board for the simulation.
            nextBoard.update_board(move);

            // Goal: maximizing AI's step score.
            int eval = minimax(nextBoard, depth+1, alpha, beta, false);
            maxEval = std::max(maxEval, eval);

            // alpha-beta cutoff: We already got a better situation `alpha`, skip the remaining branch.
            alpha = std::max(alpha, eval);
            if (beta <= alpha) break;
        }
        return maxEval;
    }
    else {
        int minEval = INT_MAX;
        for (const auto& move : validMoves) {
            FourInARowBoard nextBoard = board;
            nextBoard.update_board(move);

            int eval = minimax(nextBoard, depth+1, alpha, beta, true);
            minEval = std::min(minEval, eval);

            beta = std::min(beta, eval);
            if (beta <= alpha) break;
        }
        return minEval;
    }
}

std::optional<bgf::Move<char> > FourInARowMiniMaxPlayer::choose_move() {
    // 1. Get a board ptr and check it isn't a nullptr
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    // 2. Cast to our FourInARow board type.
    const FourInARowBoard& fBoard = dynamic_cast<const FourInARowBoard&>(*board);

    // 3. Get all valid moves to evaluate.
    std::vector<bgf::Move<char>> validMoves = fBoard.get_valid_moves(this->symbol);
    if (validMoves.empty()) return std::nullopt;

    // 4. Initialize best score & best move.
    int bestScore = INT_MIN;
    std::optional<bgf::Move<char>> bestMove = std::nullopt;

    // 5. the Smart AI recursive loop.
    for (const auto& move: validMoves) {
        FourInARowBoard nextBoard = fBoard;
        nextBoard.update_board(move);

        int score = minimax(nextBoard, 0, INT_MIN, INT_MAX, false);

        if (score > bestScore) {
            bestScore = score;
            bestMove = move;
        }
    }

    // 6. The result
    return bestMove;
}

// ==================== FourInARowConsoleUI ====================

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
            case bgf::PlayerType::AI:
                return std::make_shared<FourInARowMiniMaxPlayer>(name, symbol);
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

// Overrides default ConsoleUI board rendering to align column indices (0-6)
void FourInARowConsoleUI::display_board_matrix(const std::vector<std::vector<char> > &matrix) const {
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
