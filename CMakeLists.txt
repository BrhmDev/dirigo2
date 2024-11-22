cmake_minimum_required(VERSION 3.26.4)
project(MB_project)

set(CMAKE_CXX_STANDARD 20)

add_executable(MB_project main.cpp
        source/Lexer.cpp
        source/CFG/CFG1.cpp)

add_executable(core source/CFG/core.cpp
        source/CFG/CFG1.cpp
        source/CFG/CFG.cpp
        source/CFG/CFGWrapper.cpp
        source/CFG/CFGWrapper.h
        source/CFG/Grammar2JSON.h
        source/CFG/Grammar2JSON.cpp
)