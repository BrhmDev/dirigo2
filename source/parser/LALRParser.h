//
// Created by arnok on 19/11/2024.
//

#ifndef MB_PROJECT_LALRPARSER_H
#define MB_PROJECT_LALRPARSER_H

#include "../Token.h"
#include "LRTableGenerator.h"
#include <vector>

struct ParseTreeNode {
    Token token;
    std::vector<ParseTreeNode*> children;

    ParseTreeNode(const Token& token): token(token) {}

    ~ParseTreeNode();
};

class ParseTree {
    ParseTreeNode root;
};

class LALRParser {
    LRTable table;

public:
    void setTable(const LRTable &table);


    bool parse(const std::vector<Token> &tokens, const ParseTree& parseTree);
};


#endif //MB_PROJECT_LALRPARSER_H
