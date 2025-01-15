
#include <iostream>
#include "Interpreter.h"

bool Interpreter::run(ASTNode *programRoot) {
  stack.emplace();
  executeMultiStatement(programRoot);
  for (const auto &item : stack.top().variables){
    std::cout << item.first << " = " << item.second.asInt() << std::endl;
  }
  return true;
}

void Interpreter::executeMultiStatement(ASTNode* multiStatement) {
    for (auto &statement : multiStatement->children) {
        executeStatement(statement);
    }
}

void Interpreter::executeStatement(ASTNode* statement) {
    switch (statement->label) {
        case Label::STMT_ASSIGN:
            executeAssignStatement(statement);
            break;
        case Label::STMT_DEC:
            executeDeclareStatement(statement);
            break;
        case Label::STMT_IF:

        default:
            throw std::runtime_error("Unsupported statement type");
    }
}

void Interpreter::executeAssignStatement(ASTNode* statement, bool declare) {
    Token* identifier = statement->children[0]->token;
    ASTNode* expr = statement->children[1];
    if (!declare && !stack.top().variables.contains(identifier->value)) {
        throw;
    }
    stack.top().variables[identifier->value] = getExpressionValue(expr);
}

void Interpreter::executeDeclareStatement(ASTNode* statement) {
    ASTNode* assignStmt = statement->children[0];
    executeAssignStatement(assignStmt, true);
}

Interpreter::Primitive Interpreter::getExpressionValue(ASTNode* expr) {
    if (expr->children.size() == 1 && expr->children[0]->hasToken()){
        auto token = expr->children[0]->token;
        switch (token->type) {
            case TokenType::NUMBER:
                return Primitive{PrimitiveType::INT, std::stoi(token->value)};
            case TokenType::KEYWORD_TRUE:
                return Primitive{PrimitiveType::INT, 1};
            case TokenType::KEYWORD_FALSE:
                return Primitive{PrimitiveType::INT, 0};
            case TokenType::IDENTIFIER: {
                const auto& vars = stack.top().variables;
                if (vars.contains(token->value)) {
                  return vars.at(token->value);
                }
                throw std::runtime_error("Undefined variable: " + token->value);
            }
            default:
                throw std::runtime_error("Unsupported token type in expression");
        }
    }

    auto children = expr->children;
    std::vector<Primitive> operands;
    for (const auto &child : children){
        operands.push_back(getExpressionValue(child));
    }

    Primitive result;
    switch (expr->label) {
        case Label::EXPR:
            result = operands[0];
            break;
        case Label::EXPR_ADD:
            result = Primitive{PrimitiveType::INT, operands[0].asInt() + operands[1].asInt()};
            break;
        case Label::EXPR_SUB:
            result = Primitive{PrimitiveType::INT, operands[0].asInt() - operands[1].asInt()};
            break;
        case Label::EXPR_MUL:
            result = Primitive{PrimitiveType::INT, operands[0].asInt() * operands[1].asInt()};
            break;
        case Label::EXPR_DIV:
            if (operands[1].asInt() == 0) {
              throw std::runtime_error("Division by zero");
            }
            result = Primitive{PrimitiveType::INT, operands[0].asInt() / operands[1].asInt()};
            break;
        case Label::EXPR_AND:
            result = Primitive{PrimitiveType::INT, operands[0].asInt() && operands[1].asInt()};
            break;
        case Label::EXPR_OR:
            result = Primitive{PrimitiveType::INT, operands[0].asInt() || operands[1].asInt()};
            break;
        default:
            throw std::runtime_error("Unsupported expression type");
    }
    return result;
}

int Interpreter::Primitive::asInt() const {
    if (type != PrimitiveType::INT) {
            throw std::runtime_error("Type error: Expected INT");
    }
    return std::get<int>(value);
}

const std::string &Interpreter::Primitive::asString() const {
    if (type != PrimitiveType::STRING) {
            throw std::runtime_error("Type error: Expected STRING");
    }
    return std::get<std::string>(value);
}

const std::vector<Interpreter::PrimitiveType> &Interpreter::Primitive::asList() const {
    if (type != PrimitiveType::LIST) {
            throw std::runtime_error("Type error: Expected LIST");
    }
    return std::get<std::vector<PrimitiveType>>(value);
}
