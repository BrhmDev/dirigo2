#ifndef MB_PROJECT_LEXER_H
#define MB_PROJECT_LEXER_H

#include <vector>
#include <regex>

class Token;
enum class TokenType;

class Lexer {
public:
    explicit Lexer();

    std::vector<Token> tokenize(const std::string& content);

private:
    std::vector<Token> tokens_;
    std::string input;
    size_t pos;
    int line;

    void processNumber();
    void processIdentifierOrKeyword();
    void processString();

    bool processFixedToken();

    bool charEquals(size_t index, char c) const;

    void proccesComment();
};

#endif //MB_PROJECT_LEXER_H
