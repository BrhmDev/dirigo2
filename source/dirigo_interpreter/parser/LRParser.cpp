//
// Created by arnok on 19/11/2024.
//

#include "LRParser.h"
#include "stack"
#include <iostream>
#include <fstream>
#include <filesystem>

void LRParser::loadTableFromFile(const std::filesystem::path& filePath) {
    std::ifstream inputFileStream;
    inputFileStream.open(filePath, std::ios::in|std::ios::binary);
    table = LRTable::load(inputFileStream);
    inputFileStream.close();
}


bool LRParser::parse(const std::vector<Token> &tokens) {
    std::stack<ParseFrame> stack;
    stack.push(ParseFrame {0, Symbol {SymbolType::TOKEN, {}}});
    int tokenIndex = 0; // incremented after consuming an input token

    Token token = tokens[0];
    LRTable::Action action;

    while (true){
        State currentState = stack.top().state;
        action = table.getAction(currentState, token.type);

        if (action.actionType == LRTable::ActionType::SHIFT){
            auto newFrame = ParseFrame(action.getShift(), Symbol::token(token));
            OnShift(&newFrame.node, token);
            stack.push(newFrame);
            token = tokens[++tokenIndex];
        } else if (action.actionType == LRTable::ActionType::REDUCE){
            auto reduction = action.getReduction(table);
            std::vector<ParseFrame> reduced(reduction.getSize());
            for (int i = 0; i < reduction.getSize(); ++i){
                reduced[reduction.getSize() - i - 1] = stack.top();
                stack.pop();
            }
            VariableType v = reduction.getVariable();
            auto newFrame = ParseFrame(table.getGoto(stack.top().state, v), Symbol::variable(v));
            OnReduce(action.getReductionIdx(), reduced,&newFrame);
            stack.push(newFrame);
        } else if (action.actionType == LRTable::ActionType::ACCEPT) {
            return true;
        } else {
            size_t column = 0;
            std::string lineNumber = "Syntax error at line " + std::to_string(token.line) + ": ";
            std::stringstream message;
            message << std::endl << lineNumber;
            for (int i = 0; i < tokens.size(); ++i){
                if (tokens[i].line == token.line){
                    message << tokens[i].value;
                    if (i <= tokenIndex){
                        column += tokens[i].value.size();
                    }
                } else if (tokens[i].line > token.line) {break;}
            }
            message << std::endl;
            for (int i = 0; i < lineNumber.size(); ++i){
                message << " ";
            }
            for (int i = 0; i < column-1; ++i){
                message << "~";
            }
            message << "^" << std::endl
                    << "Expected: ";
            LRTable::Entry entry = table.getEntries()[currentState];
            int expectedAmount = 0;
            for (int i = 0; i < table.nrOfActions; ++i){
                if (entry.action(i).actionType != LRTable::ActionType::NONE) {
                    auto expectedTokenType = static_cast<TokenType>(i);
                    for (const auto &valueToType : TokenMap::fixedTokenMap) {
                        if (valueToType.second == expectedTokenType) {
                            if (expectedAmount != 0){
                              message << ", ";
                            }
                            message << "'" << valueToType.first << "'";
                            ++expectedAmount;
                        }
                    }
                }
            }
            throw std::runtime_error(message.str());
        }
    }
}

void LRParser::OnShift(void** result, Token& token) {
    *result = new Token(token.type, token.value, token.line);
}

void *LRParser::createNode(Label label, void *n1, void *n2, void *n3, void *n4) {
    std::vector<ASTNode*> children;
    if (n1 != nullptr) children.push_back((ASTNode*) n1);
    if (n2 != nullptr) children.push_back((ASTNode*) n2);
    if (n3 != nullptr) children.push_back((ASTNode*) n3);
    if (n4 != nullptr) children.push_back((ASTNode*) n4);
    return new ASTNode(label, children);
}

BinaryOperatorExpression* LRParser::createBinaryExpression(BinaryOperatorExpression::Operation operation, void* lhsExpression, void* rhsExpression) {
    return new BinaryOperatorExpression {
        operation,
        std::unique_ptr<Expression>((Expression *) lhsExpression),
        std::unique_ptr<Expression>((Expression *) rhsExpression),
    };
}

std::vector<std::unique_ptr<Expression>> * LRParser::createExpressionList(void* expression) {
    auto list = new std::vector<std::unique_ptr<Expression>>();
    list->push_back(std::unique_ptr<Expression>((Expression*) expression));
    return list;
}

std::vector<std::unique_ptr<Expression>> * LRParser::addToExpressionList(void* expressionList, void* expression) {
    auto* list = (std::vector<std::unique_ptr<Expression>>*) expressionList;
    list->insert(list->begin(), std::unique_ptr<Expression>((Expression*) expression));
    return list;
}

std::vector<std::string> * LRParser::createIdentifierList(void* identifierToken) {
    auto* identifier = (Token*) identifierToken;
    auto result = new std::vector<std::string> {identifier->value};
    delete identifier;
    return result;
}

void* LRParser::addToIdentifierList(void* identifierList, void* identifierToken) {
    auto* list = (std::vector<std::string>*) identifierList;
    auto* identifier = (Token*) identifierToken;
    list->insert(list->begin(), identifier->value);

    delete identifier;
    return list;
}

MultiStatement* LRParser::createMultiStatement(void* statement) {
    MultiStatement* multiStmt;
    multiStmt->statements.emplace_back(std::unique_ptr<Statement>((Statement*) statement));
    return multiStmt;
}

MultiStatement* LRParser::addToMultiStatement(void* multiStatement, void* statement) {
    auto* mulStmt = (MultiStatement*) multiStatement;
    mulStmt->statements.insert(mulStmt->statements.begin(), std::unique_ptr<Statement>((Statement*) statement));
    return mulStmt;
}

IfStatement* LRParser::createIfStatement(void* expression, void* bodyMultiStatement, void* elseMultiStatement) {
    return new IfStatement {
        std::unique_ptr<Expression>((Expression*) expression),
                std::unique_ptr<MultiStatement>((MultiStatement*) bodyMultiStatement),
        std::unique_ptr<MultiStatement>((MultiStatement*) elseMultiStatement),
    };
}

ForStatement* LRParser::createForStatement(void* identifierToken, void* expression, void* bodyMultiStatement) {
    auto forStmt = new ForStatement {
            ((Token*) identifierToken)->value,
            std::unique_ptr<Expression>((Expression*) expression),
            std::unique_ptr<MultiStatement>((MultiStatement*) bodyMultiStatement),
    };
    delete (Token*) identifierToken;
    return forStmt;
}

FunctionExpression* LRParser::createFunctionExpression(void* function) {
    return new FunctionExpression(std::unique_ptr<Function>((Function *) function));
}


void *LRParser::addNodeToFront(void* parent, void* child) {
    auto* parentAst = (ASTNode*) parent;
    auto* childAst = (ASTNode*) child;
    parentAst->children.resize(parentAst->children.size() + 1);
    for (size_t i = parentAst->children.size() - 1; i > 0; --i) {
        parentAst->children[i] = parentAst->children[i - 1];
    }
    parentAst->children[0] = childAst;
    return parentAst;
}

ASTNode *LRParser::addNodeToBack(ASTNode *parent, ASTNode *child) {
    parent->children.push_back(child);
    return parent;
}

void LRParser::saveAST(void *multiStatement) {
    parsedAST = std::unique_ptr<MultiStatement>((MultiStatement*) multiStatement);
}

std::unique_ptr<MultiStatement> LRParser::getAST() {
    return std::move(parsedAST);
}
