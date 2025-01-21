//
// Created by arnok on 5/12/2024.
//

#ifndef MB_PROJECT_AST_H
#define MB_PROJECT_AST_H

#include <utility>
#include <vector>
#include "Token.h"


enum class Label {
    STMT_MULTI, //0
    STMT, //1
    STMT_DEC, //2
    STMT_ASSIGN, //3
    STMT_FUNCTION_DEC, //4
    STMT_RETURN, //5
    STMT_FUNCTION_CALL, //6
    STMT_IF, //7
    STMT_FOR, //8
    STMT_WHILE, //9

    FUNCTION_CALL, //10

    EXPR, //11
    EXPR_AND, //12
    EXPR_OR, //13
    EXPR_EQUALS, //14
    EXPR_NOT_EQUALS, //15
    EXPR_GREATER, //16
    EXPR_LESSER, //17
    EXPR_ADD, //18
    EXPR_SUB, //19
    EXPR_MUL, //20
    EXPR_DIV, //21
    EXPR_NEGATIVE, //22
    EXPR_NOT, //23

    NUMBER, //24
    IDENTIFIER, //25
    TRUE, //26
    FALSE, //27
    STRING, //28

    ARG_LIST, //29

    TOKEN, //30
};

class ASTNode {

public:
    Label label;
    Token* token = nullptr;
    std::vector<ASTNode*> children;

    virtual ~ASTNode() = default;
    void addChild(ASTNode* child);
    [[nodiscard]] bool hasToken() const;
    void print(int depth = 0) const;

protected:
    explicit ASTNode(Label label);
    ASTNode(Label label, const std::vector<ASTNode *> &children);
};

class ASTNode_STMT_MULTI final : public ASTNode {
public:
    explicit ASTNode_STMT_MULTI(const std::vector<ASTNode*> &children);
};

class ASTNode_STMT final : public ASTNode {
public:
    explicit ASTNode_STMT(const std::vector<ASTNode*> &children);
};

class ASTNode_STMT_DEC final: public ASTNode {
public:
    explicit ASTNode_STMT_DEC(const std::vector<ASTNode*> &children);
};

class ASTNode_STMT_ASSIGN final: public ASTNode {
public:
    explicit ASTNode_STMT_ASSIGN(const std::vector<ASTNode*> &children);
};

class ASTNode_STMT_FUNCTION_DEC final: public ASTNode {
public:
    explicit ASTNode_STMT_FUNCTION_DEC(const std::vector<ASTNode*> &children);
};

class ASTNode_STMT_RETURN final: public ASTNode {
public:
    explicit ASTNode_STMT_RETURN(const std::vector<ASTNode*> &children);
};

class ASTNode_STMT_FUNCTION_CALL final: public ASTNode {
public:
    explicit ASTNode_STMT_FUNCTION_CALL(const std::vector<ASTNode*> &children);
};

class ASTNode_STMT_IF final: public ASTNode {
public:
    explicit ASTNode_STMT_IF(const std::vector<ASTNode*> &children);
};

class ASTNode_STMT_FOR final: public ASTNode {
public:
    explicit ASTNode_STMT_FOR(const std::vector<ASTNode*> &children);
};

class ASTNode_STMT_WHILE final: public ASTNode {
public:
    explicit ASTNode_STMT_WHILE(const std::vector<ASTNode*> &children);
};

class ASTNode_FUNCTION_CALL final: public ASTNode {
public:
    explicit ASTNode_FUNCTION_CALL(const std::vector<ASTNode*> &children);
};

class ASTNode_EXPR final: public ASTNode {
public:
    explicit ASTNode_EXPR(const std::vector<ASTNode*> &children);
};

class ASTNode_EXPR_AND final: public ASTNode {
public:
    explicit ASTNode_EXPR_AND(const std::vector<ASTNode*> &children);
};

class ASTNode_EXPR_OR final: public ASTNode {
public:
    explicit ASTNode_EXPR_OR(const std::vector<ASTNode*> &children);
};

class ASTNode_EXPR_EQUALS final: public ASTNode {
public:
    explicit ASTNode_EXPR_EQUALS(const std::vector<ASTNode*> &children);
};

class ASTNode_EXPR_NOT_EQUALS final: public ASTNode {
public:
    explicit ASTNode_EXPR_NOT_EQUALS(const std::vector<ASTNode*> &children);
};

class ASTNode_EXPR_GREATER final: public ASTNode {
public:
    explicit ASTNode_EXPR_GREATER(const std::vector<ASTNode*> &children);
};

class ASTNode_EXPR_LESSER final: public ASTNode {
public:
    explicit ASTNode_EXPR_LESSER(const std::vector<ASTNode*> &children);
};

class ASTNode_EXPR_ADD final: public ASTNode {
public:
    explicit ASTNode_EXPR_ADD(const std::vector<ASTNode*> &children);
};

class ASTNode_EXPR_SUB final: public ASTNode {
public:
    explicit ASTNode_EXPR_SUB(const std::vector<ASTNode*> &children);
};

class ASTNode_EXPR_MUL final: public ASTNode {
public:
    explicit ASTNode_EXPR_MUL(const std::vector<ASTNode*> &children);
};

class ASTNode_EXPR_DIV final: public ASTNode {
public:
    explicit  ASTNode_EXPR_DIV(const std::vector<ASTNode*> &children);
};

class ASTNode_EXPR_NEGATIVE final: public ASTNode {
public:
    explicit ASTNode_EXPR_NEGATIVE(const std::vector<ASTNode*> &children);
};

class ASTNode_EXPR_NOT final: public ASTNode {
public:
    explicit ASTNode_EXPR_NOT(const std::vector<ASTNode*> &children);
};

class ASTNode_NUMBER final: public ASTNode {
public:
    explicit ASTNode_NUMBER(const std::vector<ASTNode*> &children);
};

class ASTNode_IDENTIFIER final: public ASTNode {
public:
    explicit ASTNode_IDENTIFIER(const std::vector<ASTNode*> &children);
};

class ASTNode_TRUE final: public ASTNode {
public:
    explicit ASTNode_TRUE(const std::vector<ASTNode*> &children);
};

class ASTNode_FALSE final: public ASTNode {
public:
    explicit ASTNode_FALSE(const std::vector<ASTNode*> &children);
};

class ASTNode_STRING final: public ASTNode {
public:
    explicit ASTNode_STRING(const std::vector<ASTNode*> &children);
};

class ASTNode_ARG_LIST final: public ASTNode {
public:
    explicit ASTNode_ARG_LIST(const std::vector<ASTNode*> &children);
};

class ASTNode_TOKEN final : public ASTNode {
public:
    explicit ASTNode_TOKEN(Token* token);
};

#endif //MB_PROJECT_AST_H
