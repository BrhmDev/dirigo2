cmake_minimum_required(VERSION 3.26)
project(MB_project)

set(CMAKE_CXX_STANDARD 20)

add_executable(MB_project main.cpp
        source/dirigo_interpreter/Lexer.cpp
        source/dirigo_interpreter/Token.h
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
        source/program_utils.h
        source/program_utils.cpp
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
        source/dirigo_interpreter/Token.h
        source/dirigo_interpreter/dirigo.cpp
        source/dirigo_interpreter/parser/LRParser.cpp
        source/parser_generator/LRTable.h
        source/parser_generator/LRTable.cpp
        source/program_utils.h
        source/program_utils.cpp
        source/dirigo_interpreter/parser/AST.h
        source/dirigo_interpreter/parser/AST.cpp
        source/dirigo_interpreter/parser/Symbol.h
        source/dirigo_interpreter/parser/generatedReduce.cpp
        source/dirigo_interpreter/Interpreter.cpp
        source/dirigo_interpreter/Interpreter.h
)
set_target_properties(dirigo PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/dirigo/)

add_custom_target(update_dirigo_table
        COMMAND $<TARGET_FILE:parserGenerator> "source/dirigo_interpreter/parser/grammar.dgram" $<TARGET_FILE_DIR:dirigo>/table.bin
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
        DEPENDS parserGenerator
)
