

#include "Interpreter.h"

bool Interpreter::run(ASTNode *programRoot) {
  executeMultiStatement(programRoot);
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
        default:
            throw;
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
    switch (expr->label) {
        case Label::EXPR_ADD:
            break;
        default:
            throw;
    }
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
