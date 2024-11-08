//
// Created by joachimverleysen on 11/8/24.
//

#include "Lexer.h"

std::vector<Token> Lexer::tokenize() {
     std::vector<Token> tokens;

        while (pos < input.size()) {
            char currentChar = input[pos];

            if (std::isspace(currentChar)) {
                // Skip whitespaces
                if (currentChar == '\n') line++;
                pos++;
                continue;
            }

            if (std::isdigit(currentChar)) {
                // Process numbers
                tokens.push_back(processNumber());
            } else if (std::isalpha(currentChar) || currentChar == '_' || currentChar == '-' || currentChar == '.') {
                // Process identifiers and keywords
                tokens.push_back(processIdentifierOrKeyword());
            } else if (currentChar == '"') {
                // Process strings
                tokens.push_back(processString());
            } else if (currentChar == '+' || currentChar == '-' || currentChar == '*' || currentChar == '/') {
                // Process operators
                tokens.push_back(processOperator());
            } else {
                // Handle invalid characters or delimiters
                tokens.push_back(processDelimiter());
            }
        }
        tokens.push_back({TokenType::END, "", line});
        return tokens;
}

Token Lexer::processNumber() {
    std::string value;
        while (pos < input.size() && std::isdigit(input[pos])) {
            value += input[pos++];
        }
        return {TokenType::NUMBER, value, line};
}

Token Lexer::processIdentifierOrKeyword() {
    std::string value;
        while (pos < input.size() && (std::isalnum(input[pos])
        || input[pos] == '_' || input[pos] == '.' || input[pos] == '-')) {
            value += input[pos++];
        }

        // Check if it's a keyword (could be expanded with your own set of keywords)
        if (value == "make" || value == "if") {
            return {TokenType::KEYWORD, value, line};
        } else {
            return {TokenType::IDENTIFIER, value, line};
        }
}

Token Lexer::processString() {
    std::string value;
        pos++; // Skip the opening quote
        while (pos < input.size() && input[pos] != '"') {
            value += input[pos++];
        }
        pos++; // Skip the closing quote
        return {TokenType::STRING, value, line};
}

Token Lexer::processOperator() {
    std::string value(1, input[pos]);
        pos++;
        return {TokenType::OPERATOR, value, line};
}

Token Lexer::processDelimiter() {
    std::string value(1, input[pos]);
        pos++;
        return {TokenType::DELIMITER, value, line};
}
