cmake_minimum_required(VERSION 3.20)
project(BoardGames)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(.)

add_executable(board_games
        BoardGame_Framework.h
        main.cpp
        XO_Game.cpp
        XO_Game.h
        MemoryXO_Game.cpp
            MemoryXO_Game.h  
            PyramidXO.cpp
            PyramidXO.h)
        MemoryXO_Game.h
        NumericalTictactoe.h
        NumericalTictactoe.cpp
        FiveByFiveXO_Game.cpp
        FiveByFiveXO_Game.h
        WordXO_Game.cpp
        WordXO_Game.h)
        MisèreTicTacToe.h
        MisèreTicTacToe.cpp
        DiamondTicTacToe.cpp
        DiamondTicTacToe.h
        Infinity_Tic_Tac_Toe.h
        Infinity_Tic_Tac_Toe.cpp)
        SUS_Game.h
        SUS_Game.cpp
        FourInARow_Game.h
        FourInARow_Game.cpp)
