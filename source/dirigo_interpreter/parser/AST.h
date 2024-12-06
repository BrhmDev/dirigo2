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
    EXPR_AND,
    EXPR_OR,
    EXPR_EQ,
    EXPR_REL,
    EXPR_ADD,
    EXPR_MUL
};

class ASTNode {

public:
    std::variant<Label, Token*> content;
    std::vector<ASTNode*> children;

    explicit ASTNode(Label label);
    explicit ASTNode(Token* token);
    void addChild(ASTNode* child);
    [[nodiscard]] bool hasToken() const;
    void print() const;
};


#endif //MB_PROJECT_AST_H
