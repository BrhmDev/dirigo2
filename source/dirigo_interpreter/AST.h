//
// Created by arnok on 5/12/2024.
//

#ifndef MB_PROJECT_AST_H
#define MB_PROJECT_AST_H

#include <utility>
#include <vector>
#include <memory>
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

using Identifier = std::string;
class Expression {
public:
    enum class Type {
        BINARY_OPERATOR,
        SINGLE_TOKEN,
        FUNCTION
    } type;

    explicit Expression(Type type);
};

class BinaryOperatorExpression : public Expression {
public:
    enum class Operation {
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
    } operation;
    BinaryOperatorExpression(Operation type, std::unique_ptr<Expression> lhs, std::unique_ptr<Expression> rhs);

    std::unique_ptr<Expression> lhs;
    std::unique_ptr<Expression> rhs;
};

class SingleTokenExpression : public Expression {
    enum class ExpressionToken {
        NUMBER,
        IDENTIFIER,
        TRUE,
        FALSE,
        STRING,
    } tokenType;
    std::string tokenValue;
};


class Statement {
public:
    enum class Type {
        DEC,
        ASSIGN,
        FUNCTION_DEC,
        FUNCTION_CALL,
        RETURN,
        IF,
        FOR,
        WHILE,
    } type;

    explicit Statement(Type type);
};

class MultiStatement {
public:
    explicit MultiStatement(std::vector<std::unique_ptr<Statement>> statements);

    std::vector<std::unique_ptr<Statement>> statements;
};

class Function {
    std::vector<std::unique_ptr<Expression>> arguments;
    std::unique_ptr<MultiStatement> body;
};

class FunctionExpression : public Expression {
public:
    explicit FunctionExpression(std::unique_ptr<Function> function);

    std::unique_ptr<Function> function;
};


class IfStatement: public Statement {
public:
    IfStatement(std::unique_ptr<Expression> condition, std::unique_ptr<MultiStatement> ifBody,
                std::unique_ptr<MultiStatement> elseBody);

    std::unique_ptr<Expression> condition;
    std::unique_ptr<MultiStatement> ifBody;
    std::unique_ptr<MultiStatement> elseBody = nullptr;
};

class ForStatement : public Statement {
public:
    ForStatement(Identifier identifier, std::unique_ptr<Expression> inExpression, std::unique_ptr<MultiStatement> body);

    Identifier identifier;
    std::unique_ptr<Expression> inExpression;
    std::unique_ptr<MultiStatement> body;
};

class WhileStatement : public Statement {
public:
    WhileStatement(std::unique_ptr<Expression> &condition, std::unique_ptr<MultiStatement> body);

    std::unique_ptr<Expression> condition;
    std::unique_ptr<MultiStatement> body;
};

class AssignStatement : public Statement {
public:
    AssignStatement(Identifier identifier, std::unique_ptr<Expression> expression);

    Identifier identifier;
    std::unique_ptr<Expression> expression;
};

class DeclareStatement : public Statement {
public:
    DeclareStatement(Identifier identifier, std::unique_ptr<Expression> expression);

    Identifier identifier;
    std::unique_ptr<Expression> expression;
};

class ReturnStatement : public Statement {
public:
    explicit ReturnStatement(std::unique_ptr<Expression> expression);

    std::unique_ptr<Expression> expression;
};

class FunctionDecStatement : public Statement {
public:
    FunctionDecStatement(const std::vector<Identifier> &argIdentifiers, std::unique_ptr<MultiStatement> body);

    std::vector<Identifier> argIdentifiers;
    std::unique_ptr<MultiStatement> body;
};

class FunctionCallStatement : public Statement {
public:
    explicit FunctionCallStatement(std::unique_ptr<Function> function);

    std::unique_ptr<Function> function;
};


#endif //MB_PROJECT_AST_H
