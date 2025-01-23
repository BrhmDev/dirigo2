#include "AST.h"
#include <utility>

FunctionCall::FunctionCall(Identifier identifier, std::vector<std::unique_ptr<Expression>> arguments)
    : identifier(std::move(identifier)), arguments(std::move(arguments)) {}

MultiStatement::MultiStatement(std::vector<std::unique_ptr<Statement>> statements)
    : statements(std::move(statements)) {}

// Expressions
Expression::Expression(const Type type) : type(type) {}

BinaryOperatorExpression::BinaryOperatorExpression(const Operation operation, std::unique_ptr<Expression> lhs,
                                                   std::unique_ptr<Expression> rhs)
    : Expression(Type::BINARY_OPERATOR), operation(operation), lhs(std::move(lhs)), rhs(std::move(rhs)) {}

FunctionCallExpression::FunctionCallExpression(std::unique_ptr<FunctionCall> function)
    : Expression(Type::FUNCTION), function(std::move(function)) {}

SingleTokenExpression::SingleTokenExpression(const ExpressionToken tokenType, std::string tokenValue)
    : Expression(Type::SINGLE_TOKEN), tokenType(tokenType), tokenValue(std::move(tokenValue)) {}

// Statements
Statement::Statement(const Type type) : type(type) {}

AssignStatement::AssignStatement(Identifier identifier, std::unique_ptr<Expression> expression)
    : Statement(Type::ASSIGN), identifier(std::move(identifier)), expression(std::move(expression)) {}

DeclareStatement::DeclareStatement(std::unique_ptr<AssignStatement> assignStatement)
    : Statement(Type::DEC), assignStatement(std::move(assignStatement)) {}

ForStatement::ForStatement(Identifier identifier, std::unique_ptr<Expression> inExpression,
                           std::unique_ptr<MultiStatement> body)
    : Statement(Type::FOR), identifier(std::move(identifier)), inExpression(std::move(inExpression)),
      body(std::move(body)) {}

FunctionCallStatement::FunctionCallStatement(std::unique_ptr<FunctionCall> function)
    : Statement(Type::FUNCTION_CALL), function(std::move(function)) {}

FunctionDecStatement::FunctionDecStatement(Identifier identifier, const std::vector<Identifier>& argIdentifiers,
                                           std::unique_ptr<MultiStatement> body)
    : Statement(Type::FUNCTION_DEC), identifier(std::move(identifier)), argIdentifiers(argIdentifiers),
      body(std::move(body)) {}

IfStatement::IfStatement(std::unique_ptr<Expression> condition, std::unique_ptr<MultiStatement> ifBody,
                         std::unique_ptr<MultiStatement> elseBody)
    : Statement(Type::IF), condition(std::move(condition)), ifBody(std::move(ifBody)), elseBody(std::move(elseBody)) {}

ReturnStatement::ReturnStatement(std::unique_ptr<Expression> expression)
    : Statement(Type::RETURN), expression(std::move(expression)) {}

WhileStatement::WhileStatement(std::unique_ptr<Expression> condition, std::unique_ptr<MultiStatement> body)
    : Statement(Type::WHILE), condition(std::move(condition)), body(std::move(body)) {}

ListDeclarationExpression::ListDeclarationExpression(std::vector<std::unique_ptr<Expression>> expressions)
    : Expression(Type::LIST_DECLARATION), expressions(std::move(expressions)) {}

AssignSubscriptStatement::AssignSubscriptStatement(Identifier identifier,
                                                   std::unique_ptr<Expression> subscript,
                                                   std::unique_ptr<Expression> expression) : Statement(Type::ASSIGN_SUBSCRIPT),
                                                                                                    identifier(std::move(
                                                                                                            identifier)),
                                                                                                    subscript(
                                                                                                            std::move(subscript)),
                                                                                                    expression(
                                                                                                            std::move(expression)) {}
