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
        SUBTRACT,
        MULTIPLY,
        DIVIDE,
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
public:
    enum class ExpressionToken {
        NUMBER,
        IDENTIFIER,
        TRUE,
        FALSE,
        STRING,
    } tokenType;
    SingleTokenExpression(ExpressionToken tokenType, std::string tokenValue);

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

class FunctionCall {
public:
    FunctionCall(Identifier identifier, std::vector<std::unique_ptr<Expression>> arguments);

    Identifier identifier;
    std::vector<std::unique_ptr<Expression>> arguments;
};

class FunctionCallExpression : public Expression {
public:
    explicit FunctionCallExpression(std::unique_ptr<FunctionCall> function);

    std::unique_ptr<FunctionCall> function;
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
    WhileStatement(std::unique_ptr<Expression> condition, std::unique_ptr<MultiStatement> body);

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
    explicit DeclareStatement(std::unique_ptr<AssignStatement> assignStatement);

    std::unique_ptr<AssignStatement> assignStatement;
};

class ReturnStatement : public Statement {
public:
    explicit ReturnStatement(std::unique_ptr<Expression> expression);

    std::unique_ptr<Expression> expression;
};

class FunctionDecStatement : public Statement {
public:
    FunctionDecStatement(Identifier identifier, const std::vector<Identifier> &argIdentifiers, std::unique_ptr<MultiStatement> body);

    Identifier identifier;
    std::vector<Identifier> argIdentifiers;
    std::unique_ptr<MultiStatement> body;
};

class FunctionCallStatement : public Statement {
public:
    explicit FunctionCallStatement(std::unique_ptr<FunctionCall> function);

    std::unique_ptr<FunctionCall> function;
};


#endif //MB_PROJECT_AST_H
