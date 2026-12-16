#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "NumericalTictactoe.h"
#include "MisèreTicTacToe.h"
#include <iostream>
#include"PyramidXO.h"

#include "FiveByFiveXO_Game.h"
#include "MemoryXO_Game.h"
#include "WordXO_Game.h"
#include "FourInARow_Game.h"
#include "MemoryXO_Game.h"
#include "SUS_Game.h"

void play_xo()
{
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_MisèreTicTacToe()
{
    auto ui = std::make_shared<MisConsoleUI>();
    auto board = std::make_shared<MisBoard>();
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

void play_FiveByFive() {
    auto ui = std::make_shared<FiveByFiveXOConsoleUI>();
    auto board = std::make_shared<FiveByFiveXOBoard>();
void play_SUS()
{
    auto ui = std::make_shared<SUSConsoleUI>();
    auto board = std::make_shared<SUSBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_word() {
    auto ui = std::make_shared<WordXOConsoleUI>();
    auto board = std::make_shared<WordXOBoard>();
void play_pyramid() {
    auto ui = std::make_shared<PyramidXOConsoleUI>();
    auto board = std::make_shared<PyramidXOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
int main() {
    while (true) {
void play_FourInARow()
{
    auto ui = std::make_shared<FourInARowConsoleUI>();
    auto board = std::make_shared<FourInARowBoard>();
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
                  << "2. Memory X-O (3x3)\n"
                  << "3. Numerical Tic_Tac_Toe\n"
                  << "4. 5x5 X-O\n"
                  << "5. Word X-O\n"
                  << "4. MisèreTicTacToe\n"
                  << "4. SUS\n"
                  << "5. Four_in_a_row\n"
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
        case 1:
            play_xo();
            break;
        case 2:
            play_memory();
            break;

        case 3:
            play_NumericalTictactoe();
            break;
        case 4:
            play_FiveByFive();
            break;
        case 5:
            play_word();
            play_MisèreTicTacToe();
            play_SUS();
            break;
        case 5:
            play_FourInARow();
            break;
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}