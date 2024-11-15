//
// Created by joachimverleysen on 11/8/24.
//

#ifndef MB_PROJECT_LEXER_H
#define MB_PROJECT_LEXER_H
#include <iostream>
#include <vector>
#include <regex>
#include <set>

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
    INVALID
};

struct Token {
    TokenType type;
    std::string value;
    int line; // Optioneel: om te weten op welke regel het token zich bevond
};

class Lexer {
    private:
    std::vector<Token> tokens_;
    std::string input;
    size_t pos;
    int line;

    std::map<std::string, TokenType> keywordMap;

    std::map<std::string, TokenType> fixedTokenMap; // map of tokens that have a fixed value
public:
    explicit Lexer(const std::string &sourceCode);

    std::vector<Token> tokenize();

private:
    void processNumber();
    void processIdentifierOrKeyword();
    void processString();

    bool processFixedToken();
};


#endif //MB_PROJECT_LEXER_H
