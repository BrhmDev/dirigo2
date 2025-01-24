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
    private:
        std::map<Identifier, Primitive> variables;
        std::vector<Identifier> varIdentifiersInOrder;

    public:
        void push(const Identifier& identifier, const Primitive& primitive);
        Primitive& getVariableValue(const Identifier& identifier);

        void declareVariable(const Identifier &identifier, const Primitive &primitive);

        [[nodiscard]] size_t getVariableSize() const;

        void pop(size_t amount = 1);
    };

    std::map<std::string, Function> declaredFunctions;
    std::stack<StackFrame> stack;

    Primitive getExpressionValue(Expression& expr);

    std::optional<Primitive> executeStatement(Statement& statement);

    std::optional<Primitive> executeMultiStatement(const MultiStatement& multiStatement);

    std::optional<Primitive> executeIfStatement(const IfStatement& statement);

    std::optional<Primitive> executeWhileStatement(const WhileStatement& statement);

    std::optional<Primitive> executeForStatement(const ForStatement& statement);

    void executeFunctionDeclare(const FunctionDecStatement& statement);

    std::optional<Primitive> executeFunctionCall(FunctionCall& statement);

    class NativeFunctions {
    public:
        enum class FunctionName {
            COPY,
            DIR,
            ENUMERATE,
            LENGTH,
            LISTADD,
            MOVE,
            PRINT,
            REMOVE,
            READFILE,
            STRING_TO_INT,
        };

        static void print(const Primitive &value, const Primitive& newLine);

        static Primitive dir(const Primitive& value);

        static void move(const Primitive& oldAddress, const Primitive& newAddress);

        static void copy(const Primitive& oldAddress, const Primitive& newAddress);

        static void remove(const Primitive& file);

        static Primitive enumerate(const Primitive& begin, const Primitive& end);

        static Primitive length(const Primitive& primitive);

        static Primitive listAdd(Primitive& list, const Primitive& element);

        const static inline std::map<std::string, FunctionName> map = {{"print", FunctionName::PRINT},
                                                                        {"dir", FunctionName::DIR},
                                                                        {"move", FunctionName::MOVE},
                                                                        {"enumerate", FunctionName::ENUMERATE},
                                                                        {"length", FunctionName::LENGTH},
                                                                        {"copy", FunctionName::COPY},
                                                                        {"remove", FunctionName::REMOVE},
                                                                        {"listAdd", FunctionName::LISTADD},
                                                                        {"readFile", FunctionName::READFILE},
                                                                        {"stringToInt", FunctionName::STRING_TO_INT},
        };

        static Primitive readFile(Primitive &file);

        static Primitive stringToInt(Primitive &str);
    };

public:
    bool run(const std::unique_ptr<MultiStatement>& programRoot);

    static void ensureArgumentCount(const std::vector<Primitive>& arguments, int count);

    static std::optional<Primitive> executeNativeFunctionCall(NativeFunctions::FunctionName funcName,
                                                                std::vector<Primitive>& arguments);

    Primitive getSingleTokenExpressionValue(SingleTokenExpression &expr);

    Primitive getBinaryOperatorExpressionValue(BinaryOperatorExpression &expr);

    void executeDeclareStatement(const DeclareStatement &statement);

    void executeAssignStatement(const AssignStatement &statement);

    void executeAssignSubscriptStatement(const AssignSubscriptStatement &statement);
};

#endif // MB_PROJECT_INTERPRETER_H
