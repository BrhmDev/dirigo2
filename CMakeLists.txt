cmake_minimum_required(VERSION 3.26)
project(MB_project)

set(CMAKE_CXX_STANDARD 20)

add_executable(MB_project main.cpp
        source/Lexer.cpp
        source/CFG/CFG.cpp
        source/Token.h)

add_executable(core source/CFG/core.cpp
        source/CFG/CFG.cpp
        source/parser/CFG.cpp
        source/parser/LRTableGenerator.cpp
        source/parser/LRTableGenerator.h
)