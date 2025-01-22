//
// Created by arnok on 19/11/2024.
//

#include "LRParser.h"
#include "stack"
#include <iostream>
#include <fstream>
#include <filesystem>
#include <utility>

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
            throwParserError(token, currentState);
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

FunctionCallExpression* LRParser::createFunctionCallExpression(void* function) {
    return new FunctionCallExpression(std::unique_ptr<FunctionCall>((FunctionCall *) function));
}

SingleTokenExpression* LRParser::createSingleTokenExpression(void* token) {
    auto t = (Token*) token;
    SingleTokenExpression::ExpressionToken exprType;
    switch (t->type) {
        case TokenType::NUMBER:
            exprType = SingleTokenExpression::ExpressionToken::NUMBER;
            break;
        case TokenType::IDENTIFIER:
            exprType = SingleTokenExpression::ExpressionToken::IDENTIFIER;
            break;
        case TokenType::KEYWORD_TRUE:
            exprType = SingleTokenExpression::ExpressionToken::TRUE;
            break;
        case TokenType::KEYWORD_FALSE:
            exprType = SingleTokenExpression::ExpressionToken::FALSE;
            break;
        case TokenType::STRING:
            exprType = SingleTokenExpression::ExpressionToken::STRING;
            break;
        default:
            throw;
    }
    auto expr = new SingleTokenExpression(exprType, t->value);
    delete t;
    return expr;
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
    std::vector<std::unique_ptr<Statement>> statements;
    statements.push_back(std::unique_ptr<Statement>((Statement*) statement));
    return new MultiStatement(std::move(statements));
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

WhileStatement* LRParser::createWhileStatement(void* expression, void* bodyMultiStatement) {
    return new WhileStatement {
            std::unique_ptr<Expression>((Expression*) expression),
            std::unique_ptr<MultiStatement>((MultiStatement*) bodyMultiStatement),
    };
}

AssignStatement* LRParser::createAssignStatement(void* identifierToken, void* expression) {
    auto* identifier = (Token*) identifierToken;
    auto stmt = new AssignStatement {
        identifier->value,
        std::unique_ptr<Expression>((Expression*) expression),
    };
    delete identifier;
    return stmt;
}

DeclareStatement* LRParser::createDeclareStatement(void* assignStatement) {
    return new DeclareStatement {
        std::unique_ptr<AssignStatement>((AssignStatement*) assignStatement),
    };
}

ReturnStatement* LRParser::createReturnStatement(void* expression) {
    return new ReturnStatement(std::unique_ptr<Expression>((Expression*) expression));
}

FunctionDecStatement* LRParser::createFunctionDecStatement(void* identifierToken, void* identifierList, void* bodyMultiStatement) {
    auto* identifier = (Token*) identifierToken;
    auto identifiers = (std::vector<Identifier>*) identifierList;
    auto stmt = new FunctionDecStatement {
        identifier->value,
        *identifiers,
        std::unique_ptr<MultiStatement>((MultiStatement*) bodyMultiStatement),
    };
    delete identifier;
    delete identifiers;
    return stmt;
}

FunctionCallStatement* LRParser::createFunctionCallStatement(void* functionCall) {
    return new FunctionCallStatement {
        std::unique_ptr<FunctionCall>((FunctionCall*) functionCall),
    };
}

FunctionCall* LRParser::createFunctionCall(void* identifierToken, void* expressionList) {
    auto* identifier = (Token*) identifierToken;
    auto* list = (std::vector<std::unique_ptr<Expression>>*) expressionList;
    auto func = new FunctionCall {
        identifier->value,
        std::move(*list),
    };
    delete identifier;
    delete list;
    return func;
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
LRParser::LRParser(std::string source) : source(std::move(source)) {}

void LRParser::throwParserError(const Token& errorToken, State currentState) {
    std::stringstream message;
    std::string messageStart = "Syntax error at line " + std::to_string(errorToken.line) + ": ";
    message << std::endl << messageStart;

    std::string errorLine;
    for (int i = 0; i < messageStart.size(); ++i){
        errorLine.push_back(' ');
    }
    size_t pos = 0;
    size_t line = 1;
    while (pos < source.size()){
        if (line == errorToken.line){
            message << source[pos];
            if (pos < errorToken.startPos){
                errorLine.push_back('~');
            } else if (pos >= errorToken.startPos && pos <= errorToken.endPos){
                errorLine.push_back('^');
            }
        }
        if (source[pos] == '\n') ++line;
        if (line > errorToken.line) break;
        ++pos;
    }
    message << errorLine
            << std::endl << "Expected: ";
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
