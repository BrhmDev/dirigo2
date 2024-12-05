//
// Created by arnok on 5/12/2024.
//

#ifndef MB_PROJECT_AST_H
#define MB_PROJECT_AST_H

#include "Symbol.h"
#include <utility>
#include <vector>


enum class Label {
    STMT_MULTI,
    STMT,
    STMT_DEC,
    STMT_ASSIGN,

    EXPR,
    EPXR_ADD,
};

class ASTNode {

public:
    Label label;
    std::vector<ASTNode*> children;
    Token* token;

    explicit ASTNode(Label label);
    void addChild(ASTNode* child);
    [[nodiscard]] bool hasToken() const;
    void print() const;
};


#endif //MB_PROJECT_AST_H
