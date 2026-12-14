cmake_minimum_required(VERSION 3.20)
project(CS213_Board_Games)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(CS213_Board_Games
        main.cpp
        XO_Game.cpp
        Numerical_Tic-Tac-Toe.cpp
        Infinity_Tic-Tac-Toe.cpp
        Misere_Tic-Tac-Toe.h
        Misere_Tic-Tac-Toe.cpp
        Diamond_Tic-Tac-Toe.h
        Diamond_Tic-Tac-Toe.cpp
)