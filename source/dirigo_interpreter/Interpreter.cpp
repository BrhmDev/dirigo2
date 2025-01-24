#include "Interpreter.h"
#include <iostream>

bool Interpreter::run(const std::unique_ptr<MultiStatement>& programRoot) {
    stack.emplace();
    auto optionalReturn = executeMultiStatement(*programRoot);
    if (optionalReturn.has_value()) {
        throw std::runtime_error("Return outside of function.");
    }
    stack.pop();
    return true;
}

std::optional<Primitive> Interpreter::executeMultiStatement(const MultiStatement& multiStatement) {
    for (auto& statement : multiStatement.statements) {
        auto optionalReturn = executeStatement(*statement);
        if (optionalReturn.has_value())
            return optionalReturn;
    }
    return {};
}

std::optional<Primitive> Interpreter::executeStatement(Statement& statement) {
    switch (statement.type) {
        case Statement::Type::ASSIGN:
            executeAssignStatement(static_cast<AssignStatement&>(statement));
            break;
        case Statement::Type::DEC:
            executeDeclareStatement(static_cast<DeclareStatement&>(statement));
            break;
        case Statement::Type::IF:
            return executeIfStatement(static_cast<IfStatement&>(statement));
        case Statement::Type::FOR:
            return executeForStatement(static_cast<ForStatement&>(statement));
        case Statement::Type::WHILE:
            return executeWhileStatement(static_cast<WhileStatement&>(statement));
        case Statement::Type::FUNCTION_DEC:
            executeFunctionDeclare(static_cast<FunctionDecStatement&>(statement));
            break;
        case Statement::Type::FUNCTION_CALL:
            executeFunctionCall(*static_cast<FunctionCallStatement&>(statement).function);
            break;
        case Statement::Type::RETURN:
            return getExpressionValue(*static_cast<ReturnStatement&>(statement).expression);
        case Statement::Type::ASSIGN_SUBSCRIPT:
            executeAssignSubscriptStatement(static_cast<AssignSubscriptStatement&>(statement));
            break;
    }
    return {};
}

void Interpreter::executeAssignStatement(const AssignStatement& statement) {
    stack.top().getVariableValue(statement.identifier) = getExpressionValue(*statement.expression);
}

void Interpreter::executeDeclareStatement(const DeclareStatement& statement) {
    auto& assignStatement = *statement.assignStatement;
    stack.top().declareVariable(assignStatement.identifier, getExpressionValue(*assignStatement.expression));
}

void Interpreter::executeAssignSubscriptStatement(const AssignSubscriptStatement& statement) {
    std::vector<Primitive>& list = stack.top().getVariableValue(statement.identifier).asList();
    list[getExpressionValue(*statement.subscript).asInt()] = getExpressionValue(*statement.expression);
}

std::optional<Primitive> Interpreter::executeIfStatement(const IfStatement& statement) {
    size_t varCount = stack.top().getVariableSize();
    if (getExpressionValue(*statement.condition).asInt()) {
        auto optionalReturn = executeMultiStatement(*statement.ifBody);
        if (optionalReturn.has_value())
            return optionalReturn;
    } else if (statement.elseBody != nullptr) {
        auto optionalReturn = executeMultiStatement(*statement.elseBody);
        if (optionalReturn.has_value())
            return optionalReturn;
    }
    stack.top().pop(stack.top().getVariableSize() - varCount);
    return {};
}

std::optional<Primitive> Interpreter::executeWhileStatement(const WhileStatement& statement) {
    size_t varCount = stack.top().getVariableSize();
    while (getExpressionValue(*statement.condition).asInt()) {
        auto optionalReturn = executeMultiStatement(*statement.body);
        if (optionalReturn.has_value())
            return optionalReturn;
    }
    stack.top().pop(stack.top().getVariableSize() - varCount);
    return {};
}

std::optional<Primitive> Interpreter::executeForStatement(const ForStatement& statement) {
    size_t varCount = stack.top().getVariableSize();
    const Primitive list = getExpressionValue(*statement.inExpression);
    stack.top().declareVariable(statement.identifier, Primitive(-1));
    if (list.type == PrimitiveType::LIST) {
        for (const Primitive &item : list.asList()) {
            stack.top().getVariableValue(statement.identifier) = item;
            executeMultiStatement(*statement.body);
        }
    } else if (list.type == PrimitiveType::STRING) {
        for (const char &character : list.asString()) {
            stack.top().getVariableValue(statement.identifier) = Primitive(std::string(1, character));
            executeMultiStatement(*statement.body);
        }
    } else {
        throw std::runtime_error("For statement must loop a list or string");
    }
    stack.top().pop(stack.top().getVariableSize() - varCount);
    return {};
}

void Interpreter::executeFunctionDeclare(const FunctionDecStatement& statement) {
    const std::string funcName = statement.identifier;
    auto it = declaredFunctions.find(funcName);
    if (it != declaredFunctions.end()) {
        throw std::runtime_error("Function \"" + funcName + "\" is already declared.");
    }
    std::vector<Identifier> argList = statement.argIdentifiers;

    std::vector<std::string> argIdentifiers;
    for (const auto& arg : argList) {
        argIdentifiers.push_back(arg);
    }
    declaredFunctions.emplace_hint(it, funcName, Function{argIdentifiers, *statement.body});
}

std::optional<Primitive> Interpreter::executeFunctionCall(FunctionCall& statement) {
    const std::string funcName = statement.identifier;

    // check if native
    const auto nativeIt = NativeFunctions::map.find(statement.identifier);
    if (nativeIt != NativeFunctions::map.end()) {
        std::vector<Primitive> arguments;
        arguments.reserve(statement.arguments.size());
        for (const auto& item : statement.arguments) {
            arguments.push_back(getExpressionValue(*item));
        }
        return executeNativeFunctionCall(nativeIt->second, arguments);
    }

    // check if declared
    const auto it = declaredFunctions.find(funcName);
    if (it == declaredFunctions.end()) {
        throw std::runtime_error("Function \"" + funcName + "\" is not defined.");
    }

    const Function func = it->second;
    auto newFrame = StackFrame();
    if (func.paramIdentifiers.size() != statement.arguments.size()) {
        throw std::runtime_error("Function does not have the same number of arguments");
    }
    for (int i = 0; i < func.paramIdentifiers.size(); ++i) {
        newFrame.declareVariable(func.paramIdentifiers[i], getExpressionValue(*statement.arguments[i]));
    }
    stack.push(newFrame);
    auto optionalReturnValue = executeMultiStatement(func.multiStatement);
    stack.pop();
    return optionalReturnValue;
}

std::optional<Primitive> Interpreter::executeNativeFunctionCall(const NativeFunctions::FunctionName funcName,
                                                                std::vector<Primitive>& arguments) {
    switch (funcName) {
        case NativeFunctions::FunctionName::PRINT:
            if (arguments.size() == 1) {
                arguments.emplace_back(PrimitiveType::INT, 0);
            }
            ensureArgumentCount(arguments, 2);
            NativeFunctions::print(arguments[0], arguments[1]);
            break;
        case NativeFunctions::FunctionName::DIR:
            ensureArgumentCount(arguments, 1);
            return NativeFunctions::dir(arguments[0]);
        case NativeFunctions::FunctionName::MOVE:
            ensureArgumentCount(arguments, 2);
            NativeFunctions::move(arguments[0], arguments[1]);
            break;
        case NativeFunctions::FunctionName::ENUMERATE:
            ensureArgumentCount(arguments, 2);
            return NativeFunctions::enumerate(arguments[0], arguments[1]);
        case NativeFunctions::FunctionName::LENGTH:
            ensureArgumentCount(arguments, 1);
            return NativeFunctions::length(arguments[0]);
        case NativeFunctions::FunctionName::COPY:
            ensureArgumentCount(arguments, 2);
            NativeFunctions::copy(arguments[0], arguments[1]);
            break;
        case NativeFunctions::FunctionName::REMOVE:
            ensureArgumentCount(arguments, 1);
            NativeFunctions::remove(arguments[0]);
            break;
        case NativeFunctions::FunctionName::LISTADD:
            ensureArgumentCount(arguments, 2);
            return NativeFunctions::listAdd(arguments[0], arguments[1]);
        case NativeFunctions::FunctionName::READFILE:
            ensureArgumentCount(arguments, 1);
            return NativeFunctions::readFile(arguments[0]);
        case NativeFunctions::FunctionName::STRING_TO_INT:
            ensureArgumentCount(arguments, 1);
            return NativeFunctions::stringToInt(arguments[0]);
    }
    return {};
}

void Interpreter::ensureArgumentCount(const std::vector<Primitive>& arguments, int count) {
    if (arguments.size() != count) {
        throw std::runtime_error("Function has " + std::to_string(count) + " arguments but " +
                                 std::to_string(arguments.size()) + " were given.");
    }
}

Primitive Interpreter::getExpressionValue(Expression& expr) {
    // function:
    switch (expr.type) {
        case Expression::Type::FUNCTION: {
            const auto& f_c_expr = static_cast<FunctionCallExpression&>(expr);
            auto optionalReturnValue = executeFunctionCall(*f_c_expr.function);
            if (!optionalReturnValue.has_value()) {
                throw std::runtime_error("Function did not return value!");
            }
            return optionalReturnValue.value();
        }
        case Expression::Type::SINGLE_TOKEN:
            return getSingleTokenExpressionValue(static_cast<SingleTokenExpression&>(expr));
        case Expression::Type::LIST_DECLARATION: {
            const auto& ld_expr = static_cast<ListDeclarationExpression&>(expr);
            std::vector<Primitive> result;
            result.reserve(ld_expr.expressions.size());
            for (const auto& ex : ld_expr.expressions) {
                result.push_back(getExpressionValue(*ex));
            }
            return Primitive(result);
        }
        case Expression::Type::BINARY_OPERATOR:
            return getBinaryOperatorExpressionValue(static_cast<BinaryOperatorExpression&>(expr));
    }
}

Primitive Interpreter::getSingleTokenExpressionValue(SingleTokenExpression& expr) {
    switch (expr.tokenType) {
        case SingleTokenExpression::ExpressionToken::NUMBER:
            return Primitive{PrimitiveType::INT, std::stoi(expr.tokenValue)};
        case SingleTokenExpression::ExpressionToken::TRUE:
            return Primitive{PrimitiveType::INT, 1};
        case SingleTokenExpression::ExpressionToken::FALSE:
            return Primitive{PrimitiveType::INT, 0};
        case SingleTokenExpression::ExpressionToken::IDENTIFIER: {
            return stack.top().getVariableValue(expr.tokenValue);
        }
        case SingleTokenExpression::ExpressionToken::STRING:
            return Primitive{PrimitiveType::STRING, expr.tokenValue};
        default:
            throw std::runtime_error("Unsupported token type in expression");
    }
}

Primitive Interpreter::getBinaryOperatorExpressionValue(BinaryOperatorExpression& expr) {
    const Primitive lhsValue = expr.lhs == nullptr ? Primitive() : getExpressionValue(*expr.lhs);
    const Primitive rhsValue = getExpressionValue(*expr.rhs);
    switch (expr.operation) {
        // arithmetic:
        case BinaryOperatorExpression::Operation::ADD:
            return lhsValue + rhsValue;
        case BinaryOperatorExpression::Operation::SUBTRACT:
            return lhsValue - rhsValue;
        case BinaryOperatorExpression::Operation::MULTIPLY:
            return lhsValue * rhsValue;
        case BinaryOperatorExpression::Operation::DIVIDE:
            return lhsValue / rhsValue;
        case BinaryOperatorExpression::Operation::NEGATIVE:
            return -rhsValue;
            // logic:
        case BinaryOperatorExpression::Operation::AND:
            return lhsValue && rhsValue;
        case BinaryOperatorExpression::Operation::OR:
            return lhsValue || rhsValue;
        case BinaryOperatorExpression::Operation::NOT:
            return !rhsValue;
            // comparison:
        case BinaryOperatorExpression::Operation::EQUALS:
            return lhsValue.equals(rhsValue);
        case BinaryOperatorExpression::Operation::NOT_EQUALS:
            return lhsValue != rhsValue;
        case BinaryOperatorExpression::Operation::GREATER:
            return lhsValue > rhsValue;
        case BinaryOperatorExpression::Operation::LESSER:
            return lhsValue < rhsValue;
        case BinaryOperatorExpression::Operation::SUBSCRIPT:
            return lhsValue[rhsValue];
        default:
            throw std::runtime_error("Unsupported expression type");
    }
}

Interpreter::Function::Function(const std::vector<std::string>& paramIdentifiers, MultiStatement& multiStatement)
    : paramIdentifiers(paramIdentifiers), multiStatement(multiStatement) {}

void Interpreter::StackFrame::push(const Identifier& identifier, const Primitive& primitive) {
    variables.emplace(identifier, primitive);
    varIdentifiersInOrder.push_back(identifier);
}

Primitive &Interpreter::StackFrame::getVariableValue(const Identifier &identifier) {
    auto it = variables.find(identifier);
    if (it == variables.end()) {
        throw std::runtime_error("Variable \"" + identifier + "\" is not defined.");
    }
    return it->second;
}

void Interpreter::StackFrame::declareVariable(const Identifier& identifier, const Primitive& primitive) {
    auto it = variables.find(identifier);
    if (it != variables.end()) {
        throw std::runtime_error("Variable \"" + identifier + "\" is already declared.");
    }
    variables.emplace_hint(it, identifier, primitive);
    varIdentifiersInOrder.push_back(identifier);
}

size_t Interpreter::StackFrame::getVariableSize() const {
    return varIdentifiersInOrder.size();
}

void Interpreter::StackFrame::pop(size_t amount) {
    for (int i = 0; i < amount; ++i) {
        size_t idx = varIdentifiersInOrder.size() - i - 1;
        variables.erase(varIdentifiersInOrder[idx]);
    }
    varIdentifiersInOrder.resize(varIdentifiersInOrder.size() - amount);
}
