

#ifndef MB_PROJECT_INTERPRETER_H
#define MB_PROJECT_INTERPRETER_H


#include <stack>
#include <map>
#include "parser/AST.h"

class Interpreter {

    enum class PrimitiveType {
        INT,
        STRING,
        STRING_LIST,
    };

    struct Primitive {
       PrimitiveType type ;
       std::variant<int, std::string, std::vector<std::string>> value;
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

    bool run(ASTNode* programRoot);

    Primitive getExpressionValue(ASTNode *expr);

    void executeStatement(ASTNode *statement);

    void executeMulitStatement(ASTNode *multiStatement);

    void executeDeclareStatement(ASTNode *statement);

    void executeAssignStatement(ASTNode *statement, bool declare = false);
};


#endif //MB_PROJECT_INTERPRETER_H
