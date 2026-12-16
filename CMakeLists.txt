cmake_minimum_required(VERSION 3.20)
project(BoardGames)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(.)

add_executable(board_games
        main.cpp
        XO_Game.cpp
        MemoryXO_Game.cpp
        PyramidXO.cpp
        NumericalTictactoe.cpp
        FiveByFiveXO_Game.cpp
        WordXO_Game.cpp
        MisèreTicTacToe.cpp
        DiamondTicTacToe.cpp
        Infinity_Tic_Tac_Toe.cpp
        SUS_Game.cpp
        FourInARow_Game.cpp
        4x4XO.cpp
)