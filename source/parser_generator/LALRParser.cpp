//
// Created by arnok on 19/11/2024.
//

#include "LALRParser.h"
#include "stack"
#include <iostream>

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
        if (entry.actionType == LRTable::ActionType::SHIFT){
            tokenIndex++;
            mainStack.push(symbol);
            currentState = entry.getShift();
            stateStack.push(currentState);
            if (tokens.size() > tokenIndex){
                symbol = (int) tokens[tokenIndex].type;
            }else{
                symbol = -1;
            }
        }else if (entry.actionType == LRTable::ActionType::REDUCE){
            std::tuple<Variable, size_t> rule = entry.getReduction();
            for (int i = 0; i < std::get<1>(rule); ++i){
                mainStack.pop(); stateStack.pop();
            }
            Variable ruleHead = std::get<1>(rule);
            mainStack.push(ruleHead);
            currentState = table.getGoto(stateStack.top(), ruleHead);
            stateStack.push(currentState);
        }else{
            std::cerr << "Parser error: non-existing action or empty entry." << std::endl;
            return false;
        }
        entry = table.getAction(currentState, symbol);
    }
    return true;
}
