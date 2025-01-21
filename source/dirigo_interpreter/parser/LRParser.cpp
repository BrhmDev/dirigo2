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
            auto newFrame = ParseFrame(action.getShift(), Symbol::token(token), new ASTNode_TOKEN(&token));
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
            std::cerr << std::to_string(token.line) + ": " + token.value << std::endl;
            return false;
        }
    }
}

void LRParser::OnShift(ASTNode** result, Token& token) {
    *result = new ASTNode_TOKEN(new Token(token.type, token.value, token.line));
}

ASTNode *LRParser::createNode(Label label, ASTNode *n1, ASTNode *n2, ASTNode *n3, ASTNode *n4) {
    std::vector<ASTNode*> children;
    if (n1 != nullptr) children.push_back(n1);
    if (n2 != nullptr) children.push_back(n2);
    if (n3 != nullptr) children.push_back(n3);
    if (n4 != nullptr) children.push_back(n4);
    switch (label) {
        case Label::STMT_MULTI:
            return new ASTNode_STMT_MULTI(children);
        case Label::STMT:
            return new ASTNode_STMT(children);
        case Label::STMT_DEC:
            return new ASTNode_STMT_DEC(children);
        case Label::STMT_ASSIGN:
            return new ASTNode_STMT_ASSIGN(children);
        case Label::STMT_FUNCTION_DEC:
            return new ASTNode_STMT_FUNCTION_DEC(children);
        case Label::STMT_RETURN:
            return new ASTNode_STMT_RETURN(children);
        case Label::STMT_FUNCTION_CALL:
            return new ASTNode_STMT_FUNCTION_CALL(children);
        case Label::STMT_IF:
            return new ASTNode_STMT_IF(children);
        case Label::STMT_FOR:
            return new ASTNode_STMT_FOR(children);
        case Label::STMT_WHILE:
            return new ASTNode_STMT_WHILE(children);
        case Label::FUNCTION_CALL:
            return new ASTNode_FUNCTION_CALL(children);
        case Label::EXPR:
            return new ASTNode_EXPR(children);
        case Label::EXPR_AND:
            return new ASTNode_EXPR_AND(children);
        case Label::EXPR_OR:
            return new ASTNode_EXPR_OR(children);
        case Label::EXPR_EQUALS:
            return new ASTNode_EXPR_EQUALS(children);
        case Label::EXPR_NOT_EQUALS:
            return new ASTNode_EXPR_NOT_EQUALS(children);
        case Label::EXPR_GREATER:
            return new ASTNode_EXPR_GREATER(children);
        case Label::EXPR_LESSER:
            return new ASTNode_EXPR_LESSER(children);
        case Label::EXPR_ADD:
            return new ASTNode_EXPR_ADD(children);
        case Label::EXPR_SUB:
            return new ASTNode_EXPR_SUB(children);
        case Label::EXPR_MUL:
            return new ASTNode_EXPR_MUL(children);
        case Label::EXPR_DIV:
            return new ASTNode_EXPR_DIV(children);
        case Label::EXPR_NEGATIVE:
            return new ASTNode_EXPR_NEGATIVE(children);
        case Label::EXPR_NOT:
            return new ASTNode_EXPR_NOT(children);
        case Label::NUMBER:
            return new ASTNode_NUMBER(children);
        case Label::IDENTIFIER:
            return new ASTNode_IDENTIFIER(children);
        case Label::TRUE:
            return new ASTNode_TRUE(children);
        case Label::FALSE:
            return new ASTNode_FALSE(children);
        case Label::STRING:
            return new ASTNode_STRING(children);
        case Label::ARG_LIST:
            return new ASTNode_ARG_LIST(children);
        default:
            // TODO: error
            return nullptr;
    }
    //return new ASTNode(label, children);
}

ASTNode *LRParser::addNodeToFront(ASTNode *parent, ASTNode *child) {
    parent->children.resize(parent->children.size() + 1);
    for (size_t i = parent->children.size() - 1; i > 0; --i) {
        parent->children[i] = parent->children[i - 1];
    }
    parent->children[0] = child;
    return parent;
}

ASTNode *LRParser::addNodeToBack(ASTNode *parent, ASTNode *child) {
    parent->children.push_back(child);
    return parent;
}

void LRParser::saveAST(ASTNode *pNode) {
    parsedAST = pNode;
}

ASTNode *LRParser::getAST() {
    return parsedAST;
}
