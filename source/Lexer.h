//
// Created by joachimverleysen on 11/8/24.
//

#ifndef MB_PROJECT_LEXER_H
#define MB_PROJECT_LEXER_H
#include <iostream>
#include <vector>
#include <regex>

enum class TokenType {
    KEYWORD, IDENTIFIER, NUMBER, STRING, OPERATOR, DELIMITER, FUNCTION_CALL, COMMENT, END, INVALID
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

    std::regex keywordRegex{R"(\b(if|for|endif|endfor|make|copy|move|delete)\b)"};
    std::regex functionRegex{R"((move|copy|delete))"};

public:
    Lexer(const std::string &sourceCode)
        : input(sourceCode), pos(0), line(1) {}

    std::vector<Token> tokenize();

private:
    Token processNumber();
    Token processIdentifierOrKeyword();
    Token processString();
    Token processOperator();
    Token processDelimiter();
    Token processFunctionCall(Token identifier);

};


#endif //MB_PROJECT_LEXER_H
