//
// Created by joachimverleysen on 11/8/24.
//

#ifndef MB_PROJECT_LEXER_H
#define MB_PROJECT_LEXER_H
#include <iostream>
#include <vector>
#include <regex>
#include <set>


class Token;
enum class TokenType;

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

    bool charEquals(size_t index, char c);

    void proccesComment();
};


#endif //MB_PROJECT_LEXER_H
