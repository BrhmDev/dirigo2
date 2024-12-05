//
// Created by arnok on 5/12/2024.
//

#include "AST.h"
#include <iostream>

void AST::addChild(AST *child) {
    children.push_back(child);
}

void AST::print() const {}
