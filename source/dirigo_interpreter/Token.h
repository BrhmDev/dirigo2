#ifndef MB_PROJECT_TOKEN_H
#define MB_PROJECT_TOKEN_H

#include <string>
#include <map>

enum class TokenType {
    COMMA,
    DELIMITER,
    END_OF_INPUT,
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
};

enum class VariableType {
    ARG_LIST,
    ASSIGN_STMT,
    DEC_STMT,
    EXPR,
    EXPR_ADD,
    EXPR_AND,
    EXPR_EQ,
    EXPR_MUL,
    EXPR_OR,
    EXPR_REL,
    FACTOR,
    FACTOR_PREFIX,
    FOR_STMT,
    FUNCTION_CALL,
    FUNCTION_DEC_STMT,
    IDENTIFIER_LIST,
    IF_STMT,
    MULTI_STMT,
    PROGRAM,
    RETURN_STMT,
    STMT,
    STMT_BLOCK,
    WHILE_STMT,
};

namespace TokenMap {
    static std::map<std::string, TokenType> keywordMap = {
        {"if", TokenType::KEYWORD_IF},
        {"else", TokenType::KEYWORD_ELSE},
        {"for", TokenType::KEYWORD_FOR},
        {"while", TokenType::KEYWORD_WHILE},
        {"set", TokenType::KEYWORD_SET},
        {"in", TokenType::KEYWORD_IN},
        {"func", TokenType::KEYWORD_FUNCTION},

        {"true", TokenType::KEYWORD_TRUE},
        {"false", TokenType::KEYWORD_FALSE},
        {"return", TokenType::KEYWORD_RETURN},
    };

    static std::map<std::string, TokenType> fixedTokenMap = {
        {"=", TokenType::OPERATOR_EQUAL},
        {"==", TokenType::OPERATOR_EQUALS},
        {"!=", TokenType::OPERATOR_NOT_EQUALS},
        {"!", TokenType::OPERATOR_NOT},
        {">", TokenType::OPERATOR_GREATER},
        {"<", TokenType::OPERATOR_LESSER},

        {"&&", TokenType::OPERATOR_AND},
        {"||", TokenType::OPERATOR_OR},

        {"+", TokenType::OPERATOR_PLUS},
        {"-", TokenType::OPERATOR_MINUS},
        {"*", TokenType::OPERATOR_MULTIPLY},
        {"/", TokenType::OPERATOR_DIVIDE},

        {";", TokenType::DELIMITER},
        {"(", TokenType::LEFT_PAREN},
        {")", TokenType::RIGHT_PAREN},
        {"{", TokenType::LEFT_BRACE},
        {"}", TokenType::RIGHT_BRACE},
        {",", TokenType::COMMA},
    };
}

struct Token {
    TokenType type;
    std::string value;
    int line; // Optioneel: om te weten op welke regel het token zich bevond
    size_t startPos;
    size_t endPos;
};

#endif //MB_PROJECT_TOKEN_H
