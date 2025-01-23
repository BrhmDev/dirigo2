#ifndef MB_PROJECT_INTERPRETER_H
#define MB_PROJECT_INTERPRETER_H

#include "AST.h"
#include "Primitive.h"
#include <map>
#include <optional>
#include <stack>
#include <utility>

class Interpreter {
    struct Function {
        explicit Function(const std::vector<std::string>& paramIdentifiers, MultiStatement& multiStatement);

        std::vector<std::string> paramIdentifiers;
        MultiStatement& multiStatement;
    };

    struct StackFrame {
        std::map<std::string, Primitive> variables;
    };

    std::map<std::string, Function> declaredFunctions;
    std::stack<StackFrame> stack;

    Primitive getExpressionValue(Expression& expr);

    std::optional<Primitive> executeStatement(Statement& statement);

    std::optional<Primitive> executeMultiStatement(const MultiStatement& multiStatement);

    void executeAssignStatement(const AssignStatement& statement, bool declare = false);

    std::optional<Primitive> executeIfStatement(const IfStatement& statement);

    std::optional<Primitive> executeWhileStatement(const WhileStatement& statement);

    static std::string listToString(const std::vector<Primitive> &list);

    std::optional<Primitive> executeForStatement(const ForStatement& statement);

    void executeFunctionDeclare(const FunctionDecStatement& statement);

    std::optional<Primitive> executeFunctionCall(FunctionCall& statement);

    class NativeFunctions {
    public:
        enum class FunctionName {
            DIR,
            ENUMERATE,
            LENGTH,
            MOVE,
            PRINT,
        };

        static void print(const Primitive &value, const Primitive& newLine);

        static Primitive dir(const Primitive& value);

        static void move(const Primitive& oldAddress, const Primitive& newAddress);

        static Primitive enumerate(const Primitive& begin, const Primitive& end);

        static Primitive length(const Primitive& primitive);

        const static inline std::map<std::string, FunctionName> map = {{"print", FunctionName::PRINT},
                                                                        {"dir", FunctionName::DIR},
                                                                        {"move", FunctionName::MOVE},
                                                                        {"enumerate", FunctionName::ENUMERATE},
                                                                        {"length", FunctionName::LENGTH}
        };
    };

public:
    bool run(const std::unique_ptr<MultiStatement>& programRoot);

    static void ensureArgumentCount(const std::vector<Primitive>& arguments, int count);

    static std::optional<Primitive> executeNativeFunctionCall(NativeFunctions::FunctionName funcName,
                                                                std::vector<Primitive>& arguments);

    Primitive getSingleTokenExpressionValue(SingleTokenExpression &expr);

    Primitive getBinaryOperatorExpressionValue(BinaryOperatorExpression &expr);
};

#endif // MB_PROJECT_INTERPRETER_H
