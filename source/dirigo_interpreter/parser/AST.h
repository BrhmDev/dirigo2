//
// Created by arnok on 5/12/2024.
//

#ifndef MB_PROJECT_AST_H
#define MB_PROJECT_AST_H

#include "AbstractParseTree.h"
#include <vector>

class AST : public ParseTree{
    std::vector<ParseTree*> children;

public:
    explicit AST(const Symbol& symbol) : ParseTree(symbol) {}
    void addChild(ParseTree* child) override;
    void print() const override;
};

class ASTFactory : public ParseTreeFactory {
public:
    ParseTree* createLeaf(const Symbol &symbol) override;

    ParseTree* createInternal(const Symbol& symbol, const std::vector<ParseTree*>& children) override;
};


#endif //MB_PROJECT_AST_H
