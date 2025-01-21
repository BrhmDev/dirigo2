//
// Created by goeie on 11/18/2024.
//

#include <string>

#ifndef MB_PROJECT_TOKEN_H
#define MB_PROJECT_TOKEN_H

#endif //MB_PROJECT_TOKEN_H

enum class TokenType {
    COMMA,
    DELIMITER,
    IDENTIFIER,
    KEYWORD_ELSE,
    KEYWORD_FALSE,
    KEYWORD_FOR,
    KEYWORD_FUNCTION,
    KEYWORD_IF,
    KEYWORD_IN,
    KEYWORD_RETURN,
    KEYWORD_SET,
    KEYWORD_TRUE,
    KEYWORD_WHILE,
    LEFT_BRACE,
    LEFT_PAREN,
    NUMBER,
    OPERATOR_AND,
    OPERATOR_DIVIDE,
    OPERATOR_EQUAL,
    OPERATOR_EQUALS,
    OPERATOR_GREATER,
    OPERATOR_LESSER,
    OPERATOR_MINUS,
    OPERATOR_MULTIPLY,
    OPERATOR_NOT,
    OPERATOR_NOT_EQUALS,
    OPERATOR_OR,
    OPERATOR_PLUS,
    RIGHT_BRACE,
    RIGHT_PAREN,
    STRING,
    END_OF_INPUT,
};

enum class VariableType {
    EXPR,
    FOR_STMT,
    IF_STMT,
    STMT,
    STMT_BLOCK,
    WHILE_STMT,
    ARG_LIST,
    ASSIGN_STMT,
    DEC_STMT,
    EXPR_ADD,
    EXPR_AND,
    EXPR_EQ,
    EXPR_MUL,
    EXPR_OR,
    EXPR_REL,
    FACTOR,
    FACTOR_PREFIX,
    FUNCTION_BLOCK,
    FUNCTION_CALL,
    FUNCTION_DEC_STMT,
    MULTI_STMT,
    MULTI_STMT_NULLABLE,
};

struct Token {
    TokenType type;
    std::string value;
    int line; // Optioneel: om te weten op welke regel het token zich bevond
};
