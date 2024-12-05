//
// Created by arnok on 5/12/2024.
//

#include "AST.h"

ParseTree *ASTFactory::createLeaf(const Symbol &symbol) {
    return new AST(symbol);
}

ParseTree *ASTFactory::createInternal(const Symbol &symbol, const std::vector<ParseTree *> &children) {
    return nullptr;
}