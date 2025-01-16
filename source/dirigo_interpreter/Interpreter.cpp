
#include <iostream>
#include "Interpreter.h"

bool Interpreter::run(ASTNode *programRoot) {
  stack.emplace();
  executeMultiStatement(programRoot);
  // temporary:
  for (const auto &item : stack.top().variables){
    std::cout << item.first << " = ";
    auto primitive = item.second;
    if (holds_alternative<bool>(primitive.value)){
        std::cout << primitive.asBool();
    }else if (std::holds_alternative<int>(primitive.value)){
        std::cout << primitive.asInt();
    }else if (std::holds_alternative<std::string>(primitive.value)){
        std::cout << primitive.asString();
    }
    std::cout << std::endl;
  }
  // ---
  return true;
}

void Interpreter::executeMultiStatement(ASTNode* multiStatement) {
    for (auto &statement : multiStatement->children) {
        executeStatement(statement);
    }
}

void Interpreter::executeStatement(ASTNode* statement) {
    switch (statement->label) {
        case Label::STMT_ASSIGN:
            executeAssignStatement(statement);
            break;
        case Label::STMT_DEC:
            executeDeclareStatement(statement);
            break;
        case Label::STMT_IF:
            executeIfStatement(statement);
            break;
        case Label::STMT_WHILE:
            executeWhileStatement(statement);
            break;
        case Label::STMT_FUNCTION_DEC:
            executeFunctionDeclare(statement);
            break;
        case Label::STMT_FUNCTION_CALL:
            executeFunctionCall(statement->children[0]);
            break;
        case Label::STMT_RETURN:
            throw ReturnException(getExpressionValue(statement->children[0]));
        default:
            throw std::runtime_error("Unsupported statement type");
    }
}

void Interpreter::executeAssignStatement(ASTNode* statement, bool declare) {
    Token* identifier = statement->children[0]->token;
    ASTNode* expr = statement->children[1];
    if (!declare && !stack.top().variables.contains(identifier->value)) {
        throw;
    }
    stack.top().variables[identifier->value] = getExpressionValue(expr);
}

void Interpreter::executeDeclareStatement(ASTNode* statement) {
    ASTNode* assignStmt = statement->children[0];
    executeAssignStatement(assignStmt, true);
}

void Interpreter::executeIfStatement(ASTNode *statement) {
    ASTNode* expr = statement->children[0];
    ASTNode* multiStatement = statement->children[1];
    if (getExpressionValue(expr).asBool()){
        executeMultiStatement(multiStatement);
    }
}

void Interpreter::executeWhileStatement(ASTNode *statement) {
    ASTNode* expr = statement->children[0];
    ASTNode* multiStatement = statement->children[1];
    while (getExpressionValue(expr).asBool()){
        executeMultiStatement(multiStatement);
    }
}

void Interpreter::executeFunctionDeclare(ASTNode *statement) {
    std::string funcName = statement->children[0]->token->value;
    ASTNode* argList = statement->children[1];
    ASTNode* funcBody = statement->children[2];

    std::vector<std::string> argIdentifiers;
    for (const auto &arg : argList->children){
        argIdentifiers.push_back(arg->children[0]->children[0]->token->value);
    }
    declaredFunctions[funcName] = Function{argIdentifiers, funcBody};
}

Interpreter::Primitive Interpreter::executeFunctionCall(ASTNode *statement) {
    std::string funcName = statement->children[0]->token->value;
    ASTNode* argList = statement->children[1];
    if (!declaredFunctions.contains(funcName)){throw std::runtime_error("Undefined function: " + funcName);}

    Function func = declaredFunctions[funcName];
    StackFrame newFrame = StackFrame{std::map<std::string, Primitive>()};
    for (int i = 0; i < func.paramIdentifiers.size(); ++i){
        std::string argIdentifier = argList->children[i]->children[0]->children[0]->token->value; // error occurs if # params != # args
        Primitive argValue = stack.top().variables[argIdentifier];
        newFrame.variables[func.paramIdentifiers[i]] = argValue;
    }
    stack.push(newFrame);
    Primitive returnValue;
    try {
        executeMultiStatement(func.multiStmt);
    } catch (ReturnException& e) {
        returnValue = e.value;
    }
    stack.pop();
    return returnValue;
}

Interpreter::Primitive Interpreter::getExpressionValue(ASTNode* expr) {
    // function:
    if (expr->label == Label::FUNCTION_CALL) {
        return executeFunctionCall(expr->children[0]);
    }
    if (expr->children.size() == 1 && expr->children[0]->hasToken()){
        auto token = expr->children[0]->token;
        switch (token->type) {
            case TokenType::NUMBER:
                return Primitive{PrimitiveType::INT, std::stoi(token->value)};
            case TokenType::KEYWORD_TRUE:
                return Primitive{PrimitiveType::BOOL, true};
            case TokenType::KEYWORD_FALSE:
                return Primitive{PrimitiveType::BOOL, false};
            case TokenType::IDENTIFIER: {
                const auto& vars = stack.top().variables;
                if (vars.contains(token->value)) {
                  return vars.at(token->value);
                }
                throw std::runtime_error("Undefined variable: " + token->value);
            }
            case TokenType::STRING:
                return Primitive{PrimitiveType::STRING, token->value};
            default:
                throw std::runtime_error("Unsupported token type in expression");
        }
    }

    auto children = expr->children;
    std::vector<Primitive> operands;
    for (const auto &child : children){
        operands.push_back(getExpressionValue(child));
    }

    switch (expr->label) {
        // result of expression:
        case Label::EXPR:
            return operands[0];
        // arithmetic:
        case Label::EXPR_ADD:
            return Primitive{PrimitiveType::INT, operands[0].asInt() + operands[1].asInt()};
        case Label::EXPR_SUB:
            return Primitive{PrimitiveType::INT, operands[0].asInt() - operands[1].asInt()};
        case Label::EXPR_MUL:
            return Primitive{PrimitiveType::INT, operands[0].asInt() * operands[1].asInt()};
        case Label::EXPR_DIV:
            if (operands[1].asInt() == 0) {
              throw std::runtime_error("Division by zero");
            }
            return Primitive{PrimitiveType::INT, operands[0].asInt() / operands[1].asInt()};
        case Label::EXPR_NEGATIVE:
            return Primitive{PrimitiveType::INT, -operands[0].asInt()};
        // logic:
        case Label::EXPR_AND:
            return Primitive{PrimitiveType::BOOL, operands[0].asBool() && operands[1].asBool()};
        case Label::EXPR_OR:
            return Primitive{PrimitiveType::BOOL, operands[0].asBool() || operands[1].asBool()};
        case Label::EXPR_NOT:
            return Primitive{PrimitiveType::BOOL, !operands[0].asBool()};
        // comparison:
        case Label::EXPR_EQUALS:
            return Primitive{PrimitiveType::BOOL, operands[0].asInt() == operands[1].asInt()};
        case Label::EXPR_NOT_EQUALS:
            return Primitive{PrimitiveType::BOOL, operands[0].asInt() != operands[1].asInt()};
        case Label::EXPR_GREATER:
            return Primitive{PrimitiveType::BOOL, operands[0].asInt() > operands[1].asInt()};
        case Label::EXPR_LESSER:
            return Primitive{PrimitiveType::BOOL, operands[0].asInt() < operands[1].asInt()};
        default:
            throw std::runtime_error("Unsupported expression type");
    }
}

int Interpreter::Primitive::asInt() const {
    if (type != PrimitiveType::INT) {
        throw std::runtime_error("Type error: Expected INT");
    }
    return std::get<int>(value);
}

bool Interpreter::Primitive::asBool() const {
    if (type != PrimitiveType::BOOL) {
        throw std::runtime_error("Type error: Expected BOOL");
    }
    return std::get<bool>(value);
}

const std::string &Interpreter::Primitive::asString() const {
    if (type != PrimitiveType::STRING) {
        throw std::runtime_error("Type error: Expected STRING");
    }
    return std::get<std::string>(value);
}

const std::vector<Interpreter::PrimitiveType> &Interpreter::Primitive::asList() const {
    if (type != PrimitiveType::LIST) {
        throw std::runtime_error("Type error: Expected LIST");
    }
    return std::get<std::vector<PrimitiveType>>(value);
}
