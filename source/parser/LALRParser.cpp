//
// Created by arnok on 19/11/2024.
//

#include "LALRParser.h"
#include "stack"
#include <iostream>
#include <cassert>

ParseTreeNode::ParseTreeNode::~ParseTreeNode() {
    for (auto child : children){
        delete child;
    }
}

void LALRParser::setTable(const LRTable &table) {
    LALRParser::table = table;
}


bool LALRParser::parse(const std::vector<Token> &tokens, const ParseTree &parseTree) {
    std::stack<ParseFrame> stack;
    int tokenIndex = 0; // incremented after consuming an input token

    Symbol symbol = Symbol::token(tokens[0]);
    LRTable::Action action;

    while (action.actionType != LRTable::ActionType::ACCEPT){
        State currentState = stack.empty() ? 0 : stack.top().state;
        action = table.getAction(currentState, tokens[tokenIndex].type);

        if (action.actionType == LRTable::ActionType::SHIFT){
            tokenIndex++;

            currentState = action.getShift();
            stack.push(ParseFrame(currentState, symbol));
            if (tokens.size() <= tokenIndex){
                // err
                return false;
            } else {
                symbol = Symbol::token(tokens[tokenIndex]);
            }
        } else if (action.actionType == LRTable::ActionType::REDUCE){
            std::tuple<VariableType, size_t> rule = action.getReduction();

            for (int i = 0; i < std::get<1>(rule); ++i){
                stack.pop();
            }
            VariableType v = std::get<0>(rule);
            stack.push(ParseFrame(table.getGoto(stack.top().state, v), Symbol::variable(v)));
        }else{
            std::cerr << "Parser error: non-existing action or empty entry." << std::endl;
            return false;
        }
    }
    return true;
}

Symbol Symbol::token(const Token &t) {
    return Symbol(SymbolType::TOKEN, t);
}

Symbol Symbol::variable(VariableType v) {
    return Symbol(SymbolType::VARIABLE, v);
}
