//
// Created by arnok on 5/12/2024.
//

#ifndef MB_PROJECT_AST_H
#define MB_PROJECT_AST_H

#include "Symbol.h"
#include <utility>
#include <vector>

class AST{
    Symbol content;
    std::vector<AST*> children;

public:
    explicit AST(Symbol  symbol) : content(std::move(symbol)) {}
    void addChild(AST* child);
    void print() const;
};


#endif //MB_PROJECT_AST_H
