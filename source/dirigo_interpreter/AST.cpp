//
// Created by arnok on 5/12/2024.
//

#include "AST.h"
#include <iostream>
#include <utility>

BinaryOperatorExpression::BinaryOperatorExpression(Operation operation, std::unique_ptr<Expression> lhs,
                                                   std::unique_ptr<Expression> rhs) : Expression(Type::BINARY_OPERATOR), operation(operation), lhs(
        std::move(lhs)), rhs(std::move(rhs)) {
}

Expression::Expression(Expression::Type type) : type(type) {}

Statement::Statement(Statement::Type type) : type(type) {}

IfStatement::IfStatement(std::unique_ptr<Expression> condition,
                         std::unique_ptr<MultiStatement> ifBody, std::unique_ptr<MultiStatement> elseBody)
        : Statement(Type::IF), condition(std::move(condition)), ifBody(std::move(ifBody)), elseBody(std::move(elseBody)) {}

ForStatement::ForStatement(Identifier identifier,
                           std::unique_ptr<Expression> inExpression, std::unique_ptr<MultiStatement> body)
        : Statement(Type::FOR), identifier(std::move(identifier)), inExpression(std::move(inExpression)), body(std::move(body)) {}

WhileStatement::WhileStatement(std::unique_ptr<Expression> condition,
                               std::unique_ptr<MultiStatement> body) : Statement(Type::WHILE), condition(std::move(condition)),
                                                                              body(std::move(body)) {}

AssignStatement::AssignStatement(Identifier  identifier,
                                 std::unique_ptr<Expression> expression) : Statement(Type::ASSIGN),
                                                                                  identifier(std::move(identifier)),
                                                                                  expression(std::move(expression)) {}

DeclareStatement::DeclareStatement(std::unique_ptr<AssignStatement> assignStatement)
        : Statement(Type::DEC), assignStatement(std::move(assignStatement)) {}

ReturnStatement::ReturnStatement(std::unique_ptr<Expression> expression) : Statement(Type::RETURN),
                                                                                    expression(std::move(expression)) {}

FunctionDecStatement::FunctionDecStatement(Identifier  identifier, const std::vector<Identifier> &argIdentifiers,
                                           std::unique_ptr<MultiStatement> body) : Statement(Type::FUNCTION_DEC),
                                                                                    identifier(std::move(identifier)),
                                                                                    argIdentifiers(argIdentifiers),
                                                                                    body(std::move(body)) {}

FunctionCallStatement::FunctionCallStatement(std::unique_ptr<FunctionCall> function)
        : Statement(Type::FUNCTION_CALL), function(std::move(function)) {}

MultiStatement::MultiStatement(std::vector<std::unique_ptr<Statement>> statements) : statements(std::move(statements)) {}

FunctionCallExpression::FunctionCallExpression(std::unique_ptr<FunctionCall> function) : Expression(Type::FUNCTION),
                                                                                         function(std::move(function)) {

}

SingleTokenExpression::SingleTokenExpression(SingleTokenExpression::ExpressionToken tokenType,
                                             std::string tokenValue) : Expression(Type::SINGLE_TOKEN), tokenType(tokenType),
                                                                              tokenValue(std::move(tokenValue)) {}

FunctionCall::FunctionCall(Identifier identifier, std::vector<std::unique_ptr<Expression>> arguments)
        : identifier(std::move(identifier)), arguments(std::move(arguments)) {}
