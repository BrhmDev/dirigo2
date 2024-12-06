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
    STMT_FUNCTION_DEC,

    FUNCTION_CALL,

    EXPR,
    EXPR_AND,
    EXPR_OR,
    EXPR_EQ,
    EXPR_REL,
    EXPR_ADD,
    EXPR_MUL,


    TOKEN,
};

class ASTNode {

public:
    Label label;
    Token* token;
    std::vector<ASTNode*> children;

    ASTNode(Label label, const std::vector<ASTNode *> &children);

    explicit ASTNode(Label label);
    explicit ASTNode(Token* token);
    void addChild(ASTNode* child);
    [[nodiscard]] bool hasToken() const;
    void print() const;
};


#endif //MB_PROJECT_AST_H
