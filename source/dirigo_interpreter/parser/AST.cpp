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
