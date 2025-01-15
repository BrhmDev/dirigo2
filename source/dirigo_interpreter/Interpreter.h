

#ifndef MB_PROJECT_INTERPRETER_H
#define MB_PROJECT_INTERPRETER_H


#include <stack>
#include <map>
#include <variant>
#include "AST.h"
#include "stdexcept"

class Interpreter {

    enum class PrimitiveType {
        INT,
        STRING,
        LIST,
    };

    struct Primitive {
       PrimitiveType type ;
       std::variant<int, std::string, std::vector<PrimitiveType>> value;
       [[nodiscard]] int asInt() const;
       [[nodiscard]] const std::string& asString() const;
       [[nodiscard]] const std::vector<PrimitiveType>& asList() const;
    };

    struct Function {
        std::vector<std::string> argIdentifiers;
        ASTNode* multiStmt;
    };

    struct StackFrame {
        std::map<std::string, Primitive> variables;
    };

    std::map<std::string, Function> declaredFunctions;
    std::stack<StackFrame> stack;


    Primitive getExpressionValue(ASTNode *expr);

    Primitive getTokenValue(ASTNode *tokenNode);

    void executeStatement(ASTNode *statement);

    void executeMultiStatement(ASTNode *multiStatement);

    void executeDeclareStatement(ASTNode *statement);

    void executeAssignStatement(ASTNode *statement, bool declare = false);

public:
    bool run(ASTNode* programRoot);
};


#endif //MB_PROJECT_INTERPRETER_H
