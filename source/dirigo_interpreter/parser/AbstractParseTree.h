//
// Created by arnok on 5/12/2024.
//

#ifndef MB_PROJECT_ABSTRACTPARSETREE_H
#define MB_PROJECT_ABSTRACTPARSETREE_H

#include "Symbol.h"
#include <vector>

class ParseTree {
protected:
    Symbol content;

public:
    explicit ParseTree(Symbol  symbol) : content(std::move(symbol)) {}

    virtual ~ParseTree() = default;

    virtual void addChild(ParseTree* child) = 0;
    virtual void print() const = 0;

    [[nodiscard]] Symbol getContent() const;
};

class ParseTreeFactory {
public:
    virtual ParseTree* createLeaf(const Symbol& symbol) = 0;

    virtual ParseTree* createInternal(const Symbol& symbol, const std::vector<ParseTree*>& children) = 0;
};


#endif //MB_PROJECT_ABSTRACTPARSETREE_H
