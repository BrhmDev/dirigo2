cmake_minimum_required(VERSION 3.26)
project(MB_project)

set(CMAKE_CXX_STANDARD 20)

add_executable(MB_project main.cpp
        source/dirigo_interpreter/Lexer.cpp
        source/Token.h
        source/dirigo_interpreter/dirigo.cpp)

add_executable(parserGenerator
        source/parser_generator/parserGenerator.cpp
        source/parser_generator/CFG/CFG.h
        source/parser_generator/CFG/CFG.cpp
        source/parser_generator/json.hpp
        source/parser_generator/LRTableGenerator.h
        source/parser_generator/LRTableGenerator.cpp
        source/parser_generator/CFG/Grammar2JSON.h
        source/parser_generator/CFG/Grammar2JSON.cpp
        source/parser_generator/LRTable.h
        source/parser_generator/LRTable.cpp
)
add_executable(TableLoadTest
        source/parser_generator/TableLoadTest.cpp
        source/parser_generator/CFG/CFG.h
        source/parser_generator/CFG/CFG.cpp
        source/parser_generator/json.hpp
        source/parser_generator/LRTableGenerator.h
        source/parser_generator/LRTableGenerator.cpp
        source/parser_generator/CFG/Grammar2JSON.h
        source/parser_generator/CFG/Grammar2JSON.cpp
        source/parser_generator/LRTable.h
        source/parser_generator/LRTable.cpp
)
add_executable(dirigo
        source/dirigo_interpreter/dirigo.cpp
        source/dirigo_interpreter/Lexer.cpp
        source/Token.h
        source/dirigo_interpreter/dirigo.cpp
        source/dirigo_interpreter/parser/LALRParser.cpp
        source/parser_generator/LRTable.h
        source/parser_generator/LRTable.cpp
)
set_target_properties(dirigo PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/dirigo/)

configure_file(source/dirigo_interpreter/parser/table.bin ./dirigo COPYONLY) # Copy shortcuts.txt file to executable directory
