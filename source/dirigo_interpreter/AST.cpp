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

ASTNode::ASTNode(Token *token) : label(Label::TOKEN), token(token) {}

ASTNode::ASTNode(Label label, const std::vector<ASTNode *> &children) : label(label), children(children) {}
