//
// Created by arnok on 19/11/2024.
//

#include "LALRParser.h"
#include "stack"
#include <iostream>
#include <cassert>
#include <utility>

ParseTree::ParseTree::~ParseTree() {
    for (auto child : children){
        delete child;
    }
}

void LALRParser::setTable(const LRTable &table) {
    LALRParser::table = table;
}


bool LALRParser::parse(const std::vector<Token> &tokens, ParseTree &parseTree) {
    std::stack<ParseFrame> stack;
    int tokenIndex = 0; // incremented after consuming an input token

    Token token = tokens[0];
    LRTable::Action action;

    while (action.actionType != LRTable::ActionType::ACCEPT){
        State currentState = stack.empty() ? 0 : stack.top().state;
        action = table.getAction(currentState, token.type);

        if (action.actionType == LRTable::ActionType::SHIFT){
            tokenIndex++;

            currentState = action.getShift();
            stack.emplace(currentState, ParseTree(Symbol::token(token)));

            token = tokens[tokenIndex];
        } else if (action.actionType == LRTable::ActionType::REDUCE){
            std::tuple<VariableType, size_t> rule = action.getReduction();
            VariableType ruleVar = std::get<0>(rule);
            size_t ruleSize = std::get<1>(rule);

            std::vector<ParseTree*> children(ruleSize);
            for (int i = 0; i < ruleSize; ++i){
                children.insert(children.begin() + ruleSize-i-1, stack.top().node);
                stack.pop();
            }

            ParseTree newNode(Symbol::variable(ruleVar), children);
            stack.emplace(table.getGoto(stack.top().state, ruleVar), newNode);

        } else {
            std::cerr << "Parser error: non-existing action or empty entry." << std::endl;
            return false;
        }
    }
    parseTree = *stack.top().node;
    return true;
}

Symbol Symbol::token(const Token &t) {
    return Symbol(SymbolType::TOKEN, t);
}

Symbol Symbol::variable(VariableType v) {
    return Symbol(SymbolType::VARIABLE, v);
}

ParseFrame::ParseFrame(State state, ParseTree* node) : state(state), node(node) {}
