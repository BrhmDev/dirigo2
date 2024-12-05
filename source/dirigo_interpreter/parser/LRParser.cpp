//
// Created by arnok on 19/11/2024.
//

#include "LRParser.h"
#include "stack"
#include <iostream>
#include <fstream>
#include <filesystem>

extern void OnReduce(size_t production, const std::vector<ParseFrame*>& frames, ParseFrame* resultFrame);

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
            stack.push(ParseFrame(action.getShift(), Symbol::token(token), new ASTNode(&token)));
            token = tokens[++tokenIndex];
        } else if (action.actionType == LRTable::ActionType::REDUCE){
            auto reduction = action.getReduction(table);
            std::vector<ParseFrame*> reduced;
            for (int i = 0; i < reduction.getSize(); ++i){
                reduced.push_back(&stack.top());
                stack.pop();
            }
            VariableType v = reduction.getVariable();
            auto newFrame = ParseFrame(table.getGoto(stack.top().state, v), Symbol::variable(v));
            OnReduce(action.getReductionIdx(), reduced,&newFrame);
            stack.push(newFrame);
        } else if (action.actionType == LRTable::ActionType::ACCEPT) {
            return true;
        } else {
            std::cerr << std::to_string(token.line) + ": " + token.value << std::endl;
            return false;
        }
    }
}

ASTNode *LRParser::createNode(Label label, ASTNode *n1, ASTNode *n2, ASTNode *n3, ASTNode *n4) {
    return nullptr;
}
