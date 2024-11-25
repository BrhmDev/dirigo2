//
// Created by arnok on 19/11/2024.
//

#include "LALRParser.h"
#include "stack"

ParseTreeNode::ParseTreeNode::~ParseTreeNode() {
    for (auto child : children){
        delete child;
    }
}

void LALRParser::setTable(const LRTable &table) {
    LALRParser::table = table;
}


bool LALRParser::parse(const std::vector<Token> &tokens, const ParseTree &parseTree) {
    std::stack<int> stateStack;
    std::stack<int> mainStack;
    int currentState = 0;
    int tokenIndex = 0; // incremented after consuming an input token
    stateStack.push(currentState);

    int symbol = (int) tokens[tokenIndex].type;
    LRTable::Action entry = table.getAction(currentState, symbol);

    while (entry.actionType != LRTable::ActionType::ACCEPT){
        tokenIndex++;
        if (entry.actionType == LRTable::ActionType::SHIFT){
            mainStack.push(symbol);
            currentState = entry.getShift();
            stateStack.push(currentState);
            entry = table.getAction(currentState, (int) tokens[tokenIndex].type);
        }else if (entry.actionType == LRTable::ActionType::REDUCE){
            // reduction
        }else{
            // ERROR
        }
    }
    return false;
}
