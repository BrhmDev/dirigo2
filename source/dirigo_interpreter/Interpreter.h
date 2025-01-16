

#ifndef MB_PROJECT_INTERPRETER_H
#define MB_PROJECT_INTERPRETER_H


#include <stack>
#include <map>
#include <utility>
#include <variant>
#include "AST.h"
#include "stdexcept"

class Interpreter {

    enum class PrimitiveType {
        INT,
        BOOL,
        STRING,
        LIST,
    };

    struct Primitive {
       PrimitiveType type ;
       std::variant<int, bool, std::string, std::vector<PrimitiveType>> value;

       [[nodiscard]] int asInt() const;
       [[nodiscard]] bool asBool() const;
       [[nodiscard]] const std::string& asString() const;
       [[nodiscard]] const std::vector<PrimitiveType>& asList() const;
    };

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

    void executeStatement(ASTNode *statement);

    void executeMultiStatement(ASTNode *multiStatement);

    void executeDeclareStatement(ASTNode *statement);

    void executeAssignStatement(ASTNode *statement, bool declare = false);

    void executeIfStatement(ASTNode *statement);

    void executeWhileStatement(ASTNode *statement);

    void executeFunctionDeclare(ASTNode *statement);

    Primitive executeFunctionCall(ASTNode *statement);
public:
    bool run(ASTNode* programRoot);
};


#endif //MB_PROJECT_INTERPRETER_H
