//
// Created by joachimverleysen on 11/8/24.
//

#include "Lexer.h"

std::vector<Token> Lexer::tokenize() {
        while (pos < input.size()) {
            char currentChar = input[pos];

            if (std::isspace(currentChar)) {
                // Skip whitespaces
                if (currentChar == '\n') line++;
                pos++;
                continue;
            }

            if (std::isdigit(currentChar)) {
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
            throw std::invalid_argument("Invalid character on line: " + std::to_string(line) + ", cannot procces character: " + currentChar);
        }
        tokens_.push_back({TokenType::END_OF_INPUT, "", line});
        return tokens_;
}

void Lexer::processNumber() {
    std::string value;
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
    while (pos < input.size() && input[pos] != '"') {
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
        for (int i = 0; i < op.first.length(); ++i) {
            if (input[pos + i] != op.first[i]) {
                matched = false;
                break;
            }
            value += input[pos+i];

        }
        if (matched && op.first.length() > value.length()) {
            type = op.second;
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

            {"true", TokenType::KEYWORD_TRUE},
            {"false", TokenType::KEYWORD_FALSE},
    };

    fixedTokenMap = {
            {"=", TokenType::OPERATOR_EQUAL},
            {"==", TokenType::OPERATOR_EQUALS},
            {"!=", TokenType::OPERATOR_NOT_EQUALS},
            {"!", TokenType::OPERATOR_NOT},
            {">", TokenType::OPERATOR_GREATER},
            {"<", TokenType::OPERATOR_LESSER},

            {"+", TokenType::OPERATOR_PLUS},
            {"-", TokenType::OPERATOR_MINUS},
            {"*", TokenType::OPERATOR_MULTIPLY},
            {"*", TokenType::OPERATOR_DIVIDE},

            {";", TokenType::DELIMITER},
            {"(", TokenType::LEFT_PAREN},
            {")", TokenType::RIGHT_PAREN},
            {"{", TokenType::LEFT_BRACE},
            {"}", TokenType::RIGHT_BRACE},
            {",", TokenType::COMMA},
    };
}

