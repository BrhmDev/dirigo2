cmake_minimum_required(VERSION 3.26)
project(MB_project)

set(CMAKE_CXX_STANDARD 20)

add_executable(MB_project main.cpp
        source/Lexer.cpp
        source/CFG/CFG.cpp
        source/Token.h)

add_executable(parserGenerator
        source/parser_generator/parserGenerator.cpp
        source/parser_generator/CFG.h
        source/parser_generator/CFG.cpp
        source/parser_generator/json.hpp
        source/parser_generator/LRTableGenerator.h
        source/parser_generator/LRTableGenerator.cpp
        source/parser_generator/LALRParser.h
        source/parser_generator/LALRParser.cpp
)