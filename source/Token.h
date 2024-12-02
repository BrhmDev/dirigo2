//
// Created by goeie on 11/18/2024.
//

#include <string>

#ifndef MB_PROJECT_TOKEN_H
#define MB_PROJECT_TOKEN_H

#endif //MB_PROJECT_TOKEN_H

enum class TokenType {
    KEYWORD_IF,
    KEYWORD_ELSE,
    KEYWORD_FOR,
    KEYWORD_SET,
    KEYWORD_END,

    IDENTIFIER,
    NUMBER,
    STRING,
    LEFT_PAREN,
    RIGHT_PAREN,
    ARG_SEPARATOR,

    OPERATOR_EQUAL,
    OPERATOR_EQUALS,
    OPERATOR_NOT,
    OPERATOR_GREATER,
    OPERATOR_LESSER,

    OPERATOR_PLUS,
    OPERATOR_MINUS,
    OPERATOR_MULTIPLY,
    OPERATOR_DIVIDE,

    DELIMITER,
    END,
    END_OF_INPUT,
};

enum class VariableType {

};

struct Token {
    TokenType type;
    std::string value;
    int line; // Optioneel: om te weten op welke regel het token zich bevond
};
