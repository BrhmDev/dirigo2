//
// Created by arnok on 19/11/2024.
//

#include "LRParser.h"
#include "stack"
#include <iostream>
#include <fstream>
#include <filesystem>

void LRParser::setTable(const LRTable &table) {
    LRParser::table = table;
}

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
            stack.push(ParseFrame(action.getShift(), Symbol::token(token)));
            token = tokens[++tokenIndex];
        } else if (action.actionType == LRTable::ActionType::REDUCE){
            std::tuple<VariableType, size_t> rule = action.getReduction();

            for (int i = 0; i < std::get<1>(rule); ++i){
                stack.pop();
            }
            VariableType v = std::get<0>(rule);
            stack.push(ParseFrame(table.getGoto(stack.top().state, v), Symbol::variable(v)));
        } else if (action.actionType == LRTable::ActionType::ACCEPT) {
            return true;
        } else {
            std::cerr << std::to_string(token.line) + ": " + token.value << std::endl;
            return false;
        }
    }
}

AST *LRParser::createNode(VariableType v, AST *n1, AST *n2, AST *n3, AST *n4) {

    return nullptr;
}
