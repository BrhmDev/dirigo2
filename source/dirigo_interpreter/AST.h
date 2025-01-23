#ifndef MB_PROJECT_AST_H
#define MB_PROJECT_AST_H

#include <memory>
#include <vector>

class Expression;
class Statement;
using Identifier = std::string;

class FunctionCall {
public:
    FunctionCall(Identifier identifier, std::vector<std::unique_ptr<Expression>> arguments);

    Identifier identifier;
    std::vector<std::unique_ptr<Expression>> arguments;
};

class MultiStatement {
public:
    explicit MultiStatement(std::vector<std::unique_ptr<Statement>> statements);

    std::vector<std::unique_ptr<Statement>> statements;
};

// Expressions
class Expression {
public:
    enum class Type {
        BINARY_OPERATOR,
        FUNCTION,
        SINGLE_TOKEN,
        LIST_DECLARATION,
    } type;

    explicit Expression(Type type);
};

class BinaryOperatorExpression final : public Expression {
public:
    enum class Operation {
        ADD,
        AND,
        DIVIDE,
        EQUALS,
        GREATER,
        LESSER,
        MULTIPLY,
        NEGATIVE,
        NOT,
        NOT_EQUALS,
        OR,
        SUBTRACT,
        SUBSCRIPT,
    } operation;

    BinaryOperatorExpression(Operation operation, std::unique_ptr<Expression> lhs, std::unique_ptr<Expression> rhs);

    std::unique_ptr<Expression> lhs;
    std::unique_ptr<Expression> rhs;
};

class FunctionCallExpression final : public Expression {
public:
    explicit FunctionCallExpression(std::unique_ptr<FunctionCall> function);

    std::unique_ptr<FunctionCall> function;
};

class ListDeclarationExpression : public Expression {
public:
    explicit ListDeclarationExpression(std::vector<std::unique_ptr<Expression>> expressions);

    std::vector<std::unique_ptr<Expression>> expressions;
};

class SingleTokenExpression final : public Expression {
public:
    enum class ExpressionToken {
        FALSE,
        IDENTIFIER,
        NUMBER,
        STRING,
        TRUE,
    } tokenType;

    SingleTokenExpression(ExpressionToken tokenType, std::string tokenValue);

    std::string tokenValue;
};

// Statements
class Statement {
public:
    enum class Type {
        ASSIGN,
        DEC,
        ASSIGN_SUBSCRIPT,
        FOR,
        FUNCTION_CALL,
        FUNCTION_DEC,
        IF,
        RETURN,
        WHILE,
    } type;

    explicit Statement(Type type);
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

class AssignSubscriptStatement : public Statement {
public:
    AssignSubscriptStatement(Identifier identifier, std::unique_ptr<Expression> subscript,
                             std::unique_ptr<Expression> expression);

    Identifier identifier;
    std::unique_ptr<Expression> subscript;
    std::unique_ptr<Expression> expression;
};

class ForStatement : public Statement {
public:
    ForStatement(Identifier identifier, std::unique_ptr<Expression> inExpression, std::unique_ptr<MultiStatement> body);

    Identifier identifier;
    std::unique_ptr<Expression> inExpression;
    std::unique_ptr<MultiStatement> body;
};

class FunctionCallStatement : public Statement {
public:
    explicit FunctionCallStatement(std::unique_ptr<FunctionCall> function);

    std::unique_ptr<FunctionCall> function;
};

class FunctionDecStatement : public Statement {
public:
    FunctionDecStatement(Identifier identifier, const std::vector<Identifier>& argIdentifiers,
                         std::unique_ptr<MultiStatement> body);

    Identifier identifier;
    std::vector<Identifier> argIdentifiers;
    std::unique_ptr<MultiStatement> body;
};

class IfStatement : public Statement {
public:
    IfStatement(std::unique_ptr<Expression> condition, std::unique_ptr<MultiStatement> ifBody,
                std::unique_ptr<MultiStatement> elseBody);

    std::unique_ptr<Expression> condition;
    std::unique_ptr<MultiStatement> ifBody;
    std::unique_ptr<MultiStatement> elseBody = nullptr;
};

class ReturnStatement : public Statement {
public:
    explicit ReturnStatement(std::unique_ptr<Expression> expression);

    std::unique_ptr<Expression> expression;
};

class WhileStatement : public Statement {
public:
    WhileStatement(std::unique_ptr<Expression> condition, std::unique_ptr<MultiStatement> body);

    std::unique_ptr<Expression> condition;
    std::unique_ptr<MultiStatement> body;
};

#endif // MB_PROJECT_AST_H
