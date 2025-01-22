
#include <iostream>
#include "Interpreter.h"

#include <complex>

bool Interpreter::run(const std::unique_ptr<MultiStatement> &programRoot) {
  stack.emplace();
  executeMultiStatement(*programRoot);
  // temporary:
  for (const auto &item : stack.top().variables){
    std::cout << item.first << " = ";
    auto primitive = item.second;
    if (std::holds_alternative<int>(primitive.value)){
        std::cout << primitive.asInt();
    }else if (std::holds_alternative<std::string>(primitive.value)){
        std::cout << primitive.asString();
    }
    std::cout << std::endl;
  }
  // ---
  return true;
}

void Interpreter::executeMultiStatement(const MultiStatement &multiStatement) {
    for (auto &statement : multiStatement.statements) {
        executeStatement(*statement);
    }
}


void Interpreter::executeStatement(Statement &statement) {
    switch (statement.type) {
        case Statement::Type::ASSIGN:
            executeAssignStatement(*static_cast<AssignStatement*>(&statement));
            break;
        case Statement::Type::DEC:
            executeAssignStatement(*std::move(static_cast<DeclareStatement*>(&statement)->assignStatement), true);
            break;
        case Statement::Type::IF:
            executeIfStatement(*static_cast<IfStatement*>(&statement));
            break;
        case Statement::Type::FOR:
            // TODO: implement For-loop
            break;
        case Statement::Type::WHILE:
            executeWhileStatement(*static_cast<WhileStatement*>(&statement));
            break;
        case Statement::Type::FUNCTION_DEC:
            executeFunctionDeclare(*static_cast<FunctionDecStatement*>(&statement));
            break;
        case Statement::Type::FUNCTION_CALL:
            executeFunctionCall(*static_cast<FunctionCallStatement*>(&statement)->function);
            break;
        case Statement::Type::RETURN:
            throw ReturnException(getExpressionValue(*static_cast<ReturnStatement*>(&statement)->expression));
        default:
            throw std::runtime_error("Unsupported statement type");
    }
}
void Interpreter::executeAssignStatement(const AssignStatement &statement, const bool declare) {
    const Identifier identifier = statement.identifier;
    if (!declare && !stack.top().variables.contains(identifier)) {
        throw;
    }
    stack.top().variables[identifier] = getExpressionValue(*statement.expression);
}

void Interpreter::executeIfStatement(const IfStatement &statement) {
    if (getExpressionValue(*statement.condition).asInt()){
        executeMultiStatement(*statement.ifBody);
    } else {
        executeMultiStatement(*statement.elseBody);
    }
}

void Interpreter::executeWhileStatement(const WhileStatement &statement) {
    while (getExpressionValue(*statement.condition).asInt()){
        executeMultiStatement(*statement.body);
    }
}

void Interpreter::executeFunctionDeclare(FunctionDecStatement &statement) {
    const std::string funcName = statement.identifier;
    std::vector<Identifier> argList = statement.argIdentifiers;
    std::unique_ptr<MultiStatement> funcBody = std::move(statement.body);

    std::vector<std::string> argIdentifiers;
    for (const auto &arg : argList){
        argIdentifiers.push_back(arg);
    }
    declaredFunctions[funcName] = Function{argIdentifiers, std::move(funcBody)};
}

Primitive Interpreter::executeFunctionCall(FunctionCall &statement) {
    std::string funcName = statement.identifier;
    std::vector<Expression> argList = {};
    for (const auto & argument : statement.arguments) {
        argList.push_back(*argument);
    }
    if (!declaredFunctions.contains(funcName)){throw std::runtime_error("Undefined function: " + funcName);}

    Function* func = &declaredFunctions[funcName];
    StackFrame newFrame = StackFrame{std::map<std::string, Primitive>()};
    if (func->paramIdentifiers.size() != argList.size()) {
        throw std::runtime_error("Function does not have the same number of arguments");
    }
    for (int i = 0; i < func->paramIdentifiers.size(); ++i) {
        Expression arg = argList[i];
        std::string argIdentifier = static_cast<SingleTokenExpression*>(&arg)->tokenValue;
        Primitive argValue = stack.top().variables[argIdentifier];
        newFrame.variables[func->paramIdentifiers[i]] = argValue;
    }
    stack.push(newFrame);
    Primitive returnValue;
    try {
        executeMultiStatement(*func->multiStmt);
    } catch (ReturnException& e) {
        returnValue = e.value;
    }
    stack.pop();
    return returnValue;
}

Primitive Interpreter::getExpressionValue(Expression &expr) {
    // function:
    if (expr.type == Expression::Type::FUNCTION) {
        FunctionCallExpression f_c_expr = std::move(*static_cast<FunctionCallExpression*>(&expr));
        return executeFunctionCall(*f_c_expr.function);
    }
    if (expr.type == Expression::Type::SINGLE_TOKEN){
        SingleTokenExpression s_t_expr = *static_cast<SingleTokenExpression*>(&expr);
        switch (s_t_expr.tokenType) {
            case SingleTokenExpression::ExpressionToken::NUMBER:
                return Primitive{PrimitiveType::INT, std::stoi(s_t_expr.tokenValue)};
            case SingleTokenExpression::ExpressionToken::TRUE:
                return Primitive{PrimitiveType::INT, 1};
            case SingleTokenExpression::ExpressionToken::FALSE:
                return Primitive{PrimitiveType::INT, 0};
            case SingleTokenExpression::ExpressionToken::IDENTIFIER: {
                const auto& vars = stack.top().variables;
                if (vars.contains(s_t_expr.tokenValue)) {
                  return vars.at(s_t_expr.tokenValue);
                }
                throw std::runtime_error("Undefined variable: " + s_t_expr.tokenValue);
            }
            case SingleTokenExpression::ExpressionToken::STRING:
                return Primitive{PrimitiveType::STRING, s_t_expr.tokenValue};
            default:
                throw std::runtime_error("Unsupported token type in expression");
        }
    }

    BinaryOperatorExpression b_o_expr = std::move(*static_cast<BinaryOperatorExpression*>(&expr));
    switch (b_o_expr.operation) {
        // arithmetic:
        case BinaryOperatorExpression::Operation::ADD:
            return Primitive{PrimitiveType::INT, getExpressionValue(*b_o_expr.lhs).asInt() + getExpressionValue(*b_o_expr.rhs).asInt()};
        case BinaryOperatorExpression::Operation::SUBTRACT:
            return Primitive{PrimitiveType::INT, getExpressionValue(*b_o_expr.lhs).asInt() - getExpressionValue(*b_o_expr.rhs).asInt()};
        case BinaryOperatorExpression::Operation::MULTIPLY:
            return Primitive{PrimitiveType::INT, getExpressionValue(*b_o_expr.lhs).asInt() * getExpressionValue(*b_o_expr.rhs).asInt()};
        case BinaryOperatorExpression::Operation::DIVIDE:
            if (getExpressionValue(*b_o_expr.rhs).asInt() == 0) {
              throw std::runtime_error("Division by zero");
            }
            return Primitive{PrimitiveType::INT, getExpressionValue(*b_o_expr.lhs).asInt() / getExpressionValue(*b_o_expr.rhs).asInt()};
        case BinaryOperatorExpression::Operation::NEGATIVE:
            return Primitive{PrimitiveType::INT, -getExpressionValue(*b_o_expr.rhs).asInt()};
        // logic:
        case BinaryOperatorExpression::Operation::AND:
            return Primitive{PrimitiveType::INT, getExpressionValue(*b_o_expr.lhs).asInt() && getExpressionValue(*b_o_expr.rhs).asInt()};
        case BinaryOperatorExpression::Operation::OR:
            return Primitive{PrimitiveType::INT, getExpressionValue(*b_o_expr.lhs).asInt() || getExpressionValue(*b_o_expr.rhs).asInt()};
        case BinaryOperatorExpression::Operation::NOT:
            return Primitive{PrimitiveType::INT, !getExpressionValue(*b_o_expr.rhs).asInt()};
        // comparison:
        case BinaryOperatorExpression::Operation::EQUALS:
            return Primitive{PrimitiveType::INT, getExpressionValue(*b_o_expr.lhs).asInt() == getExpressionValue(*b_o_expr.rhs).asInt()};
        case BinaryOperatorExpression::Operation::NOT_EQUALS:
            return Primitive{PrimitiveType::INT, getExpressionValue(*b_o_expr.lhs).asInt() != getExpressionValue(*b_o_expr.rhs).asInt()};
        case BinaryOperatorExpression::Operation::GREATER:
            return Primitive{PrimitiveType::INT, getExpressionValue(*b_o_expr.lhs).asInt() > getExpressionValue(*b_o_expr.rhs).asInt()};
        case BinaryOperatorExpression::Operation::LESSER:
            return Primitive{PrimitiveType::INT, getExpressionValue(*b_o_expr.lhs).asInt() < getExpressionValue(*b_o_expr.rhs).asInt()};
        default:
            throw std::runtime_error("Unsupported expression type");
    }
}
