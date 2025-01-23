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

    struct ReturnException final: std::exception {
        Primitive value;

        explicit ReturnException(Primitive returnValue) : value(std::move(returnValue)) {}
    };

    Primitive getExpressionValue(Expression& expr);

    std::optional<Primitive> executeStatement(Statement& statement);

    std::optional<Primitive> executeMultiStatement(const MultiStatement& multiStatement);

    void executeAssignStatement(const AssignStatement& statement, bool declare = false);

    std::optional<Primitive> executeIfStatement(const IfStatement& statement);

    std::optional<Primitive> executeWhileStatement(const WhileStatement& statement);

    std::optional<Primitive> executeForStatement(const ForStatement& statement);

    void executeFunctionDeclare(const FunctionDecStatement& statement);

    std::optional<Primitive> executeFunctionCall(FunctionCall& statement);

    class NativeFunctions {
    public:
        enum class FunctionName {
            PRINT,
            DIR,
            MOVE,
        };
        static constexpr int test = 5;

        static void print(const Primitive& value, const Primitive& newLine);

        static Primitive dir(const Primitive& value);

        static void move(const Primitive& oldAddress, const Primitive& newAddress);

        const static inline std::map<std::string, FunctionName> map = {{"print", FunctionName::PRINT},
                                                                        {"dir", FunctionName::DIR},
                                                                        {"move", FunctionName::MOVE}
        };
    };

public:
    bool run(const std::unique_ptr<MultiStatement>& programRoot);

    static void ensureArgumentCount(const std::vector<Primitive>& arguments, int count);

    static std::optional<Primitive> executeNativeFunctionCall(NativeFunctions::FunctionName funcName,
                                                                std::vector<Primitive>& arguments);
};

#endif // MB_PROJECT_INTERPRETER_H
