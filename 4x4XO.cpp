#include"4x4XO.h"
#include<algorithm>



/*
    ==================== 4x4 Tic-Tac-Toe ====================

    Game Description:
    A two-player strategy game played on a 4x4 board using
    X and O symbols. Each player starts with four pieces.

    Game Objective:
    Move your pieces strategically to form three consecutive
    symbols horizontally, vertically, or diagonally.

    Game Rules:
    - Players take turns moving one piece at a time.
    - Pieces can move to adjacent empty cells only.
    - Horizontal and vertical moves are allowed.
    - Diagonal moves are not allowed.

    Winning Condition:
    The first player to form three consecutive symbols wins.

    =========================================================
*/



// ==================== 4x4 X-O Board ====================
_4x4XOBoard::_4x4XOBoard()
//4x4 empty board
    : bgf::Board<char>(4, 4, BLANK) {
	board[0] = { 'O','X','O','X' };
	board[3] = { 'X','O','X','O' };
}
bool _4x4XOBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
	auto from_x = move.get_from_x();
	auto from_y = move.get_from_y();
    char sym = move.get_symbol();
	if (!from_x || !from_y) {
		return false; 
	}
	int from_x_val = *from_x;
	int from_y_val = *from_y;   
    if (!in_bounds(x, y) || board[x][y] != BLANK||!in_bounds( from_x_val, from_y_val)||board[from_x_val][from_y_val ] != sym||abs(from_x_val - x) + abs(from_y_val - y) != 1  ) {
        return false;
    }
	board[from_x_val][from_y_val] = BLANK;
    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool _4x4XOBoard::is_draw(const bgf::Player<char>& player) const {
    return false;
}

bool _4x4XOBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();
    for (int i = 0; i < 4;i++) {
        for (int j = 0;j < 2;j++) {
            if (board[i][j] == s && board[i][j + 1] == s && board[i][j + 2] == s)
                return true;

            if (board[j][i] == s && board[j + 1][i] == s && board[j + 2][i] == s)
                return true;


        }
    }

for (int i = 0; i < 2;i++) {
    for (int j = 0; j < 2;j++) {
        if (board[i][j] == s && board[i + 1][j + 1] == s && board[i + 2][j + 2] == s)
            return true;
        if (board[i][j + 2] == s && board[i + 1][j + 1] == s && board[i + 2][j] == s)
            return true;
    }
    }return false;
 }
std::unique_ptr<bgf::Board<char>> _4x4XOBoard::clone() const {
    return std::make_unique<_4x4XOBoard>(*this);
}
std::vector<bgf::Move<char>> _4x4XOBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
	int dx[4] = { -1, 1, 0, 0 };

	int dy[4] = { 0, 0, -1, 1 };

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == symbol) {
				for (int k = 0; k < 4; k++) {
					int new_x = i + dx[k];
					int new_y = j + dy[k];
					if (in_bounds(new_x, new_y) && board[new_x][new_y] == BLANK) {
						moves.emplace_back(new_x, new_y, symbol, i, j);
					}
				}
            }
        }
    }
    return moves;
}
bool _4x4XOBoard::undo_move(const bgf::Move<char>& move) {
	int x = move.get_x();
	int y = move.get_y();
	auto from_x = move.get_from_x();
	auto from_y = move.get_from_y();
	if (!from_x || !from_y) {
		return false;
	}
	int from_x_val = *from_x;
	int from_y_val = *from_y;
	if (!in_bounds(x, y) || !in_bounds(from_x_val, from_y_val)) {
		return false;
	}
	if (board[x][y] !=move.get_symbol() || board[from_x_val][from_y_val] != BLANK) {
		return false;
	}
	board[x][y] = BLANK;
    	board[from_x_val][from_y_val] = move.get_symbol();
	--n_moves;
	return true;
}
// ==================== 4x4 X-O Minimax Player ====================

 // Constructor:
 // Initializes the Minimax player with a name, symbol (X or O),
 // and sets the player type to AI.
_4x4XOMinimaxPlayer::_4x4XOMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {
}


// Returns the opponent's symbol.
// If the current AI uses X, the opponent uses O, and vice versa.
char _4x4XOMinimaxPlayer::opponent_symbol() const {
    return (this->get_symbol() == 'X') ? 'O' : 'X';
}


// Minimax Algorithm:
// Simulates possible moves and evaluates the board to find
// the best move for the AI.
//
// Parameters:
// sim_board     : A temporary board used to simulate moves.
// depth         : Number of additional moves to explore.
// is_maximizing : True when it is the AI's turn,
//                 False when it is the opponent's turn.
//
// Returns:
// A score representing how good the current board position is.
// Positive scores favor the AI, while negative scores favor
// the opponent.
int _4x4XOMinimaxPlayer::minimax(
    bgf::Board<char>& sim_board,
    int depth,
    bool is_maximizing
) const {

    char ai_symbol = this->get_symbol();
    char opp_symbol = opponent_symbol();

    // Create player objects so the board's is_win() function
    // can check whether either symbol has won.
    bgf::Player<char> ai_player("AI", ai_symbol, bgf::PlayerType::AI);
    bgf::Player<char> opponent("Opponent", opp_symbol, bgf::PlayerType::AI);

    // Check if the AI has already won.
    // A higher score is given when the AI wins sooner.
    if (sim_board.is_win(ai_player))
        return 1000 + depth;

    // Check if the opponent has won.
    // A lower score is given when the opponent wins sooner.
    if (sim_board.is_win(opponent))
        return -1000 - depth;

    // If the game has ended in a draw, return zero.
    if (sim_board.is_draw(ai_player) || sim_board.is_draw(opponent))
        return 0;


    // Evaluation Function:
    // Estimates how promising the current board is when
    // the search reaches its depth limit.
    //
    // It examines every possible group of three consecutive cells
    // horizontally, vertically, and diagonally.
    // Groups containing only the AI's symbols increase the score.
    // Groups containing only the opponent's symbols decrease it.
    auto evaluate = [&]() {
        int score = 0;

        // These directions represent the four ways to form
        // three consecutive symbols.
        int directions[4][2] = {
            { 0, 1 },   // Horizontal: left to right
            { 1, 0 },   // Vertical: top to bottom
            { 1, 1 },   // Diagonal: top-left to bottom-right
            { 1, -1 }   // Diagonal: top-right to bottom-left
        };

        // Visit every cell as a possible starting point
        // for a group of three consecutive cells.
        for (int i = 0; i < sim_board.get_rows(); ++i) {
            for (int j = 0; j < sim_board.get_columns(); ++j) {

                for (int d = 0; d < 4; ++d) {

                    // Calculate the ending cell of the group of three.
                    int end_x = i + 2 * directions[d][0];
                    int end_y = j + 2 * directions[d][1];

                    // Skip groups that extend outside the board.
                    if (!sim_board.in_bounds(end_x, end_y))
                        continue;

                    int ai_count = 0;
                    int opp_count = 0;

                    // Count how many AI and opponent symbols
                    // exist in this group of three cells.
                    for (int k = 0; k < 3; ++k) {
                        char cell = sim_board.get_cell(
                            i + k * directions[d][0],
                            j + k * directions[d][1]
                        );

                        if (cell == ai_symbol)
                            ++ai_count;
                        else if (cell == opp_symbol)
                            ++opp_count;
                    }

                    // Reward groups that contain the AI's symbols
                    // without any opponent symbols.
                    if (ai_count > 0 && opp_count == 0) {
                        score += (ai_count == 1) ? 2 : 12;
                    }

                    // Penalize groups that contain the opponent's symbols
                    // without any AI symbols.
                    else if (opp_count > 0 && ai_count == 0) {
                        score -= (opp_count == 1) ? 2 : 12;
                    }
                }
            }
        }

        return score;
        };


    // Stop searching when the maximum search depth is reached.
    // Evaluate the current board instead of exploring more moves.
    if (depth == 0)
        return evaluate();


    // Determine which symbol should play in this turn.
    char current_symbol = is_maximizing ? ai_symbol : opp_symbol;

    // Generate all legal moves for the current player.
    // The board decides which pieces can move and where.
    std::vector<bgf::Move<char>> moves =
        sim_board.get_valid_moves(current_symbol);

    // If there are no available moves, evaluate the current board.
    if (moves.empty())
        return evaluate();


    // Initialize the best score depending on whose turn it is.
    // The AI tries to maximize the score.
    // The opponent tries to minimize the score.
    int best_score = is_maximizing
        ? std::numeric_limits<int>::lowest()
        : std::numeric_limits<int>::max();


    // Try every legal move to find the best possible result.
    for (const auto& move : moves) {

        // Apply the move to the temporary board.
        if (!sim_board.update_board(move))
            continue;

        // Recursively explore the next turn.
        // Switch between maximizing and minimizing players.
        int score = minimax(sim_board, depth - 1, !is_maximizing);

        // Undo the simulated move to restore the previous board.
        sim_board.undo_move(move);

        // Update the best score according to the current player.
        if (is_maximizing)
            best_score = std::max(best_score, score);
        else
            best_score = std::min(best_score, score);
    }

    return best_score;
}


// choose_move():
// Selects and returns the best legal move for the AI.
//
// It creates a copy of the current board so that the AI can
// test different moves without changing the actual game board.
std::optional<bgf::Move<char>>
_4x4XOMinimaxPlayer::choose_move() {

    // Get the board currently being used by the game.
    const bgf::Board<char>* current_board = this->get_board_ptr();

    // Make sure the AI is connected to a board.
    if (!current_board)
        return std::nullopt;

    // Clone the board to use it for move simulations.
    auto sim_board = current_board->clone();

    // Stop if the board could not be copied.
    if (!sim_board)
        return std::nullopt;

    // Get all legal moves available to the AI.
    std::vector<bgf::Move<char>> moves =
        current_board->get_valid_moves(this->get_symbol());

    // Return no move if there are no legal moves.
    if (moves.empty())
        return std::nullopt;


    // Store the highest score and the corresponding move.
    int best_score = std::numeric_limits<int>::lowest();
    std::optional<bgf::Move<char>> best_move = std::nullopt;


    // Test every available move and evaluate its outcome.
    for (const auto& move : moves) {

        // Apply the candidate move to the copied board.
        if (!sim_board->update_board(move))
            continue;

        // Evaluate the position after the AI's move.
        // The opponent plays next, so minimizing starts.
        int score = minimax(*sim_board, 4, false);

        // Restore the copied board before testing another move.
        sim_board->undo_move(move);

        // Keep the move if it produces a better score.
        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    // Return the move with the highest evaluated score.
    return best_move;
}
// ==================== 4x4 X-O Console UI ====================
_4x4XOConsoleUI::_4x4XOConsoleUI()
    : bgf::ConsoleUI<char>(4) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> _4x4XOConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<_4x4XOMinimaxPlayer>(name, symbol);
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

std::optional<bgf::Move<char>> _4x4XOConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
	int from_x, from_y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter from_x, from_y, to_x ,to_y (0 to 3): ";

    while (!(std::cin >> from_x >> from_y>>x>>y) || from_x < 0 || from_x > 3 || from_y < 0 || from_y > 3|| x < 0 || x > 3 || y < 0 || y > 3) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter four numbers between 0 and 3: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol(), from_x, from_y);
}