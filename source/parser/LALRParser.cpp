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
    std::stack<ParseTreeNode*> nodeStack;
    int currentState = 0;
    int tokenIndex = 0;
    stateStack.push(currentState);
    return false;
}
