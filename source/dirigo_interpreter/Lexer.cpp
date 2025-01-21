//
// Created by joachimverleysen on 11/8/24.
//

#include "Lexer.h"
#include "Token.h"

std::vector<Token> Lexer::tokenize() {
        while (pos < input.size()) {
            char currentChar = input[pos];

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
                bool found = processFixedToken();
                if (found) continue;
            }
            throw std::invalid_argument("Invalid character at line " + std::to_string(line) + ": " + "cannot process character " + currentChar);
        }
        tokens_.push_back({TokenType::END_OF_INPUT, "", line});
        return tokens_;
}

bool Lexer::charEquals(size_t index, char c) {
    return index < input.size() && input[index] == c;
}

void Lexer::processNumber() {
    std::string value;
    if (input[pos] == '-') {
        value += input[pos++];
    }
    while (pos < input.size() && std::isdigit(input[pos])) {
        value += input[pos++];
    }
    tokens_.emplace_back(TokenType::NUMBER, value, line);
}

void Lexer::processIdentifierOrKeyword() {
    std::string value;
    while (pos < input.size() && (std::isalnum(input[pos])
    || input[pos] == '_' || input[pos] == '.')) {
        value += input[pos++];
    }

    if (keywordMap.contains(value)) {
        tokens_.emplace_back(keywordMap[value], value, line);
    } else {
        tokens_.emplace_back(TokenType::IDENTIFIER, value, line);
    }
}

void Lexer::processString() {
    std::string value;
    pos++; // Skip the opening quote
    while (input[pos] != '"') {
        if (pos >= input.size() || input[pos] == '\n') {
            throw std::invalid_argument("Syntax error at line " + std::to_string(line) + ": missing terminating \" character");
        }
        value += input[pos++];
    }
    pos++; // Skip the closing quote
    tokens_.emplace_back(TokenType::STRING, value, line);
}

bool Lexer::processFixedToken() {
    std::string value;
    TokenType type = TokenType::END_OF_INPUT;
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
        tokens_.emplace_back(type, value, line);
    }
    return type != TokenType::END_OF_INPUT;
}


Lexer::Lexer(const std::string &sourceCode)
        : input(sourceCode), pos(0), line(1) {

    keywordMap = {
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

    fixedTokenMap = {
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

void Lexer::proccesComment() {
    while (pos < input.size() && input[pos] != '\n') {
        pos++;
    }
}
