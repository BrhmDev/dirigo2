

#ifndef MB_PROJECT_INTERPRETER_H
#define MB_PROJECT_INTERPRETER_H


#include <stack>
#include <map>
#include <utility>
#include "AST.h"
#include "Primitive.h"
#include "stdexcept"

class Interpreter {
    struct Function {
       std::vector<std::string> paramIdentifiers;
       ASTNode* multiStmt;
    };

    struct StackFrame {
        std::map<std::string, Primitive> variables;
    };

    std::map<std::string, Function> declaredFunctions;
    std::stack<StackFrame> stack;

    struct ReturnException : public std::exception {
        Primitive value;

        explicit ReturnException(Primitive returnValue): value(std::move(returnValue)) {}
    };


    Primitive getExpressionValue(ASTNode *expr);

    void executeStatement(std::unique_ptr<Statement> statement);

    void executeMultiStatement(const std::unique_ptr<MultiStatement> &multiStatement);

    void executeDeclareStatement(ASTNode *statement);

    void executeAssignStatement(ASTNode *statement, bool declare = false);

    void executeIfStatement(ASTNode *statement);

    void executeWhileStatement(ASTNode *statement);

    void executeFunctionDeclare(ASTNode *statement);

    Primitive executeFunctionCall(ASTNode *statement);

public:
    bool run(const std::unique_ptr<MultiStatement> &programRoot);
};


#endif //MB_PROJECT_INTERPRETER_H
