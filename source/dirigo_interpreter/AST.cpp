//
// Created by arnok on 5/12/2024.
//

#include "AST.h"
#include <iostream>

void ASTNode::addChild(ASTNode *child) {
    children.push_back(child);
}

void ASTNode::print(int depth) const {
    std::string whiteSpace(depth * 2, ' ');
    std::cout << whiteSpace << "Label: " << static_cast<int>(label);
    if (hasToken()) {
      std::cout << ", Token{ type: " << static_cast<int>(token->type) << ", value: " << token->value << " }";
    }
    std::cout << std::endl;
    for (const auto& child : children) {
      child->print(depth + 1);
    }
}

ASTNode::ASTNode(Label label) : label(label) {}

bool ASTNode::hasToken() const {
    return token != nullptr;
}

ASTNode::ASTNode(Label label, const std::vector<ASTNode *> &children) : label(label), children(children) {}

ASTNode_STMT_MULTI::ASTNode_STMT_MULTI(const std::vector<ASTNode*> &children): ASTNode(Label::STMT_MULTI, children) {}

ASTNode_STMT::ASTNode_STMT(const std::vector<ASTNode*> &children): ASTNode(Label::STMT, children) {}

ASTNode_STMT_DEC::ASTNode_STMT_DEC(const std::vector<ASTNode*> &children): ASTNode(Label::STMT_DEC, children) {}

ASTNode_STMT_ASSIGN::ASTNode_STMT_ASSIGN(const std::vector<ASTNode*> &children): ASTNode(Label::STMT_ASSIGN, children) {}

ASTNode_STMT_FUNCTION_DEC::ASTNode_STMT_FUNCTION_DEC(const std::vector<ASTNode*> &children): ASTNode(Label::STMT_FUNCTION_DEC, children) {}

ASTNode_STMT_RETURN::ASTNode_STMT_RETURN(const std::vector<ASTNode*> &children): ASTNode(Label::STMT_RETURN, children) {}

ASTNode_STMT_FUNCTION_CALL::ASTNode_STMT_FUNCTION_CALL(const std::vector<ASTNode*> &children): ASTNode(Label::STMT_FUNCTION_CALL, children) {}

ASTNode_STMT_IF::ASTNode_STMT_IF(const std::vector<ASTNode*> &children):ASTNode(Label::STMT_IF, children) {}

ASTNode_STMT_FOR::ASTNode_STMT_FOR(const std::vector<ASTNode*> &children):ASTNode(Label::STMT_FOR, children) {}

ASTNode_STMT_WHILE::ASTNode_STMT_WHILE(const std::vector<ASTNode*> &children):ASTNode(Label::STMT_WHILE, children) {}

ASTNode_FUNCTION_CALL::ASTNode_FUNCTION_CALL(const std::vector<ASTNode*> &children):ASTNode(Label::FUNCTION_CALL, children) {}

ASTNode_EXPR::ASTNode_EXPR(const std::vector<ASTNode*> &children):ASTNode(Label::EXPR, children) {}

ASTNode_EXPR_AND::ASTNode_EXPR_AND(const std::vector<ASTNode*> &children):ASTNode(Label::EXPR_AND, children) {}

ASTNode_EXPR_OR::ASTNode_EXPR_OR(const std::vector<ASTNode*> &children): ASTNode(Label::EXPR_OR, children) {}

ASTNode_EXPR_EQUALS::ASTNode_EXPR_EQUALS(const std::vector<ASTNode*> &children):ASTNode(Label::EXPR_EQUALS, children) {}

ASTNode_EXPR_NOT_EQUALS::ASTNode_EXPR_NOT_EQUALS(const std::vector<ASTNode*> &children):ASTNode(Label::EXPR_NOT_EQUALS, children) {}

ASTNode_EXPR_GREATER::ASTNode_EXPR_GREATER(const std::vector<ASTNode*> &children):ASTNode(Label::EXPR_GREATER, children) {}

ASTNode_EXPR_LESSER::ASTNode_EXPR_LESSER(const std::vector<ASTNode*> &children):ASTNode(Label::EXPR_LESSER, children) {}

ASTNode_EXPR_ADD::ASTNode_EXPR_ADD(const std::vector<ASTNode*> &children):ASTNode(Label::EXPR_ADD, children) {}

ASTNode_EXPR_SUB::ASTNode_EXPR_SUB(const std::vector<ASTNode*> &children):ASTNode(Label::EXPR_SUB, children) {}

ASTNode_EXPR_MUL::ASTNode_EXPR_MUL(const std::vector<ASTNode*> &children): ASTNode(Label::EXPR_MUL, children) {}

ASTNode_EXPR_DIV:: ASTNode_EXPR_DIV(const std::vector<ASTNode*> &children):ASTNode(Label::EXPR_DIV, children) {}

ASTNode_EXPR_NEGATIVE::ASTNode_EXPR_NEGATIVE(const std::vector<ASTNode*> &children):ASTNode(Label::EXPR_NEGATIVE, children) {}

ASTNode_EXPR_NOT::ASTNode_EXPR_NOT(const std::vector<ASTNode*> &children):ASTNode(Label::EXPR_NOT, children) {}

ASTNode_NUMBER::ASTNode_NUMBER(const std::vector<ASTNode*> &children):ASTNode(Label::NUMBER, children) {}

ASTNode_IDENTIFIER::ASTNode_IDENTIFIER(const std::vector<ASTNode*> &children):ASTNode(Label::IDENTIFIER, children) {}

ASTNode_TRUE::ASTNode_TRUE(const std::vector<ASTNode*> &children):ASTNode(Label::TRUE, children) {}

ASTNode_FALSE::ASTNode_FALSE(const std::vector<ASTNode*> &children):ASTNode(Label::FALSE, children) {}

ASTNode_STRING::ASTNode_STRING(const std::vector<ASTNode*> &children):ASTNode(Label::STRING, children) {}

ASTNode_ARG_LIST::ASTNode_ARG_LIST(const std::vector<ASTNode*> &children):ASTNode(Label::ARG_LIST, children) {}

ASTNode_TOKEN::ASTNode_TOKEN(Token* token): ASTNode(Label::TOKEN) {
        this->token = token;
    }