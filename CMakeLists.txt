cmake_minimum_required(VERSION 3.20)
project(BoardGames)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(src)

add_executable(board_games
        src/main.cpp
        src/XO_Game.cpp
        src/MemoryXO_Game.cpp
        src/PyramidXO.cpp
        src/NumericalTictactoe.cpp
        src/FiveByFiveXO_Game.cpp
        src/WordXO_Game.cpp
        src/MisèreTicTacToe.cpp
        src/DiamondTicTacToe.cpp
        src/Infinity_Tic_Tac_Toe.cpp
        src/SUS_Game.cpp
        src/FourInARow_Game.cpp
        src/4x4XO.cpp
)