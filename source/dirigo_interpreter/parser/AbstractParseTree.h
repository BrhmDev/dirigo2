//
// Created by arnok on 5/12/2024.
//

#ifndef MB_PROJECT_ABSTRACTPARSETREE_H
#define MB_PROJECT_ABSTRACTPARSETREE_H

#include "Symbol.h"
#include <vector>
#include <memory>

class ParseTree {
protected:
    Symbol content;
    std::vector<ParseTree*> children;

public:
    explicit ParseTree(const Symbol& symbol) : content(symbol) {}

    virtual ~ParseTree() = default;

    virtual void addChild(std::unique_ptr<ParseTree> child) = 0;
    virtual const std::vector<std::unique_ptr<ParseTree>>& getChildren() const = 0;
    virtual void print(int depth = 0) const = 0;

    [[nodiscard]] Symbol getContent() const;
};

class ParseTreeFactory {
public:
    virtual ParseTree* createLeaf(const Symbol& symbol) = 0;

    virtual ParseTree* createInternal(const Symbol& symbol, const std::vector<ParseTree*>& children) = 0;
};


#endif //MB_PROJECT_ABSTRACTPARSETREE_H
