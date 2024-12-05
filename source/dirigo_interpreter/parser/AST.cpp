//
// Created by arnok on 5/12/2024.
//

#include "AST.h"
#include <iostream>

void ASTNode::addChild(ASTNode *child) {
    children.push_back(child);
}

void ASTNode::print() const {}

ASTNode::ASTNode(Label label) : content(label) {}

bool ASTNode::hasToken() const {
    return std::holds_alternative<Token*>(content);
}

ASTNode::ASTNode(Token *token) : content(token) {}
