cmake_minimum_required(VERSION 3.29)
project(MB_project)

set(CMAKE_CXX_STANDARD 20)

add_executable(MB_project main.cpp
        source/Lexer.cpp
        source/CFG/CFG.cpp)

add_executable(core source/CFG/core.cpp
        source/CFG/CFG.cpp
)