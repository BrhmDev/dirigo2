//
// Created by arnok on 19/11/2024.
//

#include "LRParser.h"
#include "stack"
#include <iostream>
#include <fstream>
#include <filesystem>

void LRParser::loadTableFromFile(const std::filesystem::path& filePath) {
    std::ifstream inputFileStream;
    inputFileStream.open(filePath, std::ios::in|std::ios::binary);
    table = LRTable::load(inputFileStream);
    inputFileStream.close();
}


bool LRParser::parse(const std::vector<Token> &tokens) {
    std::stack<ParseFrame> stack;
    stack.push(ParseFrame {0, Symbol {SymbolType::TOKEN, {}}});
    int tokenIndex = 0; // incremented after consuming an input token

    Token token = tokens[0];
    LRTable::Action action;

    while (true){
        State currentState = stack.top().state;
        action = table.getAction(currentState, token.type);

        if (action.actionType == LRTable::ActionType::SHIFT){
            auto newFrame = ParseFrame(action.getShift(), Symbol::token(token), new ASTNode(&token));
            OnShift(&newFrame.node, token);
            stack.push(newFrame);
            token = tokens[++tokenIndex];
        } else if (action.actionType == LRTable::ActionType::REDUCE){
            auto reduction = action.getReduction(table);
            std::vector<ParseFrame> reduced(reduction.getSize());
            for (int i = 0; i < reduction.getSize(); ++i){
                reduced[reduction.getSize() - i - 1] = stack.top();
                stack.pop();
            }
            VariableType v = reduction.getVariable();
            auto newFrame = ParseFrame(table.getGoto(stack.top().state, v), Symbol::variable(v));
            OnReduce(action.getReductionIdx(), reduced,&newFrame);
            stack.push(newFrame);
        } else if (action.actionType == LRTable::ActionType::ACCEPT) {
            return true;
        } else {
            size_t column = 0;
            std::string lineNumber = "Syntax error at line " + std::to_string(token.line) + ": ";
            std::stringstream message;
            message << std::endl << lineNumber;
            for (int i = 0; i < tokens.size(); ++i){
                if (tokens[i].line == token.line){
                    message << tokens[i].value;
                    if (i <= tokenIndex){
                        column += tokens[i].value.size();
                    }
                } else if (tokens[i].line > token.line) {break;}
            }
            message << std::endl;
            for (int i = 0; i < lineNumber.size(); ++i){
                message << " ";
            }
            for (int i = 0; i < column-1; ++i){
                message << "~";
            }
            message << "^" << std::endl
                    << "Expected: ";
            LRTable::Entry entry = table.getEntries()[currentState];
            int expectedAmount = 0;
            for (int i = 0; i < table.nrOfActions; ++i){
                if (entry.action(i).actionType != LRTable::ActionType::NONE) {
                    auto expectedTokenType = static_cast<TokenType>(i);
                    for (const auto &valueToType : TokenMap::fixedTokenMap) {
                        if (valueToType.second == expectedTokenType) {
                            if (expectedAmount != 0){
                              message << ", ";
                            }
                            message << "'" << valueToType.first << "'";
                            ++expectedAmount;
                        }
                    }
                }
            }
            throw std::runtime_error(message.str());
        }
    }
}

void LRParser::OnShift(ASTNode** result, Token& token) {
    *result = new ASTNode(new Token(token.type, token.value, token.line)); // maybe make lexer return pointers to tokens?
}

ASTNode *LRParser::createNode(Label label, ASTNode *n1, ASTNode *n2, ASTNode *n3, ASTNode *n4) {
    std::vector<ASTNode*> children;
    if (n1 != nullptr) children.push_back(n1);
    if (n2 != nullptr) children.push_back(n2);
    if (n3 != nullptr) children.push_back(n3);
    if (n4 != nullptr) children.push_back(n4);
    return new ASTNode(label, children);
}

Expression* LRParser::createExpression(Expression::Types type) {
    return new Expression{};
}

Statement* LRParser::createIfStatement(Expression* condition, MultiStatement* ifBody, MultiStatement* elseBody) {
    return new IfStatement{condition, ifBody, elseBody};
}

MultiStatement* LRParser::createMultiStatement(Statement* child) {
    return new MultiStatement({child});
}

ASTNode *LRParser::addNodeToFront(ASTNode *parent, ASTNode *child) {
    parent->children.resize(parent->children.size() + 1);
    for (size_t i = parent->children.size() - 1; i > 0; --i) {
        parent->children[i] = parent->children[i - 1];
    }
    parent->children[0] = child;
    return parent;
}

ASTNode *LRParser::addNodeToBack(ASTNode *parent, ASTNode *child) {
    parent->children.push_back(child);
    return parent;
}

void LRParser::saveAST(ASTNode *pNode) {
    parsedAST = pNode;
}

ASTNode *LRParser::getAST() {
    return parsedAST;
}
