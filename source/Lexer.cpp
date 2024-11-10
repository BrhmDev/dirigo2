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
            } else if (std::isalpha(currentChar) || currentChar == '_' || currentChar == '.') {
                // Process identifiers and keywords
                Token identifier = processIdentifierOrKeyword();
                if (input[pos] == '(') {
                    tokens.push_back(processFunctionCall(Token()));
                }
                else {
                    tokens.push_back(identifier);
                }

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
        tokens_ = tokens;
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
        || input[pos] == '_' || input[pos] == '.')) {
            value += input[pos++];
        }


        if (std::regex_match(value, keywordRegex)) {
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

Token Lexer::processFunctionCall(Token identifier) {
    // To be implemented
    // Process arguments...
    return Token{};
}

