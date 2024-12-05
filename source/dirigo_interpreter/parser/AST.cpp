//
// Created by arnok on 5/12/2024.
//

#include "AST.h"
#include <iostream>

ParseTree *ASTFactory::createLeaf(const Symbol &symbol) {
    return new AST(symbol);
}

ParseTree *ASTFactory::createInternal(const Symbol &symbol, const std::vector<ParseTree*> &children) {
    return nullptr;
}

void AST::addChild(ParseTree *child) {
    children.push_back(child);
}

void AST::print() const {}
