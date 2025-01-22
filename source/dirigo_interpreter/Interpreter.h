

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
        explicit Function(const std::vector<std::string> &paramIdentifiers, MultiStatement &multiStatement);

        std::vector<std::string> paramIdentifiers;
        MultiStatement& multiStatement;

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


    Primitive getExpressionValue(Expression &expr);

    void executeStatement(Statement &statement);

    void executeMultiStatement(const MultiStatement &multiStatement);

    void executeAssignStatement(const AssignStatement &statement, bool declare = false);

    void executeIfStatement(const IfStatement &statement);

    void executeWhileStatement(const WhileStatement &statement);

    void executeFunctionDeclare(FunctionDecStatement &statement);

    Primitive executeFunctionCall(FunctionCall &statement);

public:
    bool run(const std::unique_ptr<MultiStatement> &programRoot);
};


#endif //MB_PROJECT_INTERPRETER_H
