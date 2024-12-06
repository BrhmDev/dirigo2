

#include "Interpreter.h"

bool Interpreter::run(ASTNode *programRoot) {
    executeMulitStatement(programRoot);
    return true;
}

void Interpreter::executeMulitStatement(ASTNode* multiStatement) {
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
