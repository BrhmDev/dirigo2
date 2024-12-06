//
// Created by arnok on 5/12/2024.
//

#include "AST.h"
#include <iostream>

void ASTNode::addChild(ASTNode *child) {
    children.push_back(child);
}

void ASTNode::print() const {}

ASTNode::ASTNode(Label label) : label(label) {}

bool ASTNode::hasToken() const {
    return token != nullptr;
}

ASTNode::ASTNode(Token *token) : label(Label::TOKEN), token(token) {}

ASTNode::ASTNode(Label label, const std::vector<ASTNode *> &children) : label(label), children(children) {}
