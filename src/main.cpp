#include "BoardGame_Framework.h"
#include "XO_Game.h"

#include "SUS_Game.h"
#include "FourInARow_Game.h"

#include "FiveByFiveXO_Game.h"
#include "WordXO_Game.h"

#include "MisèreTicTacToe.h"
#include "DiamondTicTacToe.h"

#include "4x4XO.h"
#include "PyramidXO.h"

#include "MemoryXO_Game.h"
#include "NumericalTictactoe.h"
#include "Infinity_Tic_Tac_Toe.h"

void play_xo()
{
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_SUS()
{
    auto ui = std::make_shared<SUSConsoleUI>();
    auto board = std::make_shared<SUSBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_FourInARow()
{
    auto ui = std::make_shared<FourInARowConsoleUI>();
    auto board = std::make_shared<FourInARowBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_FiveByFive()
{
    auto ui = std::make_shared<FiveByFiveXOConsoleUI>();
    auto board = std::make_shared<FiveByFiveXOBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_Word()
{
    auto ui = std::make_shared<WordXOConsoleUI>();
    auto board = std::make_shared<WordXOBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_MisereTicTacToe()
{
    auto ui = std::make_shared<MisConsoleUI>();
    auto board = std::make_shared<MisBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_Diamond()
{
    auto ui = std::make_shared<DiamondConsoleUI>();
    auto board = std::make_shared<DiamondBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_FourByFour()
{
    auto ui = std::make_shared<_4x4XOConsoleUI>();
    auto board = std::make_shared<_4x4XOBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_pyramid()
{
    auto ui = std::make_shared<PyramidXOConsoleUI>();
    auto board = std::make_shared<PyramidXOBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_memory()
{
    auto ui = std::make_shared<MemoryXOConsoleUI>();
    auto board = std::make_shared<MemoryXOBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_NumericalTictactoe()
{
    auto ui = std::make_shared<NumericalConsoleUI>();
    auto board = std::make_shared<Numerical_board>();
    auto players = ui->setup_players();
    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}

void play_Infinity()
{
    auto ui = std::make_shared<InfinityXOConsoleUI>();
    auto board = std::make_shared<InfinityXOBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

int main()
{
    while (true)
    {
        std::cout << "\n==============================\n"
                  << "   FCAI Board Games Menu\n"
                  << "==============================\n"
                  << "1. Classic X-O (3x3)\n"
                  << "2. SUS\n"
                  << "3. Four_in_a_row\n"
                  << "4. 5x5 X-O\n"
                  << "5. Word X-O\n"
                  << "6. Misere X-O\n"
                  << "7. Diamond X-O\n"
                  << "8. 4x4 X-O\n"
                  << "9. Pyramid X-O\n"
                  << "10. Memory X-O\n"
                  << "11. Numerical X-O\n"
                  << "12. Infinity X-O\n"
                  << "0. Exit\n"
                  << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice))
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0)
            break;

        switch (choice)
        {
        case 1: play_xo(); break;
        case 2: play_SUS(); break;
        case 3: play_FourInARow(); break;
        case 4: play_FiveByFive(); break;
        case 5: play_Word(); break;
        case 6: play_MisereTicTacToe(); break;
        case 7: play_Diamond(); break;
        case 8: play_FourByFour(); break;
        case 9: play_pyramid(); break;
        case 10: play_memory(); break;
        case 11: play_NumericalTictactoe(); break;
        case 12: play_Infinity(); break;
        default: std::cout << "Invalid choice. Try again.\n"; break;
        }
    }
    return 0;
}