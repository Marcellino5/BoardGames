#include "WordXO_Game.h"

// ==================== WordXOBoard ====================

WordXOBoard::WordXOBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}

const std::set<std::string> &WordXOBoard::dictionary() {
    //static to keep the same set
    static std::set<std::string> words;

    if (!words.empty()) return words;

    std::ifstream infile;
    std::string filename = "../dic.txt";
    infile.open(filename.c_str());

    //for safety only
    if (!infile) {
        std::cerr << "dic.txt not found\n";
        std::exit(1);
    }

    std::string line;
    while (std::getline(infile,line)) {
        while (!line.empty() && !std::isalpha(line.back())) line.pop_back();
        if (line.size()==3) words.insert(line);
    }
    return words;
}

bool WordXOBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char character = move.get_symbol();

    //because dic.txt has all characters in uppercase

    //convert back to char because to upper return an int
    character = static_cast<char>(std::toupper(static_cast<unsigned char>(character)));


    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = character;
    ++n_moves;
    return true;
}

bool WordXOBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves<3) return false;
    const std::set<std::string>& words = dictionary();
    //reference here to not copy every single time

    for (int i=0;i<3;i++) {
        bool isRowComplete = 1;
        for (int j=0;j<3;j++) {
            if (board[i][j] == BLANK) {
                isRowComplete = 0;
                break; //skip this row
            }
        }
        if (isRowComplete) {
            std::string word = "";
            for (int k=0;k<3;k++) {
                word += board[i][k];
            }
            if (words.find(word) != words.end()) return true;
            std::reverse(word.begin(),word.end());
            if (words.find(word) != words.end()) return true;
        }
    }

    for (int i = 0; i < 3; ++i) {
        bool isColumnComplete = 1;
        for (int j=0;j<3;j++) {
            if (board[j][i] == BLANK) {
                isColumnComplete = 0;
                break; //skip this column
            }
        }
        if (isColumnComplete) {
            std::string word = "";
            for (int k=0;k<3;k++) {
                word += board[k][i];
            }
            if (words.find(word) != words.end()) return true;
            std::reverse(word.begin(),word.end());
            if (words.find(word) != words.end()) return true;
        }
    }
    bool isMainDiagonalComplete = 1;
    for (int i=0;i<3;i++) {
        if (board[i][i] == BLANK) {
            isMainDiagonalComplete = 0;
            break;
        }
    }
    if (isMainDiagonalComplete) {
        std::string word = "";
        for (int k=0;k<3;k++) {
            word += (board[k][k]);
        }
        if (words.find(word) != words.end()) return true;
        std::reverse(word.begin(),word.end());
        if (words.find(word) != words.end()) return true;
    }
    if (board[2][0] != BLANK && board[1][1] != BLANK && board[0][2] != BLANK) {
        std::string word;
        word.push_back(board[2][0]);
        word.push_back(board[1][1]);
        word.push_back(board[0][2]);
        if (words.find(word) != words.end()) return true;
        std::reverse(word.begin(),word.end());
        if (words.find(word) != words.end()) return true;
    }
    return false;
}

bool WordXOBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}


std::vector<bgf::Move<char>> WordXOBoard::get_valid_moves(char symbol) const {
    //Ignore the symbol here as players choose a letter each turn, so every empty cell has 26 possible moves
    //which may be any letter A-Z

    std::vector<bgf::Move<char>> moves;
    moves.reserve((9 - n_moves)*26);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                for (char ch = 'A'; ch <= 'Z'; ch++) {
                    moves.emplace_back(i,j,ch);
                }
            }
        }
    }
    return moves;
}

// ==================== WordXOConsoleUI ====================

WordXOConsoleUI::WordXOConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> WordXOConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);

        std::cout << "Choose " << label << " type:\n"
                  << "1. Human\n"
                  << "2. Random Computer\n";

        int choice = 1;
        while (!(std::cin >> choice) || choice < 1 || choice > 2) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');
            std::cout << "Enter 1 or 2: ";
        }

        if (choice == 2) return std::make_shared<bgf::RandomPlayer<char>>(name,symbol);
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    };
    return {
        create_player("Player 1", 'X'),
        create_player("Player 2", 'O')
    };
}

std::optional<bgf::Move<char>> WordXOConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    char letter;
    std::cout << "\n" << player.get_name() << ", enter x and y (0 to 2) followed by a letter: ";

    while (!(std::cin >> x >> y >> letter) || x < 0 || x > 2 || y < 0 || y > 2 ||
           !std::isalpha(static_cast<unsigned char>(letter))) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2 followed by a letter (ex: 0 1 Y):";
    }

    return bgf::Move<char>(x, y,letter);
}