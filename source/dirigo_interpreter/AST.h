//
// Created by arnok on 5/12/2024.
//

#ifndef MB_PROJECT_AST_H
#define MB_PROJECT_AST_H

#include <utility>
#include <vector>
#include "Token.h"
#include "Primitive.h"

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
    Label label = Label::STMT;
    Token* token = nullptr;
    std::vector<ASTNode*> children;

    ASTNode(Label label, const std::vector<ASTNode *> &children);

    explicit ASTNode(Label label);

    explicit ASTNode(Token* token);

    [[nodiscard]] bool hasToken() const;

    void print(int depth = 0) const;
};

class Expression: public ASTNode {
public:
    enum class Types {
        AND,
        OR,
        ADD,
        SUB,
        MUL,
        DIV,
        NEGATIVE,
        NOT,

        EQUALS,
        NOT_EQUALS,
        GREATER,
        LESSER,
    };

    Types type;
    Expression* leftOperand = nullptr;
    Expression* rightOperand = nullptr;
};

class MultiStatement;

class Statement: public ASTNode{
public:
    enum class Types {
        DEC,
        ASSIGN,
        FUNCTION_DEC,
        FUNCTION_CALL,
        RETURN,
        IF,
        FOR,
        WHILE,
    };
    Statement(): ASTNode(Label::STMT) {}

    Expression* expression = nullptr;
    MultiStatement* multiStatement = nullptr;
};

class IfStatement: public Statement {
public:
    IfStatement(Expression* condition, MultiStatement* ifBody, MultiStatement* elseBody): Statement(), ifBody(ifBody), elseBody(elseBody) {}

    Expression* condition;
    MultiStatement* ifBody;
    MultiStatement* elseBody = nullptr;
};

class MultiStatement: public ASTNode {
public:
    explicit MultiStatement(std::vector<Statement*> statements): ASTNode(Label::STMT_MULTI), statements(std::move(statements)) {}
    std::vector<Statement*> statements;
};

#endif //MB_PROJECT_AST_H
