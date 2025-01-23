#include "Lexer.h"
#include "Token.h"

using namespace TokenMap;

std::vector<Token> Lexer::tokenize() {
        while (pos < input.size()) {
            const char currentChar = input[pos];

            if (std::isspace(currentChar)) {
                // Skip whitespaces
                if (currentChar == '\n') line++;
                pos++;
                continue;
            }

            if (currentChar == '/' && charEquals(pos + 1, '/')) {
                proccesComment();
                continue;
            }

            if (std::isdigit(currentChar) || (pos + 1 < input.size() && currentChar == '-' && std::isdigit(input[pos + 1]))) {
                processNumber();
                continue;
            }
            if (currentChar == '"') {
                processString();
                continue;
            }
            if (std::isalpha(currentChar) || currentChar == '_' || currentChar == '.') {
                processIdentifierOrKeyword();
                continue;
            }
            {
                // Process remaining fixed tokens
                if (processFixedToken()) continue;
            }
            throw std::invalid_argument("Invalid character at line " + std::to_string(line) + ": " + "cannot process character " + currentChar);
        }
        tokens_.push_back({TokenType::END_OF_INPUT, "", line, pos, pos});
        return tokens_;
}

bool Lexer::charEquals(const size_t index, char c) const {
    return index < input.size() && input[index] == c;
}

void Lexer::processNumber() {
    std::string value;
    size_t startPos = pos;
    if (input[pos] == '-') {
        value += input[pos++];
    }
    while (pos < input.size() && std::isdigit(input[pos])) {
        value += input[pos++];
    }
    tokens_.emplace_back(TokenType::NUMBER, value, line, startPos, pos-1);
}

void Lexer::processIdentifierOrKeyword() {
    std::string value;
    size_t startPos = pos;
    while (pos < input.size() && (std::isalnum(input[pos])
    || input[pos] == '_' || input[pos] == '.')) {
        value += input[pos++];
    }

    if (keywordMap.contains(value)) {
        tokens_.emplace_back(keywordMap[value], value, line, startPos, pos-1);
    } else {
        tokens_.emplace_back(TokenType::IDENTIFIER, value, line, startPos, pos-1);
    }
}

void Lexer::processString() {
    std::string value;
    size_t startPos = pos;
    pos++; // Skip the opening quote
    while (input[pos] != '"') {
        if (pos >= input.size() || input[pos] == '\n') {
            throw std::invalid_argument("Syntax error at line " + std::to_string(line) + ": missing terminating \" character");
        }
        if (input[pos] == '\\' && input[pos+1] == 'n'){
            value += '\n';
            pos += 2;
            continue;
        }
        value += input[pos++];
    }
    pos++; // Skip the closing quote
    tokens_.emplace_back(TokenType::STRING, value, line, startPos, pos-1);
}

bool Lexer::processFixedToken() {
    std::string value;
    size_t startPos = pos;
    auto type = TokenType::END_OF_INPUT;
    for (const auto &op : fixedTokenMap) {
        bool matched = true;
        if (op.first.length() <= value.length()) continue;
        for (int i = 0; i < op.first.length(); ++i) {
            if (input[pos + i] != op.first[i]) {
                matched = false;
                break;
            }
        }
        if (matched) {
            type = op.second;
            value = op.first;
        }
    }
    if (type != TokenType::END_OF_INPUT) {
        pos += value.length();
        tokens_.emplace_back(type, value, line, startPos, pos-1);
    }
    return type != TokenType::END_OF_INPUT;
}


Lexer::Lexer(std::string sourceCode) : input(std::move(sourceCode)), pos(0), line(1) {}

void Lexer::proccesComment() {
    while (pos < input.size() && input[pos] != '\n') {
        pos++;
    }
}
