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
        SUS_Game.h
        SUS_Game.cpp
        FourInARow_Game.h
        FourInARow_Game.cpp)
